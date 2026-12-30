/**
 * Host half of the session-manager bundle.
 *
 * The browser half is a panel: it lists sessions and asks this half to delete
 * one. Deletion must happen here, because only the Host can touch the durable
 * session store, and the Web client reaches it through same-origin JSON
 * routes registered on `ctx.webServer`.
 *
 * On DSH releases that expose `workspaceRegistry.deleteSession`, deletion goes
 * through that service: it releases live agents, walks the deletion set
 * (subagents and side conversations), tells owners to clean up their data and
 * updates the workspace registry atomically. Older hosts fall back to archival
 * plus directory removal.
 */
import { promises as fsp } from 'node:fs'
import { homedir } from 'node:os'
import path from 'node:path'

export const inject = ['webServer']

const LIST_PATH = '/plugin-session-manager/list'
const DELETE_PATH = '/plugin-session-manager/delete'
/** Custom header the panel sends; a cross-site form cannot set it without a preflight this route never grants. */
const CSRF_HEADER = 'x-dsh-session-manager'
/** Session ids are single path segments: letters, digits, dot, underscore, hyphen. */
const SESSION_ID = /^[A-Za-z0-9][A-Za-z0-9._-]{0,127}$/
const SESSION_LOG = /^session(?:\.v\d+)?\.jsonl(?:\.zstd)?$/
const MAX_BODY = 64 * 1024
const SCAN_CONCURRENCY = 8
const CHILD_ORIGINS = new Set(['subagent', 'side'])

function dshHome() {
  const configured = process.env.DSH_HOME
  if (typeof configured === 'string' && configured.trim() !== '') return configured
  return path.join(homedir(), '.dsh')
}

function isValidSessionId(value) {
  return typeof value === 'string' && SESSION_ID.test(value) && !value.includes('..')
}

function isChildOrigin(origin) {
  return typeof origin === 'string' && CHILD_ORIGINS.has(origin)
}

async function mapLimit(items, limit, fn) {
  const results = new Array(items.length)
  let next = 0
  const worker = async () => {
    while (next < items.length) {
      const index = next
      next += 1
      results[index] = await fn(items[index], index)
    }
  }
  await Promise.all(Array.from({ length: Math.min(limit, items.length) }, worker))
  return results
}

/** Total bytes in a session directory, whether it directly holds a session log, and the newest log mtime. */
async function inspectSessionDirectory(directory) {
  let total = 0
  let hasLog = false
  let modifiedAt = 0
  async function walk(current, root) {
    const entries = await fsp.readdir(current, { withFileTypes: true }).catch(() => [])
    for (const entry of entries) {
      const full = path.join(current, entry.name)
      if (entry.isDirectory()) {
        await walk(full, root)
        continue
      }
      if (!entry.isFile()) continue
      const stat = await fsp.stat(full).catch(() => null)
      if (stat === null) continue
      total += stat.size
      if (current === root && SESSION_LOG.test(entry.name)) {
        hasLog = true
        modifiedAt = Math.max(modifiedAt, Math.round(stat.mtimeMs))
      }
    }
  }
  await walk(directory, directory)
  return { bytes: total, hasLog, modifiedAt }
}

export function apply(ctx) {
  const home = dshHome()
  const sessionsRoot = path.join(home, 'sessions')
  const projectionCache = path.join(home, 'storages', 'session_projcache', 'sessions')

  function send(res, status, payload) {
    const body = JSON.stringify(payload)
    res.writeHead(status, {
      'content-type': 'application/json; charset=utf-8',
      'content-length': Buffer.byteLength(body),
      'cache-control': 'no-store',
    })
    res.end(body)
  }

  function readJsonBody(req) {
    return new Promise(resolve => {
      const chunks = []
      let size = 0
      let settled = false
      const finish = value => {
        if (settled) return
        settled = true
        resolve(value)
      }
      req.on('data', chunk => {
        size += chunk.length
        if (size > MAX_BODY) {
          finish(null)
          req.destroy()
          return
        }
        chunks.push(chunk)
      })
      req.on('end', () => {
        const text = Buffer.concat(chunks).toString('utf8')
        if (text === '') return finish({})
        try {
          const parsed = JSON.parse(text)
          finish(parsed !== null && typeof parsed === 'object' && !Array.isArray(parsed) ? parsed : null)
        } catch {
          finish(null)
        }
      })
      req.on('error', () => finish(null))
    })
  }

  /** One directory per session: `<sessions>/<workspace slot>/<session id>/`. */
  async function scanSessionDirectories() {
    const slots = await fsp.readdir(sessionsRoot, { withFileTypes: true }).catch(() => [])
    const candidates = []
    for (const slot of slots) {
      if (!slot.isDirectory()) continue
      const slotPath = path.join(sessionsRoot, slot.name)
      const children = await fsp.readdir(slotPath, { withFileTypes: true }).catch(() => [])
      for (const child of children) {
        if (!child.isDirectory() || !isValidSessionId(child.name)) continue
        candidates.push({ id: child.name, slot: slot.name, directory: path.join(slotPath, child.name) })
      }
    }
    const measured = await mapLimit(candidates, SCAN_CONCURRENCY, async candidate => {
      const stat = await fsp.stat(candidate.directory).catch(() => null)
      if (stat === null) return null
      const info = await inspectSessionDirectory(candidate.directory)
      if (!info.hasLog) return null
      return {
        id: candidate.id,
        slot: candidate.slot,
        // Appends to a session log update the file, not its parent directory.
        modifiedAt: info.modifiedAt > 0 ? info.modifiedAt : Math.round(stat.mtimeMs),
        bytes: info.bytes,
      }
    })
    const byId = new Map()
    for (const entry of measured) {
      if (entry === null) continue
      const existing = byId.get(entry.id)
      if (existing === undefined) {
        byId.set(entry.id, entry)
        continue
      }
      // A session duplicated in several workspace slots is removed from all of
      // them, so its listed size is the total and its time the newest.
      existing.bytes += entry.bytes
      existing.modifiedAt = Math.max(existing.modifiedAt, entry.modifiedAt)
    }
    return [...byId.values()]
  }

  async function readTitles(query, ids) {
    const titles = new Map()
    if (query === undefined || ids.length === 0) return titles
    const chunks = []
    for (let index = 0; index < ids.length; index += 100) chunks.push(ids.slice(index, index + 100))
    for (const chunk of chunks) {
      const observations = await query.readTitleSnapshots(chunk).catch(() => [])
      for (const observation of observations) {
        if (observation?.status !== 'fulfilled') continue
        const title = observation.value?.title
        if (title !== undefined && typeof title.title === 'string' && title.title.trim() !== '') {
          titles.set(observation.sessionId, title.title.trim())
        }
      }
    }
    return titles
  }

  async function describeSessions(options = {}) {
    const includeChildren = options.includeChildren === true
    const scanned = await scanSessionDirectories()
    const scannedById = new Map(scanned.map(entry => [entry.id, entry]))

    const query = ctx.get('sessionQuery')
    const agents = ctx.get('agents')
    const store = ctx.get('sessions')

    /** Metadata from the query service, keyed by session id. */
    const metaById = new Map()
    if (query !== undefined) {
      const records = await query.listSessions().catch(() => [])
      for (const record of records) {
        const header = record?.header
        if (header === undefined || typeof header.id !== 'string') continue
        metaById.set(header.id, {
          cwd: typeof header.cwd === 'string' ? header.cwd : null,
          createdAt: Number.isFinite(header.createdAt) ? header.createdAt : null,
          origin: typeof header.origin === 'string' ? header.origin : null,
          parentSession: typeof header.parentSession === 'string' ? header.parentSession : null,
          agentPreset: typeof header.agentPreset === 'string' ? header.agentPreset : null,
          queryLive: record.live === true,
          persisted: record.persisted === true,
        })
      }
    }

    const childrenOf = new Map()
    for (const [id, meta] of metaById) {
      if (meta.parentSession !== null && isChildOrigin(meta.origin)) {
        const list = childrenOf.get(meta.parentSession)
        if (list === undefined) childrenOf.set(meta.parentSession, [id])
        else list.push(id)
      }
    }
    const countDescendants = rootId => {
      const seen = new Set()
      const pending = [...(childrenOf.get(rootId) ?? [])]
      while (pending.length > 0) {
        const id = pending.pop()
        if (seen.has(id)) continue
        seen.add(id)
        for (const child of childrenOf.get(id) ?? []) pending.push(child)
      }
      return seen.size
    }

    const ids = new Set([...scannedById.keys(), ...metaById.keys()])
    const visible = []
    let hiddenChildren = 0
    for (const id of ids) {
      const meta = metaById.get(id)
      const child = isChildOrigin(meta?.origin)
      if (child && !includeChildren) {
        hiddenChildren += 1
        continue
      }
      visible.push(id)
    }
    const titles = await readTitles(query, visible)

    const sessions = visible
      .map(id => {
        const entry = scannedById.get(id)
        const meta = metaById.get(id)
        const loaded = meta?.queryLive === true || (store !== undefined && store.get(id) !== undefined)
        return {
          id,
          slot: entry?.slot ?? null,
          title: titles.get(id) ?? null,
          cwd: meta?.cwd ?? null,
          // Only a live Agent means the conversation is actually open: a
          // session merely loaded by this very list must stay deletable
          // without confirmation beyond the ordinary one.
          live: agents !== undefined && agents.get(id) !== undefined,
          loaded,
          child: isChildOrigin(meta?.origin),
          origin: meta?.origin ?? null,
          parentSession: meta?.parentSession ?? null,
          descendants: countDescendants(id),
          agentPreset: meta?.agentPreset ?? null,
          createdAt: meta?.createdAt ?? null,
          persisted: entry !== undefined || meta?.persisted === true,
          modifiedAt: entry?.modifiedAt ?? meta?.createdAt ?? 0,
          bytes: entry?.bytes ?? 0,
        }
      })
      .sort((left, right) => right.modifiedAt - left.modifiedAt)
    return { sessions, hiddenChildren }
  }

  async function removeProjectionCache(sessionId) {
    const uuid = sessionId.replace(/^session-/, '')
    for (const name of new Set([`${sessionId}.json`, `${uuid}.json`])) {
      await fsp.rm(path.join(projectionCache, name), { force: true }).catch(() => {})
    }
  }

  async function isLiveSession(sessionId) {
    const agents = ctx.get('agents')
    return agents !== undefined && agents.get(sessionId) !== undefined
  }

  function workspaceDeleteError(error) {
    const name = error !== null && typeof error === 'object' ? error.name : ''
    const mapped = {
      WorkspaceUnknownSessionError: [404, 'missing'],
      WorkspaceSessionDeleteOriginError: [409, 'child'],
      WorkspaceSessionDeleteUnsupportedError: [409, 'unsupported'],
      WorkspaceSessionReleaseTimeoutError: [409, 'release-timeout'],
      SessionAlreadyOwnedError: [409, 'owned'],
      WorkspaceSessionDeleteFailedError: [423, 'delete-failed'],
    }[name]
    if (mapped !== undefined) {
      const payload = { ok: false, status: mapped[0], code: mapped[1] }
      if (Array.isArray(error.remainingSessionIds)) payload.remaining = error.remainingSessionIds
      return payload
    }
    return { ok: false, status: 500, code: 'failed', message: String(error?.message ?? error) }
  }

  /** Delete through DSH's own registry when this release provides it. */
  async function deleteViaWorkspaceRegistry(registry, sessionId) {
    let deleted
    try {
      deleted = await registry.deleteSession(sessionId)
    } catch (error) {
      return workspaceDeleteError(error)
    }
    const ids = Array.isArray(deleted) && deleted.length > 0 ? deleted.filter(id => typeof id === 'string') : [sessionId]
    for (const id of ids) await removeProjectionCache(id)
    return { ok: true, status: 200, removed: ids.length, deleted: ids, mode: 'delete' }
  }

  /** All sessions a permanent deletion of this root covers (subagents and side conversations). */
  async function collectDeletionSet(rootId) {
    const query = ctx.get('sessionQuery')
    if (query === undefined) return [rootId]
    const records = await query.listSessions().catch(() => [])
    const childrenOf = new Map()
    for (const record of records) {
      const header = record?.header
      if (header === undefined || typeof header.id !== 'string') continue
      if (typeof header.parentSession === 'string' && isChildOrigin(header.origin)) {
        const list = childrenOf.get(header.parentSession)
        if (list === undefined) childrenOf.set(header.parentSession, [header.id])
        else list.push(header.id)
      }
    }
    const seen = new Set([rootId])
    const pending = [...(childrenOf.get(rootId) ?? [])]
    while (pending.length > 0) {
      const id = pending.pop()
      if (seen.has(id)) continue
      seen.add(id)
      for (const child of childrenOf.get(id) ?? []) pending.push(child)
    }
    return [...seen]
  }

  /** Older DSH releases: archive first, then remove the log directories ourselves. */
  async function deleteLegacy(registry, sessionId, live) {
    // Tell the workspace registry first, while the log still exists: an
    // archived id leaves the sidebar without pointing at a vanished log.
    // With `stopActivity` the archive is what releases a remembered Agent.
    let archived = false
    if (registry !== undefined && typeof registry.archiveSession === 'function') {
      try {
        await registry.archiveSession(sessionId, live ? { stopActivity: true } : undefined)
        archived = true
      } catch (error) {
        const name = error !== null && typeof error === 'object' ? error.name : ''
        // An unknown session can still have an orphaned directory on disk.
        if (name !== 'WorkspaceUnknownSessionError') {
          return { ok: false, status: 409, code: 'archive-failed', message: String(error?.message ?? error) }
        }
      }
    }
    const ids = await collectDeletionSet(sessionId)
    if (live) {
      const anyLive = async () => {
        for (const id of ids) if (await isLiveSession(id)) return true
        return false
      }
      for (let attempt = 0; attempt < 25 && (await anyLive()); attempt += 1) {
        await new Promise(resolve => setTimeout(resolve, 200))
      }
      if (await anyLive()) {
        return { ok: false, status: 409, code: 'live', archived }
      }
    }

    const removed = []
    let failure = null
    const slots = await fsp.readdir(sessionsRoot, { withFileTypes: true }).catch(() => [])
    for (const id of ids) {
      let removedAny = false
      for (const slot of slots) {
        if (!slot.isDirectory()) continue
        const target = path.join(sessionsRoot, slot.name, id)
        const stat = await fsp.stat(target).catch(() => null)
        if (stat === null || !stat.isDirectory()) continue
        const done = await fsp.rm(target, { recursive: true, force: true }).then(
          () => true,
          error => {
            failure = String(error?.code ?? error?.message ?? error)
            return false
          },
        )
        if (done) removedAny = true
      }
      if (removedAny) removed.push(id)
    }

    for (const id of ids) await removeProjectionCache(id)

    if (removed.length === 0) {
      return {
        ok: false,
        status: failure === null ? 404 : 423,
        code: failure === null ? 'missing' : 'locked',
        archived,
      }
    }
    return { ok: true, status: 200, removed: removed.length, deleted: removed, archived, mode: 'legacy' }
  }

  async function deleteSession(sessionId, force) {
    if (!isValidSessionId(sessionId)) {
      return { ok: false, status: 400, code: 'invalid-id' }
    }
    const live = await isLiveSession(sessionId)
    if (live && force !== true) {
      return { ok: false, status: 409, code: 'live' }
    }
    const registry = ctx.get('workspaceRegistry')
    if (registry !== undefined && typeof registry.deleteSession === 'function') {
      return deleteViaWorkspaceRegistry(registry, sessionId)
    }
    return deleteLegacy(registry, sessionId, live)
  }

  function authorized(req) {
    if (req.headers[CSRF_HEADER] !== '1') return false
    const origin = req.headers.origin
    if (origin === undefined) return true
    return origin === ctx.webServer.getOrigin()
  }

  function route(resource, failureCode = 'failed') {
    return async (req, res) => {
      if (req.method !== 'POST') {
        res.writeHead(405, { allow: 'POST' })
        res.end()
        return
      }
      if (!authorized(req)) {
        send(res, 403, { ok: false, code: 'forbidden' })
        return
      }
      try {
        const result = await resource(req)
        send(res, result.status, result)
      } catch (error) {
        send(res, 500, { ok: false, code: failureCode, message: String(error?.message ?? error) })
      }
    }
  }

  const listRoute = route(async req => {
    const body = await readJsonBody(req)
    if (body === null) return { ok: false, status: 400, code: 'bad-body' }
    const described = await describeSessions({ includeChildren: body.includeChildren === true })
    return {
      ok: true,
      status: 200,
      sessions: described.sessions,
      hiddenChildren: described.hiddenChildren,
    }
  }, 'list-failed')

  const deleteRoute = route(async req => {
    const body = await readJsonBody(req)
    if (body === null) return { ok: false, status: 400, code: 'bad-body' }
    return deleteSession(body.sessionId, body.force === true)
  })

  ctx.effect(() => {
    const disposers = [
      ctx.webServer.register({ kind: 'exact', path: LIST_PATH, handler: listRoute }),
      ctx.webServer.register({ kind: 'exact', path: DELETE_PATH, handler: deleteRoute }),
    ]
    return () => {
      for (const dispose of disposers) dispose()
    }
  })
}
