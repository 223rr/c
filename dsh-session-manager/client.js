/**
 * Client half of the session-manager bundle.
 *
 * Registers the left sidebar entry (`sidebar.panellist`) and the central panel
 * it opens (`main`, keyed by the same id). The panel only reads and deletes
 * through the Host half's JSON routes; the durable session store is never
 * touched from the browser.
 */
window.__ModuleLoader__.load({
  id: 'dsh-session-manager',
  factory(require) {
    const React = require('react')
    const h = React.createElement

    const NS = 'session-manager'
    const LIST_ROUTE = '/plugin-session-manager/list'
    const DELETE_ROUTE = '/plugin-session-manager/delete'
    const PANEL_ID = 'session-manager'
    const CSRF_HEADERS = {
      'content-type': 'application/json',
      'x-dsh-session-manager': '1',
    }

    const DICT_EN = {
      'panel.title': 'Session manager',
      'panel.subtitle':
        'Every session saved on this machine. Deleting one removes its log and its sidebar entry for good.',
      'action.refresh': 'Refresh',
      'action.refreshing': 'Refreshing…',
      'action.delete': 'Delete',
      'action.cancel': 'Cancel',
      'action.confirm': 'Delete for good',
      'action.confirmLive': 'Stop and delete',
      'action.deleting': 'Deleting…',
      'action.deletingProgress': 'Deleting {done} of {total}…',
      'action.deleteSelected': 'Delete selected ({count})',
      'action.confirmSelected': 'Delete {count} for good',
      'action.confirmSelectedLive': 'Stop and delete {count}',
      'action.clearSelection': 'Clear',
      'filter.placeholder': 'Filter by title, folder or id',
      'filter.children': 'Show child sessions',
      'sort.label': 'Sort',
      'sort.recent': 'Recently updated',
      'sort.oldest': 'Oldest first',
      'sort.largest': 'Largest first',
      'sort.title': 'Title A–Z',
      'select.all': 'Select all shown',
      'select.row': 'Select session',
      'count.all': '{count} sessions',
      'count.matching': '{count} shown',
      'count.selected': '{count} selected',
      'badge.live': 'Open',
      'badge.child': 'Child',
      'badge.descendants': '{count} children',
      'hint.live': 'Still open in this app; deleting stops it first.',
      'hint.child': 'Child sessions are removed together with their parent session.',
      'hint.descendants': 'Deleting this session also permanently deletes its {count} child session(s).',
      'state.loading': 'Loading sessions…',
      'state.empty': 'No saved sessions.',
      'state.childrenOnly': 'Only child sessions exist. Turn on “Show child sessions” to see them.',
      'state.noMatch': 'No session matches this filter.',
      'state.untitled': 'Untitled session',
      'state.unknownFolder': 'Unknown folder',
      'confirm.title': 'Delete permanently?',
      'confirm.body': 'The log is removed from disk and cannot be restored.',
      'confirm.live': 'Still open: it is stopped first, then deleted for good.',
      'confirm.withDescendants': 'Delete this session and its {count} child session(s) permanently?',
      'confirm.liveWithDescendants': 'Stop and delete this session and its {count} child session(s)?',
      'confirm.batchTitle': 'Delete {count} sessions permanently?',
      'confirm.batchBody': 'Their logs are removed from disk and cannot be restored.',
      'confirm.batchLive': 'Some are still open: they are stopped first, then deleted for good.',
      'confirm.batchChildren': 'Child sessions of the selected sessions are deleted as well.',
      'notice.deleted': 'Session deleted.',
      'notice.deletedMany': '{count} sessions deleted.',
      'error.live': 'This session is still open and could not be released.',
      'error.child': 'A subagent session whose parent session still exists cannot be deleted alone; delete its parent session instead.',
      'error.archive-failed': 'The session could not be archived, so nothing was deleted.',
      'error.unsupported': 'This save backend does not support permanent deletion.',
      'error.release-timeout': 'The session is still busy; its work did not stop in time.',
      'error.owned': 'Another process is using this session right now.',
      'error.locked': 'Its log file is still held open; close the app and delete it again.',
      'error.delete-failed': 'The session could not be fully removed.',
      'error.invalid-id': 'That session id is not valid.',
      'error.missing': 'The session log is already gone.',
      'error.bad-body': 'The request was not valid.',
      'error.forbidden': 'This page is not allowed to change sessions.',
      'error.list-failed': 'Sessions could not be read.',
      'error.failed': 'The session could not be deleted.',
      'error.network': 'The Harness is unreachable.',
      'error.unknown': 'Something went wrong.',
    }

    const DICT_ZH = {
      'panel.title': '会话管理',
      'panel.subtitle': '列出本机保存的全部会话。删除会移除会话日志与侧边栏条目，无法恢复。',
      'action.refresh': '刷新',
      'action.refreshing': '刷新中…',
      'action.delete': '删除',
      'action.cancel': '取消',
      'action.confirm': '永久删除',
      'action.confirmLive': '停止并删除',
      'action.deleting': '正在删除…',
      'action.deletingProgress': '正在删除 {done}/{total}…',
      'action.deleteSelected': '删除所选（{count}）',
      'action.confirmSelected': '永久删除 {count} 个',
      'action.confirmSelectedLive': '停止并删除 {count} 个',
      'action.clearSelection': '取消选择',
      'filter.placeholder': '按标题、目录或 ID 筛选',
      'filter.children': '显示子会话',
      'sort.label': '排序',
      'sort.recent': '最近更新',
      'sort.oldest': '最早更新',
      'sort.largest': '占用最大',
      'sort.title': '标题 A–Z',
      'select.all': '全选当前列表',
      'select.row': '选择会话',
      'count.all': '共 {count} 个会话',
      'count.matching': '显示 {count} 个',
      'count.selected': '已选 {count} 个',
      'badge.live': '打开中',
      'badge.child': '子会话',
      'badge.descendants': '{count} 个子会话',
      'hint.live': '仍在运行中的应用里打开；删除会先停止它。',
      'hint.child': '子会话会随其主会话一起删除。',
      'hint.descendants': '删除此会话会连同其 {count} 个子会话一起永久删除。',
      'state.loading': '正在读取会话…',
      'state.empty': '没有已保存的会话。',
      'state.childrenOnly': '只有子会话。打开“显示子会话”后可查看。',
      'state.noMatch': '没有符合条件的会话。',
      'state.untitled': '未命名会话',
      'state.unknownFolder': '未知目录',
      'confirm.title': '确认永久删除？',
      'confirm.body': '日志会从磁盘移除，无法恢复。',
      'confirm.live': '仍在打开：先停止它，再永久删除。',
      'confirm.withDescendants': '连同其 {count} 个子会话一起永久删除？',
      'confirm.liveWithDescendants': '先停止，再连同其 {count} 个子会话一起永久删除？',
      'confirm.batchTitle': '确认永久删除 {count} 个会话？',
      'confirm.batchBody': '它们的日志会从磁盘移除，无法恢复。',
      'confirm.batchLive': '其中仍在打开：先停止它们，再永久删除。',
      'confirm.batchChildren': '所选的父会话的子会话也会一并删除。',
      'notice.deleted': '会话已删除。',
      'notice.deletedMany': '已删除 {count} 个会话。',
      'error.live': '该会话仍在运行中，未能释放。',
      'error.child': '由主会话派生的子代理会话不能单独删除，请改为删除其主会话。',
      'error.archive-failed': '会话归档失败，未执行删除。',
      'error.unsupported': '当前会话存储后端不支持永久删除。',
      'error.release-timeout': '会话仍被占用，相关工作未能及时停止。',
      'error.owned': '另一个进程正在使用该会话。',
      'error.locked': '日志文件仍被占用；关闭应用后再删一次。',
      'error.delete-failed': '会话未能完全删除。',
      'error.invalid-id': '会话 ID 无效。',
      'error.missing': '会话日志已不存在。',
      'error.bad-body': '请求内容无效。',
      'error.forbidden': '当前页面无权修改会话。',
      'error.list-failed': '无法读取会话列表。',
      'error.failed': '会话删除失败。',
      'error.network': '无法连接 Harness。',
      'error.unknown': '操作失败。',
    }

    const CSS = `
.sm-root { box-sizing: border-box; height: 100%; min-height: 0; overflow: auto; background: var(--dsw-alias-bg-base); color: var(--dsw-alias-label-primary); }
.sm-inner { max-width: 920px; margin: 0 auto; padding: 28px 24px 56px; display: flex; flex-direction: column; gap: 14px; }
.sm-head { display: flex; align-items: flex-start; justify-content: space-between; gap: 16px; }
.sm-title { margin: 0; font-size: 19px; font-weight: 600; line-height: 26px; }
.sm-title:focus { outline: none; }
.sm-sub { margin: 6px 0 0; font-size: 13px; line-height: 20px; color: var(--dsw-alias-label-secondary); max-width: 640px; }
.sm-toolbar { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; }
.sm-input { flex: 1 1 220px; min-width: 140px; height: 32px; padding: 0 10px; font: inherit; font-size: 13px; color: var(--dsw-alias-label-primary); background: var(--dsw-alias-bg-layer-1); border: 1px solid var(--dsw-alias-border-l1); border-radius: 8px; outline: none; }
.sm-input:focus { border-color: var(--dsw-alias-brand-primary); }
.sm-input::placeholder { color: var(--dsw-alias-label-secondary); }
.sm-select { height: 32px; padding: 0 8px; font: inherit; font-size: 13px; color: var(--dsw-alias-label-primary); background: var(--dsw-alias-bg-layer-1); border: 1px solid var(--dsw-alias-border-l1); border-radius: 8px; outline: none; cursor: pointer; }
.sm-select:focus { border-color: var(--dsw-alias-brand-primary); }
.sm-check-label { display: inline-flex; align-items: center; gap: 6px; font-size: 12px; color: var(--dsw-alias-label-secondary); white-space: nowrap; cursor: pointer; }
.sm-check { width: 15px; height: 15px; flex: none; accent-color: var(--dsw-alias-brand-primary); cursor: pointer; }
.sm-check:disabled { cursor: default; }
.sm-bar { display: flex; align-items: center; justify-content: space-between; gap: 10px; flex-wrap: wrap; }
.sm-stats { display: flex; align-items: center; gap: 10px; flex-wrap: wrap; font-size: 12px; color: var(--dsw-alias-label-secondary); }
.sm-count { font-size: 12px; color: var(--dsw-alias-label-secondary); white-space: nowrap; }
.sm-actions { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; }
.sm-batch { display: flex; align-items: center; justify-content: space-between; gap: 10px; flex-wrap: wrap; padding: 10px 12px; border-radius: 8px; border: 1px solid var(--dsw-alias-state-error-primary); background: var(--dsw-alias-bg-layer-1); }
.sm-batch-copy { display: flex; flex-direction: column; gap: 2px; min-width: 0; }
.sm-batch-title { font-size: 13px; font-weight: 500; }
.sm-batch-hint { font-size: 12px; color: var(--dsw-alias-label-secondary); }
.sm-list { list-style: none; margin: 0; padding: 0; border: 1px solid var(--dsw-alias-border-l1); border-radius: 10px; overflow: hidden; background: var(--dsw-alias-bg-layer-1); }
.sm-row { display: flex; align-items: center; gap: 10px; padding: 11px 12px; border-top: 1px solid var(--dsw-alias-border-l1); }
.sm-row:first-child { border-top: none; }
.sm-row:hover { background: var(--dsw-alias-bg-layer-2); }
.sm-main { min-width: 0; flex: 1 1 auto; display: flex; flex-direction: column; gap: 3px; }
.sm-name { font-size: 13px; font-weight: 500; line-height: 19px; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
.sm-name.is-untitled { color: var(--dsw-alias-label-secondary); font-weight: 400; }
.sm-meta { font-size: 12px; line-height: 17px; color: var(--dsw-alias-label-secondary); overflow: hidden; white-space: nowrap; text-overflow: ellipsis; }
.sm-btn { height: 30px; padding: 0 12px; font: inherit; font-size: 13px; border-radius: 8px; border: 1px solid var(--dsw-alias-border-l1); background: transparent; color: var(--dsw-alias-label-primary); cursor: pointer; white-space: nowrap; }
.sm-btn:hover:not(:disabled) { background: var(--dsw-alias-bg-layer-2); }
.sm-btn:disabled { opacity: .45; cursor: default; }
.sm-btn.is-danger { color: var(--dsw-alias-state-error-primary); border-color: var(--dsw-alias-state-error-primary); }
.sm-btn.is-quiet { color: var(--dsw-alias-label-secondary); }
.sm-badge { font-size: 11px; line-height: 18px; padding: 0 7px; border-radius: 999px; border: 1px solid var(--dsw-alias-state-success-primary); color: var(--dsw-alias-state-success-primary); white-space: nowrap; }
.sm-badge.is-child { border-color: var(--dsw-alias-border-l1); color: var(--dsw-alias-label-secondary); }
.sm-confirm { display: flex; align-items: center; gap: 8px; flex-wrap: wrap; justify-content: flex-end; }
.sm-confirm-label { font-size: 12px; line-height: 17px; color: var(--dsw-alias-state-error-primary); white-space: normal; max-width: 320px; text-align: right; }
.sm-note { padding: 10px 12px; border-radius: 8px; font-size: 13px; line-height: 19px; border: 1px solid var(--dsw-alias-border-l1); background: var(--dsw-alias-bg-layer-2); color: var(--dsw-alias-label-primary); }
.sm-note.is-error { border-color: var(--dsw-alias-state-error-primary); color: var(--dsw-alias-state-error-primary); }
.sm-empty { padding: 26px 16px; text-align: center; font-size: 13px; color: var(--dsw-alias-label-secondary); }
.sm-input:focus-visible, .sm-select:focus-visible, .sm-btn:focus-visible, .sm-check:focus-visible { outline: 2px solid var(--dsw-alias-brand-primary); outline-offset: 1px; }
`

    function formatBytes(bytes) {
      if (!Number.isFinite(bytes) || bytes <= 0) return null
      if (bytes < 1024) return `${bytes} B`
      if (bytes < 1024 * 1024) return `${(bytes / 1024).toFixed(1)} KB`
      if (bytes < 1024 * 1024 * 1024) return `${(bytes / (1024 * 1024)).toFixed(1)} MB`
      return `${(bytes / (1024 * 1024 * 1024)).toFixed(2)} GB`
    }

    function formatTime(value, locale) {
      if (!Number.isFinite(value) || value <= 0) return null
      try {
        return new Date(value).toLocaleString(locale, { hour12: false })
      } catch {
        return new Date(value).toISOString().slice(0, 16).replace('T', ' ')
      }
    }

    async function call(url, body) {
      let response
      try {
        response = await fetch(url, {
          method: 'POST',
          headers: CSRF_HEADERS,
          body: JSON.stringify(body ?? {}),
        })
      } catch {
        throw new Error('network')
      }
      const payload = await response.json().catch(() => null)
      const ok = payload !== null && payload.ok === true
      if (!response.ok || !ok) {
        const failure = new Error((payload && payload.code) || `http-${response.status}`)
        if (payload !== null && Array.isArray(payload.remaining)) failure.remaining = payload.remaining
        throw failure
      }
      return payload
    }

    function apply(ctx) {
      const t = ctx.locale.bind(NS)
      const locale = ctx.locale

      ctx.effect(() => {
        const disposers = [
          locale.register(NS, 'en', DICT_EN),
          locale.register(NS, 'zh', DICT_ZH),
          locale.register(NS, 'zh-CN', DICT_ZH),
        ]
        return () => {
          for (const dispose of disposers) dispose()
        }
      })

      /** Re-render on locale switch or dictionary arrival; `t` reads the active locale when called. */
      function useTranslate() {
        React.useSyncExternalStore(
          React.useCallback(fn => locale.subscribe(fn), []),
          React.useCallback(() => locale.getSnapshot(), []),
          React.useCallback(() => locale.getSnapshot(), []),
        )
        return t
      }

      function message(code) {
        const key = `error.${code}`
        const text = t(key)
        return text === key ? `${t('error.unknown')} (${code})` : text
      }

      function fill(key, vars) {
        return t(key).replace(/\{(\w+)\}/g, (match, name) => (name in vars ? String(vars[name]) : match))
      }

      function PanelIcon(props) {
        const size = props !== null && typeof props === 'object' && typeof props.size === 'number' ? props.size : 18
        const active = props !== null && typeof props === 'object' && props.active === true
        return h(
          'svg',
          {
            width: size,
            height: size,
            viewBox: '0 0 24 24',
            fill: 'none',
            'aria-hidden': 'true',
            style: { display: 'block', opacity: active ? 1 : 0.85 },
          },
          h('path', { d: 'M4 7h16', stroke: 'currentColor', strokeWidth: 1.6, strokeLinecap: 'round' }),
          h('path', {
            d: 'M9.2 7V5.6A1.6 1.6 0 0 1 10.8 4h2.4a1.6 1.6 0 0 1 1.6 1.6V7',
            stroke: 'currentColor',
            strokeWidth: 1.6,
            strokeLinecap: 'round',
          }),
          h('path', {
            d: 'M6.6 7l.8 11.2a1.6 1.6 0 0 0 1.6 1.5h6a1.6 1.6 0 0 0 1.6-1.5L17.4 7',
            stroke: 'currentColor',
            strokeWidth: 1.6,
            strokeLinejoin: 'round',
          }),
          h('path', {
            d: 'M10.3 10.8v5.4M13.7 10.8v5.4',
            stroke: 'currentColor',
            strokeWidth: 1.6,
            strokeLinecap: 'round',
          }),
        )
      }

      function Panel() {
        const translate = useTranslate()
        const [sessions, setSessions] = React.useState([])
        const [hiddenChildren, setHiddenChildren] = React.useState(0)
        const [loading, setLoading] = React.useState(true)
        const [ready, setReady] = React.useState(false)
        const [error, setError] = React.useState(null)
        const [notice, setNotice] = React.useState(null)
        const [filter, setFilter] = React.useState('')
        const [sort, setSort] = React.useState('recent')
        const [showChildren, setShowChildren] = React.useState(false)
        const [confirming, setConfirming] = React.useState(null)
        const [busy, setBusy] = React.useState(null)
        const [removeProgress, setRemoveProgress] = React.useState(null)
        const [selected, setSelected] = React.useState(() => new Set())
        const allCheckbox = React.useRef(null)
        const loadSeq = React.useRef(0)
        const panelRef = React.useRef(null)
        const openerRef = React.useRef(null)

        const load = React.useCallback(async () => {
          const seq = ++loadSeq.current
          setLoading(true)
          setError(null)
          try {
            const payload = await call(LIST_ROUTE, { includeChildren: showChildren })
            if (seq !== loadSeq.current) return
            const next = Array.isArray(payload.sessions) ? payload.sessions : []
            setSessions(next)
            setHiddenChildren(Number.isFinite(payload.hiddenChildren) ? payload.hiddenChildren : 0)
            setReady(true)
            setSelected(prev => {
              const valid = new Set(next.map(entry => entry.id))
              const kept = new Set()
              for (const id of prev) if (valid.has(id)) kept.add(id)
              return kept.size === prev.size ? prev : kept
            })
          } catch (failure) {
            if (seq !== loadSeq.current) return
            setError({ code: failure?.message ?? 'unknown' })
          } finally {
            if (seq === loadSeq.current) setLoading(false)
          }
        }, [showChildren])

        React.useEffect(() => {
          void load()
        }, [load])

        const removeMany = React.useCallback(async (ids, entriesById) => {
          if (ids.length === 0) return
          // A list request in flight must not put deleted rows back afterwards.
          loadSeq.current += 1
          setLoading(false)
          const busyKey = ids.length === 1 ? ids[0] : 'batch'
          setBusy(busyKey)
          setRemoveProgress({ done: 0, total: ids.length })
          setError(null)
          setNotice(null)
          const removed = new Set()
          let failure = null
          let done = 0
          for (const id of ids) {
            const entry = entriesById.get(id)
            try {
              const payload = await call(DELETE_ROUTE, { sessionId: id, force: entry?.live === true })
              const deleted = Array.isArray(payload.deleted) ? payload.deleted : []
              for (const gone of deleted) if (typeof gone === 'string') removed.add(gone)
              removed.add(id)
            } catch (failure) {
              const code = failure?.message ?? 'unknown'
              if (code === 'missing') {
                // Already gone (for example removed together with a parent).
                removed.add(id)
                done += 1
                setRemoveProgress({ done, total: ids.length })
                continue
              }
              failure = { code, id, title: entry?.title ?? null }
              break
            }
            done += 1
            setRemoveProgress({ done, total: ids.length })
          }
          if (removed.size > 0) {
            setSessions(current => current.filter(entry => !removed.has(entry.id)))
            setSelected(prev => {
              const kept = new Set()
              for (const id of prev) if (!removed.has(id)) kept.add(id)
              return kept
            })
            setNotice(removed.size === 1 ? { key: 'notice.deleted' } : { key: 'notice.deletedMany', count: removed.size })
          }
          setConfirming(null)
          setBusy(null)
          setRemoveProgress(null)
          if (failure !== null) setError(failure)
        }, [])

        const localeId = locale.getLocale().active
        const visible = React.useMemo(() => {
          let list = sessions
          if (!showChildren) list = list.filter(entry => entry.child !== true)
          const needle = filter.trim().toLowerCase()
          if (needle !== '') {
            list = list.filter(entry => {
              const title = (entry.title ?? '').toLowerCase()
              const folder = (entry.cwd ?? entry.slot ?? '').toLowerCase()
              const id = (entry.id ?? '').toLowerCase()
              return title.includes(needle) || folder.includes(needle) || id.includes(needle)
            })
          }
          const sorted = [...list]
          if (sort === 'oldest') sorted.sort((a, b) => a.modifiedAt - b.modifiedAt)
          else if (sort === 'largest') sorted.sort((a, b) => (b.bytes ?? 0) - (a.bytes ?? 0))
          else if (sort === 'title') {
            sorted.sort((a, b) => {
              const left = a.title ?? ''
              const right = b.title ?? ''
              try {
                return left.localeCompare(right, localeId || undefined)
              } catch {
                return left.localeCompare(right)
              }
            })
          } else sorted.sort((a, b) => b.modifiedAt - a.modifiedAt)
          return sorted
        }, [sessions, showChildren, filter, sort, localeId])

        const entriesById = React.useMemo(() => new Map(sessions.map(entry => [entry.id, entry])), [sessions])
        const shownIds = React.useMemo(() => visible.map(entry => entry.id), [visible])
        const allShownSelected = shownIds.length > 0 && shownIds.every(id => selected.has(id))
        const someShownSelected = shownIds.some(id => selected.has(id))
        const selectedCount = selected.size
        const totalBytes = React.useMemo(
          () => visible.reduce((sum, entry) => sum + (Number.isFinite(entry.bytes) ? entry.bytes : 0), 0),
          [visible],
        )

        React.useEffect(() => {
          if (allCheckbox.current !== null) {
            allCheckbox.current.indeterminate = someShownSelected && !allShownSelected
          }
        }, [someShownSelected, allShownSelected])

        React.useEffect(() => {
          const visibleSet = new Set(shownIds)
          setSelected(prev => {
            if (prev.size === 0) return prev
            let changed = false
            const kept = new Set()
            for (const id of prev) {
              if (visibleSet.has(id)) kept.add(id)
              else changed = true
            }
            return changed ? kept : prev
          })
        }, [shownIds])

        React.useEffect(() => {
          if (confirming === null) return
          const timer = setTimeout(() => {
            const root = panelRef.current
            if (!root) return
            const target = root.querySelector('[data-sm-confirm="true"]')
            if (target !== null && typeof target.focus === 'function') target.focus()
          }, 0)
          return () => clearTimeout(timer)
        }, [confirming])

        React.useEffect(() => {
          if (confirming === null) return
          const onKeyDown = event => {
            if (event.key === 'Escape' && busy === null) {
              event.preventDefault()
              setConfirming(null)
            }
          }
          window.addEventListener('keydown', onKeyDown)
          return () => window.removeEventListener('keydown', onKeyDown)
        }, [confirming, busy])

        const hadConfirm = React.useRef(false)
        React.useEffect(() => {
          const had = hadConfirm.current
          hadConfirm.current = confirming !== null
          if (!had || confirming !== null || busy !== null) return
          const root = panelRef.current
          if (!root) return
          let target = null
          const opener = openerRef.current
          if (opener !== null) {
            for (const element of root.querySelectorAll('[data-sm-row-delete]')) {
              if (element.getAttribute('data-sm-row-delete') === opener) {
                target = element
                break
              }
            }
          }
          if (target === null) target = root.querySelector('.sm-title')
          if (target !== null && typeof target.focus === 'function') target.focus()
        }, [confirming, busy])

        const toggleRow = id => {
          setSelected(prev => {
            const next = new Set(prev)
            if (next.has(id)) next.delete(id)
            else next.add(id)
            return next
          })
        }

        const toggleAll = checked => {
          setSelected(prev => {
            const next = new Set(prev)
            for (const id of shownIds) {
              if (checked) next.add(id)
              else next.delete(id)
            }
            return next
          })
        }

        const selectedLive = React.useMemo(
          () => visible.some(entry => selected.has(entry.id) && entry.live === true),
          [visible, selected],
        )

        const batchConfirming = confirming !== null && confirming.kind === 'batch'

        const listBody = (() => {
          if (error !== null && !ready) return null
          if (loading && !ready) return h('div', { className: 'sm-empty' }, translate('state.loading'))
          if (visible.length === 0) {
            if (sessions.length === 0) {
              if (filter.trim() === '' && hiddenChildren > 0) {
                return h('div', { className: 'sm-empty' }, translate('state.childrenOnly'))
              }
              return h('div', { className: 'sm-empty' }, translate('state.empty'))
            }
            return h('div', { className: 'sm-empty' }, translate('state.noMatch'))
          }
          return h(
            'ul',
            { className: 'sm-list' },
            visible.map(entry => {
              const untitled = entry.title === null || entry.title === undefined || entry.title === ''
              const title = untitled ? translate('state.untitled') : entry.title
              const parts = [entry.cwd ?? translate('state.unknownFolder')]
              const time = formatTime(entry.modifiedAt, localeId)
              if (time !== null) parts.push(time)
              const size = formatBytes(entry.bytes)
              if (size !== null) parts.push(size)
              const pending = confirming !== null && confirming.kind === 'one' && confirming.id === entry.id
              const parentStands =
                entry.origin === 'subagent' &&
                typeof entry.parentSession === 'string' &&
                sessions.some(other => other.id === entry.parentSession)
              const disabled = busy !== null || batchConfirming
              return h(
                'li',
                { className: 'sm-row', key: entry.id },
                h('input', {
                  type: 'checkbox',
                  className: 'sm-check',
                  checked: selected.has(entry.id),
                  disabled,
                  'aria-label': `${translate('select.row')} ${title}`,
                  onChange: () => toggleRow(entry.id),
                }),
                h(
                  'div',
                  { className: 'sm-main' },
                  h(
                    'div',
                    { className: 'sm-name' + (untitled ? ' is-untitled' : ''), title: entry.title ?? entry.id },
                    title,
                  ),
                  h(
                    'div',
                    { className: 'sm-meta', title: [entry.id, ...parts].join(' · ') },
                    parts.map((part, index) =>
                      h(React.Fragment, { key: index }, index === 0 ? null : ' · ', part),
                    ),
                  ),
                ),
                entry.descendants > 0
                  ? h(
                      'span',
                      { className: 'sm-badge is-child', title: fill('hint.descendants', { count: entry.descendants }) },
                      fill('badge.descendants', { count: entry.descendants }),
                    )
                  : null,
                entry.live === true
                  ? h('span', { className: 'sm-badge', title: translate('hint.live') }, translate('badge.live'))
                  : null,
                entry.child === true
                  ? h('span', { className: 'sm-badge is-child', title: translate('hint.child') }, translate('badge.child'))
                  : null,
                pending
                  ? h(
                      'div',
                      { className: 'sm-confirm' },
                      h(
                        'span',
                        {
                          className: 'sm-confirm-label',
                          title: entry.live === true ? translate('confirm.live') : translate('confirm.body'),
                        },
                        entry.descendants > 0
                          ? fill(entry.live === true ? 'confirm.liveWithDescendants' : 'confirm.withDescendants', {
                              count: entry.descendants,
                            })
                          : entry.live === true
                            ? translate('confirm.live')
                            : translate('confirm.title'),
                      ),
                      h(
                        'button',
                        {
                          type: 'button',
                          className: 'sm-btn is-danger',
                          'data-sm-confirm': 'true',
                          disabled: busy === entry.id,
                          onClick: () => void removeMany([entry.id], entriesById),
                        },
                        busy === entry.id
                          ? translate('action.deleting')
                          : entry.live === true
                            ? translate('action.confirmLive')
                            : translate('action.confirm'),
                      ),
                      h(
                        'button',
                        {
                          type: 'button',
                          className: 'sm-btn is-quiet',
                          disabled: busy !== null,
                          onClick: () => setConfirming(null),
                        },
                        translate('action.cancel'),
                      ),
                    )
                  : h(
                      'button',
                      {
                        type: 'button',
                        className: 'sm-btn is-danger',
                        'data-sm-row-delete': entry.id,
                        'aria-label': `${translate('action.delete')} ${title}`,
                        disabled: busy !== null || parentStands || batchConfirming,
                        title: parentStands
                          ? translate('hint.child')
                          : entry.live === true
                            ? translate('hint.live')
                            : translate('confirm.body'),
                        onClick: () => {
                          setNotice(null)
                          openerRef.current = entry.id
                          setConfirming({ kind: 'one', id: entry.id })
                        },
                      },
                      translate('action.delete'),
                    ),
              )
            }),
          )
        })()

        const batchIds = batchConfirming ? confirming.ids : []
        const batchLive = batchIds.some(id => entriesById.get(id)?.live === true)
        const batchHasChildren = batchIds.some(id => (entriesById.get(id)?.descendants ?? 0) > 0)

        return h(
          'div',
          { className: 'sm-root', ref: panelRef },
          h('style', null, CSS),
          h(
            'div',
            { className: 'sm-inner' },
            h(
              'header',
              { className: 'sm-head' },
              h(
                'div',
                null,
                h('h1', { className: 'sm-title', tabIndex: -1 }, translate('panel.title')),
                h('p', { className: 'sm-sub' }, translate('panel.subtitle')),
              ),
              h(
                'button',
                {
                  type: 'button',
                  className: 'sm-btn',
                  onClick: () => void load(),
                  disabled: loading || busy !== null || confirming !== null,
                },
                loading ? translate('action.refreshing') : translate('action.refresh'),
              ),
            ),
            h(
              'div',
              { className: 'sm-toolbar' },
              h('input', {
                className: 'sm-input',
                type: 'search',
                value: filter,
                placeholder: translate('filter.placeholder'),
                'aria-label': translate('filter.placeholder'),
                onChange: event => setFilter(event.target.value),
              }),
              h(
                'select',
                {
                  className: 'sm-select',
                  value: sort,
                  'aria-label': translate('sort.label'),
                  title: translate('sort.label'),
                  onChange: event => setSort(event.target.value),
                },
                h('option', { value: 'recent' }, translate('sort.recent')),
                h('option', { value: 'oldest' }, translate('sort.oldest')),
                h('option', { value: 'largest' }, translate('sort.largest')),
                h('option', { value: 'title' }, translate('sort.title')),
              ),
              h(
                'label',
                { className: 'sm-check-label' },
                h('input', {
                  type: 'checkbox',
                  className: 'sm-check',
                  checked: showChildren,
                  disabled: busy !== null || confirming !== null,
                  onChange: event => setShowChildren(event.target.checked),
                }),
                translate('filter.children'),
              ),
            ),
            h(
              'div',
              { className: 'sm-bar' },
              h(
                'div',
                { className: 'sm-stats' },
                h('input', {
                  ref: allCheckbox,
                  type: 'checkbox',
                  className: 'sm-check',
                  checked: allShownSelected,
                  disabled: shownIds.length === 0 || busy !== null || batchConfirming,
                  'aria-label': translate('select.all'),
                  title: translate('select.all'),
                  onChange: event => toggleAll(event.target.checked),
                }),
                h(
                  'span',
                  { className: 'sm-count' },
                  (filter.trim() !== '' || !showChildren
                    ? fill('count.matching', { count: visible.length })
                    : fill('count.all', { count: visible.length })) +
                    (totalBytes > 0 ? ` · ${formatBytes(totalBytes)}` : ''),
                ),
                selectedCount > 0
                  ? h('span', { className: 'sm-count' }, fill('count.selected', { count: selectedCount }))
                  : null,
              ),
              selectedCount > 0
                ? h(
                    'div',
                    { className: 'sm-actions' },
                    h(
                      'button',
                      {
                        type: 'button',
                        className: 'sm-btn is-danger',
                        disabled: busy !== null || batchConfirming,
                        onClick: () => {
                          setNotice(null)
                          openerRef.current = null
                          setConfirming({ kind: 'batch', ids: [...selected] })
                        },
                      },
                      fill('action.deleteSelected', { count: selectedCount }),
                    ),
                    h(
                      'button',
                      {
                        type: 'button',
                        className: 'sm-btn is-quiet',
                        disabled: busy !== null || batchConfirming,
                        onClick: () => setSelected(new Set()),
                      },
                      translate('action.clearSelection'),
                    ),
                  )
                : null,
            ),
            batchConfirming
              ? h(
                  'div',
                  {
                    className: 'sm-batch',
                    role: 'group',
                    'aria-label': fill('confirm.batchTitle', { count: batchIds.length }),
                  },
                  h(
                    'div',
                    { className: 'sm-batch-copy' },
                    h(
                      'span',
                      { className: 'sm-batch-title' },
                      fill('confirm.batchTitle', { count: batchIds.length }),
                    ),
                    h(
                      'span',
                      { className: 'sm-batch-hint' },
                      translate(batchLive ? 'confirm.batchLive' : 'confirm.batchBody'),
                    ),
                    batchHasChildren
                      ? h('span', { className: 'sm-batch-hint' }, translate('confirm.batchChildren'))
                      : null,
                  ),
                  h(
                    'div',
                    { className: 'sm-confirm' },
                    h(
                      'button',
                      {
                        type: 'button',
                        className: 'sm-btn is-danger',
                        'data-sm-confirm': 'true',
                        disabled: busy !== null,
                        onClick: () => void removeMany(batchIds, entriesById),
                      },
                      busy === 'batch' && removeProgress !== null
                        ? fill('action.deletingProgress', removeProgress)
                        : batchLive
                          ? fill('action.confirmSelectedLive', { count: batchIds.length })
                          : fill('action.confirmSelected', { count: batchIds.length }),
                    ),
                    h(
                      'button',
                      {
                        type: 'button',
                        className: 'sm-btn is-quiet',
                        disabled: busy !== null,
                        onClick: () => setConfirming(null),
                      },
                      translate('action.cancel'),
                    ),
                  ),
                )
              : null,
            error === null
              ? null
              : h(
                  'div',
                  { className: 'sm-note is-error', role: 'status' },
                  message(error.code) + (error.id ? ` (${error.title || error.id})` : ''),
                ),
            notice === null
              ? null
              : h(
                  'div',
                  { className: 'sm-note', role: 'status' },
                  notice.count === undefined ? translate(notice.key) : fill(notice.key, { count: notice.count }),
                ),
            listBody,
          ),
        )
      }

      ctx.slots.inject('sidebar.panellist', () =>
        ctx.slots.register(
          {
            name: 'sidebar.panellist',
            id: PANEL_ID,
            order: 40,
            label: () => t('panel.title'),
          },
          PanelIcon,
        ),
      )

      ctx.slots.inject('main', () =>
        ctx.slots.register({ name: 'main', key: PANEL_ID }, Panel),
      )
    }

    return { inject: ['slots', 'locale'], apply }
  },
})
