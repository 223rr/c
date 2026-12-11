// 用一个极简 HTTP 服务把任务管理器暴露给网页。
// 默认只监听 127.0.0.1；设置环境变量 TJ_BIND_ALL=1 可监听所有网卡（部署到服务器时用）。
// 公网访问时的鉴权交给前置的 nginx（Basic Auth）。
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <shellapi.h>
#define TJ_SEP "\\"
#else
#include "compat_posix.h"
#define TJ_SEP "/"
#endif

#include "task.h"

#include <algorithm>
#include <cctype>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <fcntl.h>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#ifndef _WIN32
#include <sys/file.h>
#endif

namespace {

#include "page_html.h"

// ---------- 字符串与 JSON 工具 ----------

std::string toLower(std::string text) {
    for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return text;
}

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin]))) ++begin;
    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
    return text.substr(begin, end - begin);
}

std::string jsonEscape(const std::string& text) {
    std::ostringstream out;
    for (unsigned char c : text) {
        switch (c) {
        case '"': out << "\\\""; break;
        case '\\': out << "\\\\"; break;
        case '\n': out << "\\n"; break;
        case '\r': out << "\\r"; break;
        case '\t': out << "\\t"; break;
        default:
            if (c < 0x20) {
                char buffer[7];
                std::snprintf(buffer, sizeof(buffer), "\\u%04x", c);
                out << buffer;
            } else {
                out << static_cast<char>(c);
            }
        }
    }
    return out.str();
}

// ---------------- 极简 JSON 读取（只用于读自己导出的备份） ----------------
std::string jsonUnescapeAt(const std::string& text, std::size_t& pos) {
    std::string out;
    while (pos < text.size()) {
        const char c = text[pos++];
        if (c == '"') break;
        if (c != '\\') { out.push_back(c); continue; }
        if (pos >= text.size()) break;
        const char esc = text[pos++];
        switch (esc) {
        case 'n': out.push_back('\n'); break;
        case 'r': out.push_back('\r'); break;
        case 't': out.push_back('\t'); break;
        case 'b': out.push_back('\b'); break;
        case 'f': out.push_back('\f'); break;
        case 'u': {
            if (pos + 4 <= text.size()) {
                int code = 0;
                for (int i = 0; i < 4; ++i) {
                    const char h = text[pos + i];
                    code = code * 16 + (h >= '0' && h <= '9' ? h - '0'
                                        : h >= 'a' && h <= 'f' ? h - 'a' + 10
                                        : h >= 'A' && h <= 'F' ? h - 'A' + 10 : 0);
                }
                pos += 4;
                if (code < 0x80) {
                    out.push_back(static_cast<char>(code));
                } else if (code < 0x800) {
                    out.push_back(static_cast<char>(0xC0 | (code >> 6)));
                    out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                } else {
                    out.push_back(static_cast<char>(0xE0 | (code >> 12)));
                    out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
                    out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
                }
            }
            break;
        }
        default: out.push_back(esc);
        }
    }
    return out;
}

std::string jsonGetString(const std::string& object, const std::string& key, const std::string& fallback = "") {
    const std::string needle = "\"" + key + "\"";
    const std::size_t at = object.find(needle);
    if (at == std::string::npos) return fallback;
    std::size_t pos = object.find(':', at + needle.size());
    if (pos == std::string::npos) return fallback;
    ++pos;
    while (pos < object.size() && std::isspace(static_cast<unsigned char>(object[pos]))) ++pos;
    if (pos >= object.size() || object[pos] != '"') return fallback;
    ++pos;
    return jsonUnescapeAt(object, pos);
}

long jsonGetInt(const std::string& object, const std::string& key, long fallback) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t at = object.find(needle);
    if (at == std::string::npos) return fallback;
    const std::size_t colon = object.find(':', at + needle.size());
    if (colon == std::string::npos) return fallback;
    std::size_t pos = colon + 1;
    while (pos < object.size() && std::isspace(static_cast<unsigned char>(object[pos]))) ++pos;
    long value = 0;
    bool any = false;
    while (pos < object.size() && std::isdigit(static_cast<unsigned char>(object[pos]))) {
        value = value * 10 + (object[pos] - '0');
        ++pos;
        any = true;
    }
    return any ? value : fallback;
}

bool jsonGetBool(const std::string& object, const std::string& key, bool fallback) {
    const std::string needle = "\"" + key + "\"";
    const std::size_t at = object.find(needle);
    if (at == std::string::npos) return fallback;
    const std::size_t colon = object.find(':', at + needle.size());
    if (colon == std::string::npos) return fallback;
    std::size_t pos = colon + 1;
    while (pos < object.size() && std::isspace(static_cast<unsigned char>(object[pos]))) ++pos;
    if (object.compare(pos, 4, "true") == 0) return true;
    if (object.compare(pos, 5, "false") == 0) return false;
    return fallback;
}

std::vector<std::string> jsonGetArray(const std::string& array) {
    std::vector<std::string> items;
    std::size_t pos = 0;
    while (pos < array.size()) {
        const std::size_t quote = array.find('"', pos);
        if (quote == std::string::npos) break;
        pos = quote + 1;
        items.push_back(jsonUnescapeAt(array, pos));
    }
    return items;
}

// 把对象数组里的每个 {...} 按花括号配对抠出来
std::vector<std::string> jsonSplitObjects(const std::string& text) {
    std::vector<std::string> objects;
    int depth = 0;
    std::size_t start = std::string::npos;
    bool inString = false;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (inString) {
            if (c == '\\') { ++i; continue; }
            if (c == '"') inString = false;
            continue;
        }
        if (c == '"') { inString = true; continue; }
        if (c == '{') {
            if (depth == 0) start = i;
            ++depth;
        } else if (c == '}') {
            --depth;
            if (depth == 0 && start != std::string::npos) {
                objects.push_back(text.substr(start, i - start + 1));
                start = std::string::npos;
            }
        }
    }
    return objects;
}

std::string urlDecode(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        const char c = text[i];
        if (c == '+') {
            out.push_back(' ');
        } else if (c == '%' && i + 2 < text.size() &&
                   std::isxdigit(static_cast<unsigned char>(text[i + 1])) &&
                   std::isxdigit(static_cast<unsigned char>(text[i + 2]))) {
            const std::string hex = text.substr(i + 1, 2);
            out.push_back(static_cast<char>(std::stoi(hex, nullptr, 16)));
            i += 2;
        } else {
            out.push_back(c);
        }
    }
    return out;
}

using Query = std::vector<std::pair<std::string, std::string>>;

Query parseQuery(const std::string& text) {
    Query query;
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t end = text.find('&', start);
        if (end == std::string::npos) end = text.size();
        const std::string item = text.substr(start, end - start);
        const std::size_t eq = item.find('=');
        if (eq != std::string::npos) {
            query.emplace_back(urlDecode(item.substr(0, eq)), urlDecode(item.substr(eq + 1)));
        } else if (!item.empty()) {
            query.emplace_back(urlDecode(item), std::string());
        }
        if (end == text.size()) break;
        start = end + 1;
    }
    return query;
}

std::string queryValue(const Query& query, const std::string& key, const std::string& fallback = "") {
    for (const auto& item : query) {
        if (item.first == key) return item.second;
    }
    return fallback;
}

bool parseInt(const std::string& text, int& value) {    if (text.empty()) return false;
    try {
        std::size_t used = 0;
        const int parsed = std::stoi(text, &used);
        if (used != text.size()) return false;
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

// 网页接口里 1/2/3 直接就是枚举值（1=低、2=中、3=高），
// 也接受「高/中/低」这类名字，和命令行保持一致。
bool priorityFromValue(const std::string& text, Priority& out) {
    int number = 0;
    if (parseInt(text, number)) {
        if (number < 1 || number > 3) return false;
        out = static_cast<Priority>(number);
        return true;
    }
    return parsePriority(text, out);
}

std::string tasksToJson(const std::vector<Task>& tasks) {
    std::ostringstream out;
    out << "{\"count\":" << tasks.size() << ",\"tasks\":[";
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        const Task& task = tasks[i];
        if (i) out << ',';
        out << "{\"id\":" << task.id
            << ",\"title\":\"" << jsonEscape(task.title) << "\""
            << ",\"done\":" << (task.done ? "true" : "false")
            << ",\"priority\":" << static_cast<int>(task.priority)
            << ",\"due\":\"" << jsonEscape(task.due) << "\""
            << ",\"target\":\"" << jsonEscape(task.target) << "\""
            << ",\"subs\":[";
        std::size_t subDone = 0;
        for (std::size_t s = 0; s < task.subs.size(); ++s) {
            if (s) out << ',';
            if (task.subs[s].done) ++subDone;
            out << "{\"title\":\"" << jsonEscape(task.subs[s].title) << "\""
                << ",\"done\":" << (task.subs[s].done ? "true" : "false") << "}";
        }
        out << "],\"subTotal\":" << task.subs.size()
            << ",\"subDone\":" << subDone
            << ",\"notes\":\"" << jsonEscape(task.notes) << "\""
            << ",\"repeat\":\"" << jsonEscape(task.repeat) << "\""
            << ",\"doneAt\":\"" << jsonEscape(task.doneAt) << "\""
            << ",\"spent\":" << task.spent
            << ",\"sticker\":\"" << jsonEscape(task.sticker) << "\""
            << ",\"tags\":[";
        for (std::size_t t = 0; t < task.tags.size(); ++t) {
            if (t) out << ',';
            out << "\"" << jsonEscape(task.tags[t]) << "\"";
        }
        out << "],\"files\":[";
        for (std::size_t f = 0; f < task.files.size(); ++f) {
            if (f) out << ',';
            out << "\"" << jsonEscape(task.files[f]) << "\"";
        }
        out << "]}";
    }
    out << "]}";
    return out.str();
}

std::string errorJson(const std::string& message) {
    return "{\"error\":\"" + jsonEscape(message) + "\"}";
}

// ---------- HTTP ----------

std::string readRequestText(SOCKET client) {
    std::string request;
    char buffer[4096];
    while (request.find("\r\n\r\n") == std::string::npos && request.size() < 65536) {
        const int received = recv(client, buffer, sizeof(buffer), 0);
        if (received <= 0) break;
        request.append(buffer, static_cast<std::size_t>(received));
    }
    return request;
}

void writeAll(SOCKET client, const std::string& text) {
    std::size_t sent = 0;
    while (sent < text.size()) {
        const int chunk = send(client, text.data() + sent,
                               static_cast<int>(text.size() - sent), 0);
        if (chunk <= 0) return;
        sent += static_cast<std::size_t>(chunk);
    }
}

void respond(SOCKET client, int status, const char* statusText, const char* contentType,
             const std::string& body, const std::string& extraHeaders = "") {
    std::ostringstream head;
    head << "HTTP/1.1 " << status << " " << statusText << "\r\n"
         << "Content-Type: " << contentType << "; charset=utf-8\r\n";
    if (!extraHeaders.empty()) head << extraHeaders;
    head << "Content-Length: " << body.size() << "\r\n"
         << "Cache-Control: no-store\r\n"
         << "Connection: close\r\n\r\n";
    writeAll(client, head.str() + body);
}

// 数据文件放在可执行文件旁边，和命令行版共用同一份 tasks.txt。
std::string defaultDataPath(const char* argv0) {
    const std::string exe = argv0 ? argv0 : "";
    const std::size_t slash = exe.find_last_of("\\/");
    if (slash == std::string::npos) return "tasks.txt";
    return exe.substr(0, slash + 1) + "tasks.txt";
}

std::string dirOf(const std::string& path) {
    const std::size_t slash = path.find_last_of("\\/");
    return slash == std::string::npos ? std::string(".") : path.substr(0, slash);
}

#ifdef _WIN32
std::wstring toWide(const std::string& text) {
    if (text.empty()) return std::wstring();
    const int need = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    std::wstring out(static_cast<std::size_t>(need), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &out[0], need);
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}
#endif

// 逐级创建目录，相当于 mkdir -p；已存在的层级会被忽略
void ensureDir(const std::string& path) {    if (path.empty()) return;
    for (std::size_t i = 1; i < path.size(); ++i) {
        if (path[i] != '/' && path[i] != '\\') continue;
        const std::string part = path.substr(0, i);
        if (part.empty() || part == ".") continue;
        CreateDirectoryA(part.c_str(), nullptr);
    }
    CreateDirectoryA(path.c_str(), nullptr);
}

// 跨进程写锁：POSIX 用 flock，Windows 靠独占打开同目录的 .lock 文件
class ScopedFileLock {
public:
    explicit ScopedFileLock(const std::string& path) {
        const std::string lockPath = path + ".lock";
#ifdef _WIN32
        const std::wstring wide = toWide(lockPath);
        handle_ = CreateFileW(wide.c_str(), GENERIC_WRITE, 0, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
#else
        fd_ = ::open(lockPath.c_str(), O_CREAT | O_RDWR, 0644);
        if (fd_ >= 0) ::flock(fd_, LOCK_EX);
#endif
    }

    ~ScopedFileLock() {
#ifdef _WIN32
        if (handle_ != INVALID_HANDLE_VALUE) CloseHandle(handle_);
#else
        if (fd_ >= 0) {
            ::flock(fd_, LOCK_UN);
            ::close(fd_);
        }
#endif
    }

    ScopedFileLock(const ScopedFileLock&) = delete;
    ScopedFileLock& operator=(const ScopedFileLock&) = delete;

private:
#ifdef _WIN32
    HANDLE handle_ = INVALID_HANDLE_VALUE;
#else
    int fd_ = -1;
#endif
};

std::string attachmentsDir(const std::string& dataPath) {
    return dirOf(dataPath) + TJ_SEP + "attachments";
}

// 手账表面装饰（贴纸/照片）单独放一个目录，位置存在 decor.txt
struct Decor {
    std::string name;
    double x = 50;
    double y = 30;
    double scale = 1;
    double rot = 0;
};

std::string decorDir(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "decor"; }

// 用户自定义音效：点击音效 click.*、背景音乐 bgm.*，文件名记在 audio/list.txt
std::string audioDir(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "audio"; }
std::string audioListFile(const std::string& dataPath) { return audioDir(dataPath) + TJ_SEP + "list.txt"; }

std::map<std::string, std::string> loadAudioList(const std::string& dataPath) {
    std::map<std::string, std::string> items;
    std::ifstream in(audioListFile(dataPath));
    std::string line;
    while (std::getline(in, line)) {
        const std::size_t tab = line.find('\t');
        if (tab == std::string::npos) continue;
        items[line.substr(0, tab)] = line.substr(tab + 1);
    }
    return items;
}

bool saveAudioList(const std::string& dataPath, const std::map<std::string, std::string>& items) {
    ensureDir(audioDir(dataPath));
    std::ofstream out(audioListFile(dataPath));
    if (!out) return false;
    for (const auto& item : items) out << item.first << "\t" << item.second << "\n";
    return static_cast<bool>(out);
}std::string decorFile(const std::string& dataPath) { return dirOf(dataPath) + TJ_SEP + "decor.txt"; }

std::vector<Decor> loadDecor(const std::string& path) {
    std::vector<Decor> items;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        // 文件名里可能带空格，所以用制表符分隔
        std::vector<std::string> parts;
        std::size_t start = 0;
        while (true) {
            const std::size_t tab = line.find('\t', start);
            if (tab == std::string::npos) { parts.push_back(line.substr(start)); break; }
            parts.push_back(line.substr(start, tab - start));
            start = tab + 1;
        }
        if (parts.size() != 5 || parts[0].empty()) continue;

        Decor item;
        item.name = parts[0];
        try {
            item.x = std::stod(parts[1]);
            item.y = std::stod(parts[2]);
            item.scale = std::stod(parts[3]);
            item.rot = std::stod(parts[4]);
        } catch (...) {
            continue;
        }
        items.push_back(item);
    }
    return items;
}

bool saveDecor(const std::string& path, const std::vector<Decor>& items) {
    std::ofstream out(path);
    if (!out) return false;
    for (const Decor& item : items) {
        out << item.name << "\t" << item.x << "\t" << item.y << "\t"
            << item.scale << "\t" << item.rot << "\n";
    }
    return static_cast<bool>(out);
}

std::string decorJson(const std::vector<Decor>& items) {
    std::ostringstream out;
    out << "{\"count\":" << items.size() << ",\"items\":[";
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i) out << ',';
        out << "{\"name\":\"" << jsonEscape(items[i].name) << "\""
            << ",\"x\":" << items[i].x << ",\"y\":" << items[i].y
            << ",\"scale\":" << items[i].scale << ",\"rot\":" << items[i].rot << "}";
    }
    out << "]}";
    return out.str();
}

double queryNumber(const Query& query, const std::string& key, double fallback) {
    const std::string text = queryValue(query, key);
    if (text.empty()) return fallback;
    try {
        return std::stod(text);
    } catch (...) {
        return fallback;
    }
}

// 只保留能安全落盘的文件名字符，挡掉路径分隔符和 ..
std::string sanitizeName(const std::string& name) {
    std::string out;
    for (char c : name) {
        const unsigned char u = static_cast<unsigned char>(c);
        if (u < 0x20) continue;
        if (c == '\\' || c == '/' || c == ':' || c == '*' || c == '?' ||
            c == '"' || c == '<' || c == '>' || c == '|') continue;
        out.push_back(c);
    }
    if (out.empty() || out == "." || out == "..") out = "file";
    return out;
}

std::size_t contentLengthOf(const std::string& request) {
    const std::string key = "Content-Length:";
    std::size_t at = request.find(key);
    if (at == std::string::npos) return 0;
    at += key.size();
    while (at < request.size() && (request[at] == ' ' || request[at] == '\t')) ++at;
    std::size_t end = at;
    while (end < request.size() && std::isdigit(static_cast<unsigned char>(request[end]))) ++end;
    if (end == at) return 0;
    return static_cast<std::size_t>(std::stoull(request.substr(at, end - at)));
}

std::string readBody(SOCKET client, const std::string& request, std::size_t length) {
    std::string body;
    const std::size_t headEnd = request.find("\r\n\r\n");
    if (headEnd != std::string::npos) body = request.substr(headEnd + 4);
    while (body.size() < length) {
        char buffer[8192];
        const int received = recv(client, buffer, sizeof(buffer), 0);
        if (received <= 0) break;
        body.append(buffer, static_cast<std::size_t>(received));
    }
    if (body.size() > length) body.resize(length);
    return body;
}

bool writeFileBytes(const std::string& path, const std::string& data) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    return static_cast<bool>(out);
}

bool readFileBytes(const std::string& path, std::string& data) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    std::ostringstream buffer;
    buffer << in.rdbuf();
    data = buffer.str();
    return true;
}

// 本地日期字符串，offsetDays 可前后偏移。
std::string localDateString(int offsetDays = 0) {
    std::time_t now = std::time(nullptr);
    now += static_cast<std::time_t>(offsetDays) * 24 * 60 * 60;
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char buffer[11] = {};
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d",
                  local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
    return buffer;
}

std::string reviewsPath(const std::string& dataPath) {
    return dirOf(dataPath) + "\\reviews.txt";
}

std::string escapeLine(const std::string& text) {
    std::string out;
    for (char c : text) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c != '\r') out.push_back(c);
    }
    return out;
}

std::string unescapeLine(const std::string& text) {
    std::string out;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == '\\' && i + 1 < text.size()) {
            if (text[i + 1] == 'n') { out.push_back('\n'); ++i; continue; }
            if (text[i + 1] == '\\') { out.push_back('\\'); ++i; continue; }
        }
        out.push_back(text[i]);
    }
    return out;
}

struct Review {
    std::string date;
    std::string mood;
    std::string text;
};

// 读出全部复盘记录：日期 / 心情 / 感想
std::vector<Review> loadReviews(const std::string& path) {
    std::vector<Review> items;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        std::vector<std::string> parts;
        std::size_t start = 0;
        while (true) {
            const std::size_t tab = line.find('\t', start);
            if (tab == std::string::npos) { parts.push_back(line.substr(start)); break; }
            parts.push_back(line.substr(start, tab - start));
            start = tab + 1;
        }
        if (parts.empty()) continue;
        Review item;
        item.date = parts[0];
        if (parts.size() >= 3) {
            item.mood = parts[1];
            item.text = unescapeLine(parts[2]);
        } else if (parts.size() == 2) {
            item.text = unescapeLine(parts[1]); // 旧格式：只有日期和感想
        }
        items.push_back(item);
    }
    return items;
}

bool saveReviews(const std::string& path, const std::vector<Review>& items) {
    std::ofstream out(path);
    if (!out) return false;
    for (const Review& item : items) {
        out << item.date << "\t" << item.mood << "\t" << escapeLine(item.text) << "\n";
    }
    return static_cast<bool>(out);
}

// 重复任务的下一次日期：daily +1 天，weekly +7 天，monthly +1 个月（月末自动收敛）
int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2) {
        const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        return leap ? 29 : 28;
    }
    return days[month - 1];
}

std::string shiftDate(const std::string& date, const std::string& repeat) {
    if (date.size() != 10 || repeat.empty()) return date;
    int y = std::stoi(date.substr(0, 4));
    int m = std::stoi(date.substr(5, 2));
    int d = std::stoi(date.substr(8, 2));

    if (repeat == "monthly") {
        m += 1;
        if (m > 12) { m = 1; y += 1; }
        d = std::min(d, daysInMonth(y, m));
    } else if (repeat == "weekly") {
        d += 7;
    } else if (repeat == "daily") {
        d += 1;
    } else {
        return date;
    }

    while (d > daysInMonth(y, m)) {
        d -= daysInMonth(y, m);
        m += 1;
        if (m > 12) { m = 1; y += 1; }
    }

    char buffer[11] = {};
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", y, m, d);
    return buffer;
}

// 写数据文件前先拿跨进程锁，避免两个实例同时写同一份 tasks.txt
// 每天保存一份 tasks.txt 快照到同目录的 backups.txt，只保留最近 14 份
void recordDailyBackup(const std::string& dataPath) {
    std::string current;
    if (!readFileBytes(dataPath, current) || current.empty()) return;

    const std::string path = dirOf(dataPath) + TJ_SEP + "backups.txt";
    const std::string marker = "@@ " + localDateString() + "\n";

    std::string history;
    readFileBytes(path, history);
    if (history.find(marker) != std::string::npos) return; // 今天已经存过

    history += marker + current;
    if (history.back() != '\n') history.push_back('\n');

    // 太长就只保留最近 14 段
    if (history.size() > 400 * 1024) {
        std::vector<std::size_t> marks;
        for (std::size_t pos = history.find("@@ "); pos != std::string::npos;
             pos = history.find("@@ ", pos + 3)) {
            marks.push_back(pos);
        }
        if (marks.size() > 14) {
            history = history.substr(marks[marks.size() - 14]);
        }
    }
    writeFileBytes(path, history);
}

void saveTasksLocked(TaskManager& manager, const std::string& path) {
    ScopedFileLock lock(path);
    recordDailyBackup(path);
    manager.save(path);
}

const char* mimeOf(const std::string& name) {    const std::size_t dot = name.find_last_of('.');
    std::string ext = dot == std::string::npos ? "" : name.substr(dot);
    for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (ext == ".png") return "image/png";
    if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
    if (ext == ".gif") return "image/gif";
    if (ext == ".pdf") return "application/pdf";
    if (ext == ".m4a") return "audio/mp4";
    if (ext == ".mp3") return "audio/mpeg";
    if (ext == ".wav") return "audio/wav";
    if (ext == ".ogg" || ext == ".oga") return "audio/ogg";
    if (ext == ".flac") return "audio/flac";
    if (ext == ".txt" || ext == ".md") return "text/plain";
    return "application/octet-stream";
}

// ---------------- 账号与会话 ----------------
// 多用户模式下，每个账号的数据放在 <程序目录>/users/<用户名>/ 下。

struct Sha256 {
    std::uint32_t state[8];
    std::uint64_t bits = 0;
    unsigned char buffer[64];
    std::size_t used = 0;

    Sha256() {
        static const std::uint32_t init[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                                              0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
        for (int i = 0; i < 8; ++i) state[i] = init[i];
    }

    static std::uint32_t rotr(std::uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

    void block(const unsigned char* p) {
        static const std::uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        std::uint32_t w[64];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<std::uint32_t>(p[i * 4]) << 24) |
                   (static_cast<std::uint32_t>(p[i * 4 + 1]) << 16) |
                   (static_cast<std::uint32_t>(p[i * 4 + 2]) << 8) |
                   static_cast<std::uint32_t>(p[i * 4 + 3]);
        }
        for (int i = 16; i < 64; ++i) {
            const std::uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const std::uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        std::uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
        std::uint32_t e = state[4], f = state[5], g = state[6], h = state[7];
        for (int i = 0; i < 64; ++i) {
            const std::uint32_t s1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            const std::uint32_t ch = (e & f) ^ ((~e) & g);
            const std::uint32_t t1 = h + s1 + ch + k[i] + w[i];
            const std::uint32_t s0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            const std::uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const std::uint32_t t2 = s0 + maj;
            h = g; g = f; f = e; e = d + t1;
            d = c; c = b; b = a; a = t1 + t2;
        }
        state[0] += a; state[1] += b; state[2] += c; state[3] += d;
        state[4] += e; state[5] += f; state[6] += g; state[7] += h;
    }

    void update(const unsigned char* data, std::size_t len) {
        bits += static_cast<std::uint64_t>(len) * 8;
        while (len > 0) {
            const std::size_t take = std::min(len, 64 - used);
            std::memcpy(buffer + used, data, take);
            used += take;
            data += take;
            len -= take;
            if (used == 64) { block(buffer); used = 0; }
        }
    }

    std::string final() {
        const std::uint64_t totalBits = bits;
        const unsigned char pad = 0x80;
        update(&pad, 1);
        const unsigned char zero = 0;
        while (used != 56) update(&zero, 1);
        unsigned char length[8];
        for (int i = 0; i < 8; ++i) length[i] = static_cast<unsigned char>((totalBits >> (56 - i * 8)) & 0xff);
        update(length, 8);

        std::string out;
        out.reserve(64);
        for (int i = 0; i < 8; ++i) {
            for (int shift = 28; shift >= 0; shift -= 4) {
                const int digit = (state[i] >> shift) & 0xf;
                out.push_back(static_cast<char>(digit < 10 ? '0' + digit : 'a' + digit - 10));
            }
        }
        return out;
    }
};

std::string sha256Hex(const std::string& text) {
    Sha256 sha;
    sha.update(reinterpret_cast<const unsigned char*>(text.data()), text.size());
    return sha.final();
}

// 口令哈希：新格式 s2$<hash>，多轮拉伸；老的单轮哈希仍然可以校验，登录时顺便升级
const int kHashRounds = 4000;

std::string stretchHash(const std::string& salt, const std::string& pass) {
    std::string value = sha256Hex(salt + pass);
    for (int i = 1; i < kHashRounds; ++i) {
        value = sha256Hex(value + salt);
    }
    return "s2$" + value;
}

bool verifyPassword(const std::string& salt, const std::string& pass, const std::string& stored) {
    if (stored.compare(0, 3, "s2$") == 0) return stored == stretchHash(salt, pass);
    return stored == sha256Hex(salt + pass);
}

bool passwordNeedsUpgrade(const std::string& stored) {
    return stored.compare(0, 3, "s2$") != 0;
}

std::string randomToken() {
    static std::mt19937_64 rng(static_cast<std::uint64_t>(std::time(nullptr)) ^
                               std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 15);
    const char* hex = "0123456789abcdef";
    std::string token;
    for (int i = 0; i < 40; ++i) token.push_back(hex[dist(rng)]);
    return token;
}

// 会话带过期时间，避免 sessions.txt 无限增长
struct Session {
    std::string user;
    std::int64_t expires = 0;
};

std::int64_t nowSeconds() { return static_cast<std::int64_t>(std::time(nullptr)); }

const std::int64_t kSessionTtl = 30 * 24 * 60 * 60; // 30 天

std::string headerValue(const std::string& request, const std::string& name);

// 简单的滑动窗口限流：同一 IP 对登录/注册/找回的尝试次数
struct RateLimiter {
    std::mutex mutex;
    std::map<std::string, std::deque<std::int64_t>> hits;

    bool allow(const std::string& key, std::size_t limit, std::int64_t windowSeconds) {
        std::lock_guard<std::mutex> guard(mutex);
        std::deque<std::int64_t>& queue = hits[key];
        const std::int64_t now = nowSeconds();
        while (!queue.empty() && now - queue.front() > windowSeconds) queue.pop_front();
        if (queue.size() >= limit) return false;
        queue.push_back(now);
        return true;
    }
};

RateLimiter gRateLimiter;

std::string clientAddress(const std::string& request) {
    std::string ip = headerValue(request, "X-Real-IP:");
    if (ip.empty()) ip = headerValue(request, "X-Forwarded-For:");
    if (ip.empty()) return "local";
    const std::size_t comma = ip.find(',');
    if (comma != std::string::npos) ip = ip.substr(0, comma);
    return trim(ip);
}

std::string usersFilePath(const std::string& base) { return base + TJ_SEP + "users.txt"; }
std::string sessionsFilePath(const std::string& base) { return base + TJ_SEP + "sessions.txt"; }
std::string recoveryFilePath(const std::string& base) { return base + TJ_SEP + "recovery.txt"; }

void saveUsersFile(const std::string& baseDir,
                   const std::map<std::string, std::pair<std::string, std::string>>& users) {
    ScopedFileLock lock(usersFilePath(baseDir));
    const std::string path = usersFilePath(baseDir);
    const std::string temp = path + ".tmp";
    {
        std::ofstream out(temp);
        if (!out) return;
        for (const auto& item : users) {
            out << item.first << "\t" << item.second.first << "\t" << item.second.second << "\n";
        }
    }
    std::remove(path.c_str());
    std::rename(temp.c_str(), path.c_str());
}

// 密保：recovery.txt 每行 账号\t盐\t答案哈希\t问题
struct Recovery {
    std::string salt;
    std::string hash;
    std::string question;
};

std::map<std::string, Recovery> loadRecovery(const std::string& baseDir) {
    std::map<std::string, Recovery> items;
    std::ifstream in(recoveryFilePath(baseDir));
    std::string line;
    while (std::getline(in, line)) {
        const std::size_t a = line.find('\t');
        if (a == std::string::npos) continue;
        const std::size_t b = line.find('\t', a + 1);
        if (b == std::string::npos) continue;
        const std::size_t c = line.find('\t', b + 1);
        if (c == std::string::npos) continue;
        Recovery item;
        item.salt = line.substr(a + 1, b - a - 1);
        item.hash = line.substr(b + 1, c - b - 1);
        item.question = line.substr(c + 1);
        items[line.substr(0, a)] = item;
    }
    return items;
}

bool saveRecovery(const std::string& baseDir, const std::map<std::string, Recovery>& items) {
    const std::string temp = recoveryFilePath(baseDir) + ".tmp";
    {
        std::ofstream out(temp);
        if (!out) return false;
        for (const auto& item : items) {
            out << item.first << "\t" << item.second.salt << "\t" << item.second.hash << "\t"
                << item.second.question << "\n";
        }
    }
    std::remove(recoveryFilePath(baseDir).c_str());
    return std::rename(temp.c_str(), recoveryFilePath(baseDir).c_str()) == 0;
}

std::string normalizeAnswer(std::string answer) {
    // 答案忽略大小写和首尾空格
    answer = trim(answer);
    for (char& c : answer) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return answer;
}

std::string userDataDir(const std::string& base, const std::string& user) {
    return base + TJ_SEP + "users" + TJ_SEP + user;
}

// 只允许字母数字、下划线、短横线、汉字等安全字符，防止路径穿越
std::string sanitizeUser(const std::string& name) {
    std::string out;
    for (unsigned char c : name) {
        if (c >= 0x80) { out.push_back(static_cast<char>(c)); continue; }
        if (std::isalnum(c) || c == '_' || c == '-') out.push_back(static_cast<char>(c));
    }
    if (out.size() > 32) out.resize(32);
    return out;
}

// 注册/登录只认 ^[A-Za-z0-9_]{3,20}$，从源头挡掉 ../ 之类的名字
bool validAccountName(const std::string& name) {
    if (name.size() < 3 || name.size() > 20) return false;
    for (unsigned char c : name) {
        if (!(std::isalnum(c) || c == '_')) return false;
    }
    return true;
}

// 会话 Cookie 的属性：HTTPS 下加 Secure，防中间人偷 cookie
std::string sessionCookie(const std::string& token, bool secure, int maxAge) {
    std::string cookie = "Set-Cookie: tj_session=" + token + "; Path=/; HttpOnly; SameSite=Lax; Max-Age=" +
                         std::to_string(maxAge);
    if (secure) cookie += "; Secure";
    return cookie + "\r\n";
}

// CSRF 双提交 Cookie：前端读得到，用于写操作随请求头带上
std::string csrfCookie(const std::string& value, bool secure, int maxAge) {
    std::string cookie = "Set-Cookie: tj_csrf=" + value + "; Path=/; SameSite=Lax; Max-Age=" +
                         std::to_string(maxAge);
    if (secure) cookie += "; Secure";
    return cookie + "\r\n";
}

// 服务器本地控制台用：重置某个账号的密码
int resetPassword(const std::string& baseDir, const std::string& name) {
    if (!validAccountName(name)) {
        std::cerr << "invalid account name (3-20 letters, digits or underscore)\n";
        return 2;
    }

    std::vector<std::pair<std::string, std::string>> lines; // name -> "salt\thash"
    bool found = false;
    {
        std::ifstream in(usersFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t a = line.find('\t');
            const std::size_t b = a == std::string::npos ? std::string::npos : line.find('\t', a + 1);
            if (a == std::string::npos || b == std::string::npos) continue;
            const std::string key = line.substr(0, a);
            if (key == name) found = true;
            lines.emplace_back(key, line /* 保留整行 */);
        }
    }
    if (!found) {
        std::cerr << "no such account: " << name << "\n";
        return 1;
    }

    std::cout << "new password for " << name << ": " << std::flush;
    std::string pass;
    if (!std::getline(std::cin, pass) || pass.size() < 4) {
        std::cerr << "password too short (>= 4)\n";
        return 2;
    }

    const std::string salt = randomToken().substr(0, 16);
    const std::string hash = stretchHash(salt, pass);

    std::ofstream out(usersFilePath(baseDir));
    for (const auto& item : lines) {
        if (item.first == name) {
            out << name << "\t" << salt << "\t" << hash << "\n";
        } else {
            out << item.second << "\n";
        }
    }
    out.close();

    // 该账号的旧会话全部作废
    std::vector<std::string> kept;
    {
        std::ifstream in(sessionsFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t first = line.find('\t');
            if (first == std::string::npos) continue;
            const std::size_t second = line.find('\t', first + 1);
            const std::string user = line.substr(first + 1, second == std::string::npos
                                                             ? std::string::npos
                                                             : second - first - 1);
            if (user != name) kept.push_back(line);
        }
    }
    std::ofstream sout(sessionsFilePath(baseDir));
    for (const std::string& line : kept) sout << line << "\n";

    std::cout << "password updated for " << name << "\n";
    return 0;
}

std::string headerValue(const std::string& request, const std::string& name) {
    std::size_t at = request.find("\r\n" + name);
    if (at == std::string::npos) {
        if (request.compare(0, name.size(), name) == 0) at = 0;
        else return {};
    } else {
        at += 2;
    }
    std::size_t start = at + name.size();
    while (start < request.size() && (request[start] == ' ' || request[start] == '\t')) ++start;
    std::size_t end = start;
    while (end < request.size() && request[end] != '\r' && request[end] != '\n') ++end;
    return request.substr(start, end - start);
}

std::string cookieValue(const std::string& cookies, const std::string& key) {
    std::size_t start = 0;
    while (start <= cookies.size()) {
        const std::size_t end = cookies.find(';', start);
        const std::string item = end == std::string::npos ? cookies.substr(start)
                                                          : cookies.substr(start, end - start);
        const std::size_t eq = item.find('=');
        if (eq != std::string::npos) {
            std::string name = item.substr(0, eq);
            while (!name.empty() && name[0] == ' ') name.erase(0, 1);
            if (name == key) {
                std::string value = item.substr(eq + 1);
                while (!value.empty() && (value.back() == ' ' || value.back() == '\r')) value.pop_back();
                return value;
            }
        }
        if (end == std::string::npos) break;
        start = end + 1;
    }
    return {};
}

const char kLoginHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账 · 登录</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .card {
    width: min(380px, 92vw); background: var(--paper); border: 1px solid #e3d8bd;
    box-shadow: 0 18px 34px -22px rgba(90,74,40,.6); padding: 30px 30px 24px; position: relative;
  }
  h1 { margin: 0 0 4px; font-size: 26px; letter-spacing: .06em; transform: rotate(-.7deg); }
  .sub { color: var(--soft); font-size: 13px; margin-bottom: 18px; }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 2px; }
  input {
    width: 100%; font: inherit; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px solid rgba(205,193,165,.6); padding: 5px 2px; outline: none;
    margin-bottom: 16px;
  }
  input:focus { border-bottom: 1.5px solid var(--red); }
  button {
    font: inherit; font-size: 15px; letter-spacing: .12em; cursor: pointer;
    border-radius: 5px; padding: 9px 18px; border: 1px solid var(--red);
  }
  #loginBtn { background: var(--red); color: #fff6e6; }
  #registerBtn { background: transparent; color: var(--red); margin-left: 8px; }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 10px; }
  footer { text-align: center; color: #9d9179; font-size: 12px; margin-top: 18px; }
</style>
</head>
<body>
<div class="card">
  <h1>任务手账</h1>
  <div class="sub">登录后你的任务只有自己能看到</div>
  <form id="form">
    <label>账号</label>
    <input id="user" autocomplete="username" maxlength="32" required>
    <label>密码</label>
    <input id="pass" type="password" autocomplete="current-password" maxlength="64" required>
    <div>
      <button type="submit" id="loginBtn">登录</button>
    </div>
  </form>
  <div class="msg" id="msg"></div>
  <div class="switch">还没有账号？<a href="/register">去注册</a> · <a href="/recover">忘记密码</a></div>
  <footer>— 本地部署 · 数据仅存于本站 —</footer>
</div>
<script>
(function () {
  var msg = document.getElementById("msg");
  if (location.search.indexOf("registered") >= 0) {
    msg.style.color = "#3f6140";
    msg.textContent = "注册成功，请用新账号登录";
  }
  document.getElementById("form").addEventListener("submit", function (e) {
    e.preventDefault();
    var body = "user=" + encodeURIComponent(document.getElementById("user").value) +
               "&pass=" + encodeURIComponent(document.getElementById("pass").value);
    fetch("/api/login", { method: "POST", body: body })
      .then(function (r) { return r.json().then(function (d) { return { ok: r.ok, data: d }; }); })
      .then(function (res) {
        if (!res.ok) { msg.style.color = "#9e4232"; msg.textContent = res.data.error || "登录失败"; return; }
        location.href = "/";
      })
      .catch(function () { msg.textContent = "连接失败，请稍后再试"; });
  });
})();
</script>
</body>
</html>
)HTML";

const char kRegisterHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账 · 注册</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .card {
    width: min(380px, 92vw); background: var(--paper); border: 1px solid #e3d8bd;
    box-shadow: 0 18px 34px -22px rgba(90,74,40,.6); padding: 30px 30px 24px; position: relative;
  }
  h1 { margin: 0 0 4px; font-size: 26px; letter-spacing: .06em; transform: rotate(-.7deg); }
  .sub { color: var(--soft); font-size: 13px; margin-bottom: 18px; }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 2px; }
  input {
    width: 100%; font: inherit; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px solid rgba(205,193,165,.6); padding: 5px 2px; outline: none;
    margin-bottom: 14px;
  }
  input:focus { border-bottom: 1.5px solid var(--red); }
  button {
    font: inherit; font-size: 15px; letter-spacing: .12em; cursor: pointer;
    border-radius: 5px; padding: 9px 18px; border: 1px solid var(--red);
    background: var(--red); color: #fff6e6;
  }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 10px; }
  .switch { font-size: 13.5px; color: var(--soft); margin-top: 8px; }
  .switch a { color: var(--red); }
  footer { text-align: center; color: #9d9179; font-size: 12px; margin-top: 16px; }
</style>
</head>
<body>
<div class="card">
  <h1>注册账号</h1>
  <div class="sub">账号 3-20 位字母、数字或下划线；密码至少 4 位</div>
  <form id="form">
    <label>账号</label>
    <input id="user" autocomplete="username" maxlength="32" required>
    <label>密码</label>
    <input id="pass" type="password" autocomplete="new-password" maxlength="64" required>
    <label>确认密码</label>
    <input id="pass2" type="password" autocomplete="new-password" maxlength="64" required>
    <label>密保问题（可选，用于找回密码）</label>
    <input id="question" maxlength="40" placeholder="例如：我小学的名字">
    <label>密保答案</label>
    <input id="answer" maxlength="64" autocomplete="off" placeholder="答案不区分大小写">
    <div><button type="submit">注册</button></div>
  </form>
  <div class="msg" id="msg"></div>
  <div class="switch">已有账号？<a href="/login">去登录</a></div>
  <footer>— 本地部署 · 数据仅存于本站 —</footer>
</div>
<script>
(function () {
  var msg = document.getElementById("msg");
  document.getElementById("form").addEventListener("submit", function (e) {
    e.preventDefault();
    var user = document.getElementById("user").value;
    var pass = document.getElementById("pass").value;
    var pass2 = document.getElementById("pass2").value;
    var question = document.getElementById("question").value.trim();
    var answer = document.getElementById("answer").value.trim();
    if (pass !== pass2) { msg.textContent = "两次输入的密码不一致"; return; }
    if (question && !answer) { msg.textContent = "填了密保问题就要填答案"; return; }
    var body = "user=" + encodeURIComponent(user) + "&pass=" + encodeURIComponent(pass);
    if (question && answer) {
      body += "&question=" + encodeURIComponent(question) + "&answer=" + encodeURIComponent(answer);
    }
    fetch("/api/register", { method: "POST", body: body })
      .then(function (r) { return r.json().then(function (d) { return { ok: r.ok, data: d }; }); })
      .then(function (res) {
        if (!res.ok) { msg.textContent = res.data.error || "注册失败"; return; }
        location.href = "/login?registered=1";
      })
      .catch(function () { msg.textContent = "连接失败，请稍后再试"; });
  });
})();
</script>
</body>
</html>
)HTML";

const char kRecoverHtml[] = R"HTML(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>任务手账 · 找回密码</title>
<style>
  :root { --paper:#fffdf4; --ink:#2b2a26; --soft:#6d6656; --red:#9e4232; --desk:#e8dcc4; }
  * { box-sizing: border-box; }
  body {
    margin: 0; min-height: 100vh; display: flex; align-items: center; justify-content: center;
    background: var(--desk); color: var(--ink);
    font: 16px/1.8 "KaiTi","STKaiti","楷体",Georgia,serif;
    background-image: repeating-linear-gradient(92deg, rgba(160,140,100,.05) 0 1px, transparent 1px 7px);
  }
  .card {
    width: min(390px, 92vw); background: var(--paper); border: 1px solid #e3d8bd;
    box-shadow: 0 18px 34px -22px rgba(90,74,40,.6); padding: 30px 30px 24px;
    border-radius: 10px;
  }
  h1 { margin: 0 0 4px; font-size: 26px; letter-spacing: .06em; transform: rotate(-.7deg); }
  .sub { color: var(--soft); font-size: 13px; margin-bottom: 18px; }
  label { display: block; font-size: 12px; letter-spacing: .16em; color: var(--soft);
          font-family: "Segoe UI", system-ui, sans-serif; margin-bottom: 2px; }
  input {
    width: 100%; font: inherit; color: var(--ink); background: transparent;
    border: 0; border-bottom: 1px solid rgba(205,193,165,.6); padding: 5px 2px; outline: none;
    margin-bottom: 14px;
  }
  input:focus { border-bottom: 1.5px solid var(--red); }
  button {
    font: inherit; font-size: 15px; letter-spacing: .12em; cursor: pointer;
    border-radius: 5px; padding: 9px 20px; border: 1px solid var(--red);
    background: var(--red); color: #fff6e6; transition: filter .16s;
  }
  button:hover { filter: brightness(1.06); }
  button.ghost { background: transparent; color: var(--red); }
  .msg { min-height: 20px; color: var(--red); font-size: 13px; margin-top: 10px; }
  .msg.ok { color: #3f6140; }
  .switch { font-size: 13.5px; color: var(--soft); margin-top: 10px; }
  .switch a { color: var(--red); }
  .qbox {
    background: rgba(255, 246, 214, .65); border: 1px dashed rgba(158,66,50,.35);
    border-radius: 6px; padding: 8px 12px; font-size: 14px; margin-bottom: 14px;
  }
  footer { text-align: center; color: #9d9179; font-size: 12px; margin-top: 16px; }
  .hidden { display: none; }
</style>
</head>
<body>
<div class="card">
  <h1>找回密码</h1>
  <div class="sub">用注册时设置的密保问题重设密码</div>

  <div id="step1">
    <form id="form1">
      <label>账号</label>
      <input id="user" autocomplete="username" maxlength="32" required>
      <div><button type="submit">下一步</button></div>
    </form>
    <div class="msg" id="msg1"></div>
  </div>

  <div id="step2" class="hidden">
    <div class="qbox" id="question"></div>
    <form id="form2">
      <label>密保答案</label>
      <input id="answer" autocomplete="off" maxlength="64" required>
      <label>新密码</label>
      <input id="pass" type="password" autocomplete="new-password" maxlength="64" required>
      <label>确认新密码</label>
      <input id="pass2" type="password" autocomplete="new-password" maxlength="64" required>
      <div><button type="submit">重设密码</button></div>
    </form>
    <div class="msg" id="msg2"></div>
  </div>

  <div class="switch">想起来了？<a href="/login">回登录页</a></div>
  <footer>— 本地部署 · 数据仅存于本站 —</footer>
</div>
<script>
(function () {
  var account = "";
  var msg1 = document.getElementById("msg1");
  var msg2 = document.getElementById("msg2");

  document.getElementById("form1").addEventListener("submit", function (e) {
    e.preventDefault();
    account = document.getElementById("user").value.trim();
    msg1.textContent = "";
    fetch("/api/recover/question?user=" + encodeURIComponent(account))
      .then(function (r) { return r.json(); })
      .then(function (data) {
        if (!data.question) {
          msg1.textContent = "该账号未设置密保，请联系管理员重置";
          return;
        }
        document.getElementById("question").textContent = "密保问题：" + data.question;
        document.getElementById("step1").classList.add("hidden");
        document.getElementById("step2").classList.remove("hidden");
      })
      .catch(function () { msg1.textContent = "连接失败，请稍后再试"; });
  });

  document.getElementById("form2").addEventListener("submit", function (e) {
    e.preventDefault();
    var answer = document.getElementById("answer").value;
    var pass = document.getElementById("pass").value;
    var pass2 = document.getElementById("pass2").value;
    if (pass !== pass2) { msg2.textContent = "两次输入的密码不一致"; return; }
    var body = "user=" + encodeURIComponent(account) +
               "&answer=" + encodeURIComponent(answer) +
               "&pass=" + encodeURIComponent(pass);
    fetch("/api/recover", { method: "POST", body: body })
      .then(function (r) { return r.json().then(function (d) { return { ok: r.ok, data: d }; }); })
      .then(function (res) {
        if (!res.ok) { msg2.textContent = res.data.error || "重设失败"; return; }
        msg2.className = "msg ok";
        msg2.textContent = "密码已重设，正在跳转登录…";
        setTimeout(function () { location.href = "/login"; }, 1200);
      })
      .catch(function () { msg2.textContent = "连接失败，请稍后再试"; });
  });
})();
</script>
</body>
</html>
)HTML";

} // namespace


int main(int argc, char* argv[]) {
    const std::string baseDir = dirOf(defaultDataPath(argc > 0 ? argv[0] : nullptr));
    const std::string localDataPath = baseDir + TJ_SEP + "tasks.txt";

    // 本机控制台专用：taskjournal --reset-password <账号>
    if (argc > 2 && std::string(argv[1]) == "--reset-password") {
        return resetPassword(baseDir, argv[2]);
    }

    int port = 8080;
    if (argc > 1) parseInt(argv[1], port);

    // 账号：<程序目录>/users.txt，每行 name\tsalt\thash；有账号即进入多用户模式
    std::map<std::string, std::pair<std::string, std::string>> users;
    {
        std::ifstream in(usersFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t a = line.find('\t');
            const std::size_t b = a == std::string::npos ? std::string::npos : line.find('\t', a + 1);
            if (a == std::string::npos || b == std::string::npos) continue;
            users[line.substr(0, a)] = std::make_pair(line.substr(a + 1, b - a - 1), line.substr(b + 1));
        }
    }

    std::map<std::string, Session> sessions; // token -> {user, expires}
    {
        std::ifstream in(sessionsFilePath(baseDir));
        std::string line;
        while (std::getline(in, line)) {
            const std::size_t first = line.find('\t');
            if (first == std::string::npos) continue;
            const std::size_t second = line.find('\t', first + 1);
            Session session;
            session.user = line.substr(first + 1, second == std::string::npos
                                                     ? std::string::npos
                                                     : second - first - 1);
            if (second != std::string::npos) {
                try { session.expires = std::stoll(line.substr(second + 1)); } catch (...) { session.expires = 0; }
            }
            if (session.expires == 0) session.expires = nowSeconds() + kSessionTtl; // 旧格式：补一个期限
            if (session.expires > nowSeconds()) sessions[line.substr(0, first)] = session;
        }
    }
    // 启动时清掉过期会话并回写，避免文件只增不减
    {
        std::ofstream out(sessionsFilePath(baseDir));
        for (const auto& item : sessions) {
            out << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
        }
    }

    std::map<std::string, TaskManager> managers;
    std::map<std::string, std::vector<Task>> trashes;
    std::set<std::string> loadedUsers;
    const bool multiUser = !users.empty() || std::getenv("TJ_USERS") != nullptr;
    TaskManager localManager;
    std::vector<Task> localTrash;
    if (localManager.load(localDataPath)) {
        std::cout << "Loaded " << localManager.size() << " task(s) from " << localDataPath << "\n";
    }

    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET) {
        std::cerr << "cannot create socket\n";
        WSACleanup();
        return 1;
    }

    BOOL reuse = TRUE;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&reuse), sizeof(reuse));

    const bool bindAll = std::getenv("TJ_BIND_ALL") != nullptr;
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<unsigned short>(port));
    address.sin_addr.s_addr = htonl(bindAll ? INADDR_ANY : INADDR_LOOPBACK);

    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
        std::cerr << "cannot bind port " << port << " (already in use?)\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }
    if (listen(server, 16) == SOCKET_ERROR) {
        std::cerr << "cannot listen\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    const std::string url = (bindAll ? "http://0.0.0.0:" : "http://127.0.0.1:") + std::to_string(port) + "/";
    std::cout << "Task server: " << url << "\n"
              << "Accounts:    " << (users.empty() ? "off (single user)" : std::to_string(users.size()) + " user(s)") << "\n"
              << "Data dir:    " << baseDir << "\n"
              << "Close this window to stop.\n";
    std::cout.flush();

#ifdef _WIN32
    // 用默认浏览器打开页面；失败也不影响服务本身。
    ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
    // Linux 桌面环境下自动拉起浏览器；服务器（有 TJ_BIND_ALL）不打开
    if (!bindAll && (std::getenv("DISPLAY") != nullptr || std::getenv("WAYLAND_DISPLAY") != nullptr)) {
        const std::string cmd = "xdg-open '" + url + "' >/dev/null 2>&1 &";
        std::system(cmd.c_str());
    }
#endif

    std::mutex queueMutex;
    std::condition_variable queueCv;
    std::deque<SOCKET> pending;
    std::mutex mapsMutex;                                        // 保护 managers / trashes / loadedUsers
    std::mutex sessionsMutex;                                    // 保护 sessions / users
    std::map<std::string, std::shared_ptr<std::mutex>> userLocks; // 每个账号一把锁
    std::mutex userLocksMutex;

    // 取（或创建）某个账号的互斥锁；同一账号的请求会排队，不同账号并行
    auto lockForUser = [&](const std::string& key) -> std::shared_ptr<std::mutex> {
        std::lock_guard<std::mutex> guard(userLocksMutex);
        std::shared_ptr<std::mutex>& slot = userLocks[key];
        if (!slot) slot = std::make_shared<std::mutex>();
        return slot;
    };

    auto handleClient = [&](SOCKET client) {
        const std::string request = readRequestText(client);
        std::string method = "GET";
        std::string target = "/";
        if (!request.empty()) {
            std::istringstream line(request.substr(0, request.find("\r\n")));
            line >> method >> target;
        }

        std::string path = target;
        std::string rawQuery;
        const std::size_t question = target.find('?');
        if (question != std::string::npos) {
            path = target.substr(0, question);
            rawQuery = target.substr(question + 1);
        }
        const Query query = parseQuery(rawQuery);

        // ---- 登录状态与数据目录 ----
        std::string currentUser;
        {
            std::lock_guard<std::mutex> guard(sessionsMutex);
            if (multiUser) {
                const std::string cookies = headerValue(request, "Cookie:");
                const std::string token = cookieValue(cookies, "tj_session");
                if (!token.empty()) {
                    const std::map<std::string, Session>::const_iterator it = sessions.find(token);
                    if (it != sessions.end() && it->second.expires > nowSeconds()) {
                        currentUser = it->second.user;
                    }
                }
            }
        }
        const bool publicPath = (path == "/login" || path == "/register" || path == "/recover" ||
                                 path == "/api/login" || path == "/api/register" ||
                                 path == "/api/recover" || path == "/api/recover/question");
        if (multiUser && currentUser.empty() && !publicPath) {
            if (path.rfind("/api/", 0) == 0) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else {
                respond(client, 200, "OK", "text/html", kLoginHtml);
            }
            shutdown(client, SD_SEND);
            closesocket(client);
            return;
        }

        // 每个账号一把锁：同一账号的请求串行，不同账号可以并行
        const std::string lockKey = (multiUser && !currentUser.empty())
                                        ? sanitizeUser(currentUser)
                                        : std::string("__local__");
        std::shared_ptr<std::mutex> userLock = lockForUser(lockKey);
        std::unique_lock<std::mutex> userGuard(*userLock);

        std::string dataPath;
        TaskManager* managerPtr = nullptr;
        std::vector<Task>* trashPtr = nullptr;
        if (users.empty() || currentUser.empty()) {
            dataPath = localDataPath;
            managerPtr = &localManager;
            trashPtr = &localTrash;
        } else {
            const std::string dir = userDataDir(baseDir, lockKey);
            ensureDir(dir);
            dataPath = dir + TJ_SEP + "tasks.txt";
            {
                std::lock_guard<std::mutex> guard(mapsMutex);
                if (loadedUsers.find(currentUser) == loadedUsers.end()) {
                    managers[currentUser].load(dataPath);
                    loadedUsers.insert(currentUser);
                }
                managerPtr = &managers[currentUser];
                trashPtr = &trashes[currentUser];
            }
        }
        TaskManager& manager = *managerPtr;
        std::vector<Task>& trash = *trashPtr;

        const bool isUpload = method == "POST" && path.rfind("/api/", 0) == 0;
        const bool secureCookie = headerValue(request, "X-Forwarded-Proto:") == "https" ||
                                  std::getenv("TJ_SECURE") != nullptr;

        // 登录 / 注册 / 找回：同一 IP 5 分钟内最多 12 次
        const bool limitedPath = (path == "/api/login" || path == "/api/register" ||
                                  path == "/api/recover");
        if (limitedPath && !gRateLimiter.allow(clientAddress(request) + path, 12, 300)) {
            respond(client, 429, "Too Many Requests", "application/json",
                    errorJson("尝试太频繁了，请 5 分钟后再试"));
            shutdown(client, SD_SEND);
            closesocket(client);
            return;
        }

        // 写操作只接受 POST；GET 一律 405，避免被预取/爬虫/跨站触发
        if (method == "GET") {
            static const char* kWritePaths[] = {
                "/api/add",       "/api/done",   "/api/remove",  "/api/update",  "/api/subadd",
                "/api/subtoggle", "/api/subremove", "/api/notes", "/api/detach", "/api/spent",
                "/api/sticker",   "/api/tagadd", "/api/tagremove", "/api/review", "/api/restore",
                "/api/undo",      "/api/clear-done", "/api/decor/update", "/api/decor/remove",
                "/api/logout",    "/api/account/delete"};
            for (const char* writePath : kWritePaths) {
                if (path == writePath) {
                    respond(client, 405, "Method Not Allowed", "application/json",
                            errorJson("use POST"));
                    shutdown(client, SD_SEND);
                    closesocket(client);
                    return;
                }
            }
        }

        // 写操作必须是 POST，并校验 CSRF（双提交 Cookie）
        if (multiUser && method == "POST" && path.rfind("/api/", 0) == 0 &&
            path != "/api/login" && path != "/api/register" && path != "/api/recover") {
            const std::string cookieCsrf = cookieValue(headerValue(request, "Cookie:"), "tj_csrf");
            const std::string headerCsrf = headerValue(request, "X-CSRF:");
            if (cookieCsrf.empty() || cookieCsrf != headerCsrf) {
                respond(client, 403, "Forbidden", "application/json", errorJson("csrf blocked"));
                shutdown(client, SD_SEND);
                closesocket(client);
                return;
            }
        }

        if (path == "/login") {
            respond(client, 200, "OK", "text/html", kLoginHtml);
        } else if (path == "/register") {
            respond(client, 200, "OK", "text/html", kRegisterHtml);
        } else if (path == "/api/register" || path == "/api/login") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string name = trim(queryValue(form, "user"));
            const std::string pass = queryValue(form, "pass");
            const std::string key = name;

            if (!validAccountName(key)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("账号需为 3-20 位字母、数字或下划线"));
            } else if (pass.size() < 4) {
                respond(client, 400, "Bad Request", "application/json", errorJson("密码至少 4 位"));
            } else if (path == "/api/register") {
                if (users.find(key) != users.end()) {
                    respond(client, 409, "Conflict", "application/json", errorJson("账号已存在"));
                } else {
                    const std::string salt = randomToken().substr(0, 16);
                    const std::string hash = stretchHash(salt, pass);
                    users[key] = std::make_pair(salt, hash);
                    std::ofstream out(usersFilePath(baseDir), std::ios::app);
                    out << key << "\t" << salt << "\t" << hash << "\n";
                    out.close();

                    // 可选：同时保存密保问题，用于找回密码
                    const std::string question = trim(queryValue(form, "question"));
                    const std::string answer = normalizeAnswer(queryValue(form, "answer"));
                    if (!question.empty() && !answer.empty()) {
                        std::map<std::string, Recovery> items = loadRecovery(baseDir);
                        Recovery item;
                        item.salt = randomToken().substr(0, 16);
                        item.hash = stretchHash(item.salt, answer);
                        item.question = question;
                        items[key] = item;
                        saveRecovery(baseDir, items);
                    }

                    // 注册不自动登录，引导用户回登录页
                    respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                }
            } else {
                const std::map<std::string, std::pair<std::string, std::string>>::const_iterator it =
                    users.find(key);
                if (it == users.end() || !verifyPassword(it->second.first, pass, it->second.second)) {
                    respond(client, 401, "Unauthorized", "application/json", errorJson("账号或密码不对"));
                } else {
                    // 老格式哈希顺手升级成多轮拉伸
                    if (passwordNeedsUpgrade(it->second.second)) {
                        users[key] = std::make_pair(it->second.first, stretchHash(it->second.first, pass));
                        saveUsersFile(baseDir, users);
                    }
                    const std::string token = randomToken();
                    const std::int64_t expires = nowSeconds() + kSessionTtl;
                    sessions[token] = Session{key, expires};
                    std::ofstream sout(sessionsFilePath(baseDir), std::ios::app);
                    sout << token << "\t" << key << "\t" << expires << "\n";
                    respond(client, 200, "OK", "application/json", "{\"ok\":true}",
                            sessionCookie(token, secureCookie, 2592000) +
                                csrfCookie(randomToken(), secureCookie, 2592000));
                }
            }
        } else if (path == "/api/logout") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string token = cookieValue(headerValue(request, "Cookie:"), "tj_session");
            sessions.erase(token);
            std::ofstream out(sessionsFilePath(baseDir));
            for (const auto& item : sessions) {
                out << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
            }
            respond(client, 200, "OK", "application/json", "{\"ok\":true}",
                    sessionCookie("", secureCookie, 0));
        } else if (path == "/recover") {
            respond(client, 200, "OK", "text/html", kRecoverHtml);
        } else if (path == "/api/recover/question") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string key = trim(queryValue(query, "user"));
            const std::map<std::string, Recovery> items = loadRecovery(baseDir);
            const std::map<std::string, Recovery>::const_iterator it = items.find(key);
            if (it == items.end()) {
                respond(client, 200, "OK", "application/json", "{\"question\":\"\"}");
            } else {
                respond(client, 200, "OK", "application/json",
                        "{\"question\":\"" + jsonEscape(it->second.question) + "\"}");
            }
        } else if (path == "/api/recover") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string key = trim(queryValue(form, "user"));
            const std::string answer = normalizeAnswer(queryValue(form, "answer"));
            const std::string pass = queryValue(form, "pass");

            std::map<std::string, Recovery> items = loadRecovery(baseDir);
            const std::map<std::string, Recovery>::const_iterator it = items.find(key);
            if (!validAccountName(key)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("账号格式不对"));
            } else if (users.find(key) == users.end()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("账号不存在"));
            } else if (it == items.end()) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("该账号没有设置密保问题，请找管理员重置"));
            } else if (!verifyPassword(it->second.salt, answer, it->second.hash)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("密保答案不对"));
            } else if (pass.size() < 4) {
                respond(client, 400, "Bad Request", "application/json", errorJson("新密码至少 4 位"));
            } else {
                const std::string salt = randomToken().substr(0, 16);
                const std::string hash = stretchHash(salt, pass);
                users[key] = std::make_pair(salt, hash);

                std::vector<std::string> lines;
                {
                    std::ifstream in(usersFilePath(baseDir));
                    std::string line;
                    while (std::getline(in, line)) {
                        const std::size_t tab = line.find('\t');
                        if (tab != std::string::npos && line.substr(0, tab) == key) continue;
                        if (!line.empty()) lines.push_back(line);
                    }
                }
                lines.push_back(key + "\t" + salt + "\t" + hash);
                std::ofstream out(usersFilePath(baseDir));
                for (const std::string& line : lines) out << line << "\n";

                // 该账号所有旧会话失效
                for (std::map<std::string, Session>::iterator s = sessions.begin(); s != sessions.end();) {
                    if (s->second.user == key) s = sessions.erase(s);
                    else ++s;
                }
                std::ofstream sout(sessionsFilePath(baseDir));
                for (const auto& item : sessions) {
                    sout << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
                }

                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/recovery") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string question = trim(queryValue(form, "question"));
            const std::string answer = normalizeAnswer(queryValue(form, "answer"));
            if (currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (question.size() < 2 || answer.size() < 1) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("请填写密保问题和答案"));
            } else {
                std::map<std::string, Recovery> items = loadRecovery(baseDir);
                Recovery item;
                item.salt = randomToken().substr(0, 16);
                item.hash = stretchHash(item.salt, answer);
                item.question = question;
                items[currentUser] = item;
                saveRecovery(baseDir, items);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (method != "GET" && !isUpload) {
            respond(client, 405, "Method Not Allowed", "application/json",
                    errorJson("only GET is supported"));
        } else if (path == "/" || path == "/index.html") {
            std::string page = kIndexHtml;
            if (multiUser) {
                // 注入标记（放在 <head> 里，确保页面脚本执行前就已存在）
                const std::size_t at = page.find("<head>");
                if (at != std::string::npos) {
                    page.insert(at + 6, "<script>window.TJ_MULTI=true;</script>");
                }
            }
            respond(client, 200, "OK", "text/html", page);
        } else if (path == "/api/tasks") {
            const std::string sortKey = toLower(queryValue(query, "sort", "id"));
            SortMode mode = SortMode::Id;
            if (sortKey == "priority") mode = SortMode::Priority;
            else if (sortKey == "date") mode = SortMode::DueDate;

            std::vector<Task> tasks = manager.sorted(mode);
            const std::string keyword = toLower(queryValue(query, "q"));
            if (!keyword.empty()) {
                tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [&](const Task& task) {
                    return toLower(task.title).find(keyword) == std::string::npos;
                }), tasks.end());
            }
            respond(client, 200, "OK", "application/json", tasksToJson(tasks));
        } else if (path == "/api/import") {
            // 批量导入：每行一条，字段用制表符或 | 分隔：标题、优先级、截止、目标、标签
            const std::string body = readBody(client, request, contentLengthOf(request));

            // 先看是不是自己导出的 JSON 备份
            if (!body.empty() && body[0] == '{' && body.find("\"tasks\"") != std::string::npos) {
                int addedJson = 0;
                int skippedJson = 0;
                std::ostringstream jsonIds;
                for (const std::string& obj : jsonSplitObjects(body)) {
                    const std::string title = trim(jsonGetString(obj, "title"));
                    if (title.empty()) { ++skippedJson; continue; }
                    long priority = jsonGetInt(obj, "priority", 2);
                    if (priority < 1 || priority > 3) priority = 2;
                    std::string due = jsonGetString(obj, "due");
                    std::string target = jsonGetString(obj, "target");
                    if (!due.empty() && !isValidDate(due)) due.clear();
                    if (!target.empty() && !isValidDate(target)) target.clear();
                    if (!datesConsistent(due, target)) target.clear();
                    const std::string repeat = jsonGetString(obj, "repeat");
                    if (!manager.add(title, static_cast<Priority>(priority), due, target, repeat)) {
                        ++skippedJson;
                        continue;
                    }
                    const std::vector<Task> all = manager.sorted(SortMode::Id);
                    const int newId = all.empty() ? 0 : all.back().id;
                    if (jsonIds.tellp() > 0) jsonIds << ',';
                    jsonIds << newId;

                    const std::string notes = jsonGetString(obj, "notes");
                    if (!notes.empty()) manager.setNotes(newId, notes);
                    const std::size_t tagsAt = obj.find("\"tags\":");
                    if (tagsAt != std::string::npos) {
                        const std::size_t open = obj.find('[', tagsAt);
                        const std::size_t close = open == std::string::npos
                                                      ? std::string::npos
                                                      : obj.find(']', open);
                        if (open != std::string::npos && close != std::string::npos) {
                            for (const std::string& tag : jsonGetArray(obj.substr(open, close - open + 1))) {
                                if (!tag.empty()) manager.addTag(newId, tag);
                            }
                        }
                    }
                    ++addedJson;
                }
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json",
                        "{\"ok\":true,\"added\":" + std::to_string(addedJson) +
                            ",\"skipped\":" + std::to_string(skippedJson) +
                            ",\"ids\":[" + jsonIds.str() + "]}");
                shutdown(client, SD_SEND);
                closesocket(client);
                return;
            }

            std::istringstream lines(body);
            std::string line;
            int added = 0;
            int skipped = 0;
            std::ostringstream ids;

            while (std::getline(lines, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                std::string text = trim(line);
                if (text.empty() || text[0] == '#') continue;

                // 兼容 Markdown 待办： "- [ ] 标题" / "- [x] 标题"
                if (text.rfind("- [", 0) == 0 && text.size() > 5 && text[4] == ']') {
                    bool doneMark = text[3] == 'x' || text[3] == 'X';
                    text = trim(text.substr(5));
                    if (doneMark) { /* 保持未完成，导入后再手动勾选 */ }
                }

                std::vector<std::string> fields;
                char separator = text.find('\t') != std::string::npos ? '\t' : '|';
                std::size_t start = 0;
                while (true) {
                    const std::size_t at = text.find(separator, start);
                    if (at == std::string::npos) { fields.push_back(text.substr(start)); break; }
                    fields.push_back(text.substr(start, at - start));
                    start = at + 1;
                }

                const std::string title = trim(fields[0]);
                if (title.empty()) { ++skipped; continue; }

                Priority priority = Priority::Medium;
                if (fields.size() > 1 && !trim(fields[1]).empty()) {
                    priorityFromValue(trim(fields[1]), priority);
                }
                const std::string due = fields.size() > 2 ? trim(fields[2]) : "";
                const std::string target = fields.size() > 3 ? trim(fields[3]) : "";
                const std::string tags = fields.size() > 4 ? trim(fields[4]) : "";

                const bool datesOk = (due.empty() || isValidDate(due)) &&
                                     (target.empty() || isValidDate(target)) &&
                                     datesConsistent(due, target);
                if (!datesOk) { ++skipped; continue; }

                if (!manager.add(title, priority, due, target, "")) { ++skipped; continue; }

                const std::vector<Task> all = manager.sorted(SortMode::Id);
                const int newId = all.empty() ? 0 : all.back().id;
                if (ids.tellp() > 0) ids << ',';
                ids << newId;

                std::string token;
                for (char c : tags) {
                    if (c == ',' || c == ' ' || c == '\t') {
                        if (!token.empty()) manager.addTag(newId, token);
                        token.clear();
                    } else if (static_cast<unsigned char>(c) >= 0x20) {
                        token.push_back(c);
                    }
                }
                if (!token.empty()) manager.addTag(newId, token);
                ++added;
            }

            saveTasksLocked(manager, dataPath);
            respond(client, 200, "OK", "application/json",
                    "{\"ok\":true,\"added\":" + std::to_string(added) +
                    ",\"skipped\":" + std::to_string(skipped) +
                    ",\"ids\":[" + ids.str() + "]}");
        } else if (path == "/api/help") {
            std::ostringstream out;
            out << "{\"name\":\"Task Journal\",\"port\":" << port << ",\"endpoints\":["
                << "\"GET /api/tasks?sort=id|priority|date&q=关键词\","
                << "\"GET /api/add?title=&priority=1-3&due=YYYY-MM-DD&target=YYYY-MM-DD&repeat=daily|weekly|monthly&tags=工作 生活\","
                << "\"POST /api/import  (正文每行一条：标题[\\t优先级][\\t截止][\\t目标][\\t标签]，也接受 - [ ] 标题)\","
                << "\"GET /api/done?id=\",\"GET /api/remove?id=\",\"GET /api/update?id=&priority=&due=&target=\","
                << "\"GET /api/subadd?id=&title=\",\"GET /api/subtoggle?id=&index=\",\"GET /api/subremove?id=&index=\","
                << "\"GET /api/notes?id=&notes=\",\"POST /api/attach?id=&name=\",\"GET /api/attach?name=\",\"GET /api/detach?id=&name=\","
                << "\"GET /api/tags 用 /api/tasks 的 tags 字段\",\"GET /api/stats\",\"GET /api/reviews\",\"GET /api/review?date=&mood=&text=\","
                << "\"GET /api/trash\",\"GET /api/restore?index=\",\"GET /api/clear-done\",\"GET /api/undo\",\"GET /api/export.md\","
                << "\"GET /api/decor\",\"POST /api/decor?name=\",\"GET /api/decor/update?name=&x=&y=&scale=&rot=\",\"GET /api/decor/remove?name=\","
                << "\"GET /api/sticker?id=&sticker=\",\"GET /api/spent?id=&seconds=\""
                << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/add") {
            const std::string title = queryValue(query, "title");
            const std::string due = queryValue(query, "due");
            std::string target = queryValue(query, "target");
            if (target == "-") target.clear();
            const std::string repeat = queryValue(query, "repeat");
            Priority priority = Priority::Medium;
            priorityFromValue(queryValue(query, "priority", "2"), priority);

            if (title.empty() || title.find_first_not_of(" \t") == std::string::npos) {
                respond(client, 400, "Bad Request", "application/json", errorJson("title is empty"));
            } else if (!target.empty() && !isValidDate(target)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("invalid target date, expected YYYY-MM-DD"));
            } else if (!datesConsistent(due, target)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("target completion date must not be later than the due date"));
            } else if (!manager.add(title, priority, due, target, repeat)) {
                respond(client, 400, "Bad Request", "application/json",
                        errorJson("invalid date or repeat rule"));
            } else {
                const std::vector<Task> all = manager.sorted(SortMode::Id);
                const int newId = all.empty() ? 0 : all.back().id;

                // 可选：创建时带标签，空格或逗号分隔
                std::string token;
                const std::string tagsText = queryValue(query, "tags");
                for (char c : tagsText) {
                    if (c == ' ' || c == ',' || c == '\t') {
                        if (!token.empty()) manager.addTag(newId, token);
                        token.clear();
                    } else {
                        token.push_back(c);
                    }
                }
                if (!token.empty()) manager.addTag(newId, token);

                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json",
                        "{\"ok\":true,\"id\":" + std::to_string(newId) + "}");
            }
        } else if (path == "/api/stats") {
            std::vector<std::pair<std::string, int>> days;
            for (int i = 83; i >= 0; --i) days.emplace_back(localDateString(-i), 0);

            std::size_t totalDone = 0;
            std::size_t total = 0;
            long long focusSeconds = 0;
            for (const Task& task : manager.sorted(SortMode::Id)) {
                ++total;
                focusSeconds += task.spent;
                if (task.doneAt.empty()) continue;
                ++totalDone;
                for (auto& day : days) {
                    if (day.first == task.doneAt) { ++day.second; break; }
                }
            }

            std::ostringstream out;
            out << "{\"today\":\"" << localDateString() << "\",\"done\":" << totalDone
                << ",\"total\":" << total << ",\"focus\":" << (focusSeconds / 60) << ",\"days\":[";
            for (std::size_t i = 0; i < days.size(); ++i) {
                if (i) out << ',';
                out << "{\"date\":\"" << days[i].first << "\",\"count\":" << days[i].second << "}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/reviews") {
            std::vector<Review> items = loadReviews(reviewsPath(dataPath));
            std::sort(items.begin(), items.end(),
                      [](const Review& a, const Review& b) { return a.date < b.date; });
            std::reverse(items.begin(), items.end());

            std::ostringstream out;
            out << "{\"count\":" << items.size() << ",\"items\":[";
            for (std::size_t i = 0; i < items.size(); ++i) {
                if (i) out << ',';
                out << "{\"date\":\"" << jsonEscape(items[i].date) << "\""
                    << ",\"mood\":\"" << jsonEscape(items[i].mood) << "\""
                    << ",\"text\":\"" << jsonEscape(items[i].text) << "\"}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/review") {
            const std::string date = queryValue(query, "date", localDateString());
            const std::string mood = queryValue(query, "mood");
            const std::string text = queryValue(query, "text");

            std::vector<Review> items = loadReviews(reviewsPath(dataPath));
            bool found = false;
            for (Review& item : items) {
                if (item.date == date) {
                    item.mood = mood;
                    item.text = text;
                    found = true;
                }
            }
            if (!found && (!text.empty() || !mood.empty())) {
                items.push_back(Review{date, mood, text});
            }
            items.erase(std::remove_if(items.begin(), items.end(),
                                       [](const Review& item) {
                                           return item.text.empty() && item.mood.empty();
                                       }),
                        items.end());
            std::sort(items.begin(), items.end(),
                      [](const Review& a, const Review& b) { return a.date < b.date; });

            if (!saveReviews(reviewsPath(dataPath), items)) {
                respond(client, 500, "Internal Server Error", "application/json",
                        errorJson("cannot write reviews"));
            } else {
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/trash") {
            std::ostringstream out;
            out << "{\"count\":" << trash.size() << ",\"items\":[";
            for (std::size_t i = 0; i < trash.size(); ++i) {
                const Task& item = trash[trash.size() - 1 - i]; // 最近删除的排前面
                if (i) out << ',';
                out << "{\"title\":\"" << jsonEscape(item.title) << "\""
                    << ",\"priority\":" << static_cast<int>(item.priority)
                    << ",\"due\":\"" << jsonEscape(item.due) << "\"}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str());
        } else if (path == "/api/restore") {
            int index = 0;
            if (!parseInt(queryValue(query, "index"), index) || index < 0 ||
                static_cast<std::size_t>(index) >= trash.size()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid index"));
            } else {
                const std::size_t at = trash.size() - 1 - static_cast<std::size_t>(index);
                const Task task = trash[at];
                trash.erase(trash.begin() + static_cast<std::ptrdiff_t>(at));
                manager.restore(task);
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/clear-done") {
            const std::size_t removed = manager.removeDone();
            saveTasksLocked(manager, dataPath);
            respond(client, 200, "OK", "application/json",
                    "{\"ok\":true,\"removed\":" + std::to_string(removed) + "}");
        } else if (path == "/api/undo") {
            if (trash.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("nothing to undo"));
            } else {
                const Task task = trash.back();
                trash.pop_back();
                manager.restore(task);
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json",
                        "{\"ok\":true,\"id\":" + std::to_string(task.id) + "}");
            }
        } else if (path == "/api/export.json") {
            std::ostringstream out;
            out << "{\"app\":\"taskjournal\",\"version\":1,\"tasks\":[";
            bool first = true;
            for (const Task& task : manager.sorted(SortMode::Id)) {
                if (!first) out << ",";
                first = false;
                out << "{\"title\":\"" << jsonEscape(task.title) << "\""
                    << ",\"priority\":" << static_cast<int>(task.priority)
                    << ",\"due\":\"" << jsonEscape(task.due) << "\""
                    << ",\"target\":\"" << jsonEscape(task.target) << "\""
                    << ",\"repeat\":\"" << jsonEscape(task.repeat) << "\""
                    << ",\"notes\":\"" << jsonEscape(task.notes) << "\""
                    << ",\"done\":" << (task.done ? "true" : "false")
                    << ",\"tags\":[";
                for (std::size_t i = 0; i < task.tags.size(); ++i) {
                    if (i) out << ",";
                    out << "\"" << jsonEscape(task.tags[i]) << "\"";
                }
                out << "],\"subs\":[";
                for (std::size_t i = 0; i < task.subs.size(); ++i) {
                    if (i) out << ",";
                    out << "{\"title\":\"" << jsonEscape(task.subs[i].title) << "\",\"done\":"
                        << (task.subs[i].done ? "true" : "false") << "}";
                }
                out << "]}";
            }
            out << "]}";
            respond(client, 200, "OK", "application/json", out.str(),
                    "Content-Disposition: attachment; filename=\"taskjournal-backup.json\"\r\n");
        } else if (path == "/api/backup.txt") {
            std::string history;
            if (!readFileBytes(dirOf(dataPath) + TJ_SEP + "backups.txt", history)) history = "";
            if (history.empty()) {
                respond(client, 200, "OK", "text/plain; charset=utf-8", "（还没有每日快照）",
                        "Content-Disposition: attachment; filename=\"backups.txt\"\r\n");
            } else {
                respond(client, 200, "OK", "text/plain; charset=utf-8", history,
                        "Content-Disposition: attachment; filename=\"backups.txt\"\r\n");
            }
        } else if (path == "/api/account/delete") {
            std::lock_guard<std::mutex> authGuard(sessionsMutex);
            const std::string body = readBody(client, request, contentLengthOf(request));
            const Query form = parseQuery(body);
            const std::string pass = queryValue(form, "pass");
            const std::map<std::string, std::pair<std::string, std::string>>::const_iterator it =
                users.find(currentUser);

            if (currentUser.empty()) {
                respond(client, 401, "Unauthorized", "application/json", errorJson("login required"));
            } else if (it == users.end() || !verifyPassword(it->second.first, pass, it->second.second)) {
                respond(client, 403, "Forbidden", "application/json", errorJson("密码不对"));
            } else {
                const std::string name = currentUser;
                const std::string dir = userDataDir(baseDir, sanitizeUser(name));
                // 目录里还有附件/装饰，直接交给系统命令递归删除
                std::string cmd;
#ifdef _WIN32
                cmd = "rmdir /s /q \"" + dir + "\"";
#else
                cmd = "rm -rf '" + dir + "'";
#endif
                std::system(cmd.c_str());

                // 内存与文件里都抹掉这个账号
                {
                    std::lock_guard<std::mutex> guard(mapsMutex);
                    managers.erase(name);
                    trashes.erase(name);
                    loadedUsers.erase(name);
                }
                users.erase(name);
                saveUsersFile(baseDir, users);

                std::map<std::string, Recovery> items = loadRecovery(baseDir);
                items.erase(name);
                saveRecovery(baseDir, items);

                for (std::map<std::string, Session>::iterator s = sessions.begin(); s != sessions.end();) {
                    if (s->second.user == name) s = sessions.erase(s);
                    else ++s;
                }
                std::ofstream sout(sessionsFilePath(baseDir));
                for (const auto& item : sessions) {
                    sout << item.first << "\t" << item.second.user << "\t" << item.second.expires << "\n";
                }

                respond(client, 200, "OK", "application/json", "{\"ok\":true}",
                        sessionCookie("", secureCookie, 0) + csrfCookie("", secureCookie, 0));
            }
        } else if (path == "/api/export.md") {
            std::ostringstream md;
            md << "# 任务手账\n\n";
            const std::vector<Task> all = manager.sorted(SortMode::Id);
            const char* groups[2][2] = {{"## 未完成\n", "## 已完成\n"}, {"- [ ] ", "- [x] "}};
            for (int done = 0; done < 2; ++done) {
                bool header = false;
                for (const Task& task : all) {
                    if ((done == 1) != task.done) continue;
                    if (!header) { md << groups[0][done]; header = true; }
                    md << groups[1][done] << task.title;
                    md << "　`" << priorityText(task.priority) << "`";
                    if (!task.target.empty()) md << "　🎯 " << task.target;
                    if (!task.due.empty()) md << "　⏳ " << task.due;
                    md << "\n";
                }
                if (header) md << "\n";
            }
            respond(client, 200, "OK", "text/markdown", md.str(),
                    "Content-Disposition: attachment; filename=tasks.md\r\n");
        } else if (path == "/api/detach") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else if (!manager.removeFile(id, queryValue(query, "name"))) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such attachment"));
            } else {
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/tagadd" || path == "/api/tagremove") {
            int id = 0;
            const std::string tag = queryValue(query, "tag");
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else if (tag.empty()) {
                respond(client, 400, "Bad Request", "application/json", errorJson("empty tag"));
            } else {
                const bool ok = path == "/api/tagadd" ? manager.addTag(id, tag)
                                                      : manager.removeTag(id, tag);
                saveTasksLocked(manager, dataPath);
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson("tag unchanged"));
            }
        } else if (path == "/api/spent") {
            int id = 0;
            int seconds = 0;
            if (!parseInt(queryValue(query, "id"), id) ||
                !parseInt(queryValue(query, "seconds"), seconds) || seconds <= 0) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id or seconds"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                manager.addSpent(id, seconds);
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/sticker") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                manager.setSticker(id, queryValue(query, "sticker"));
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/notes") {            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                manager.setNotes(id, queryValue(query, "notes"));
                saveTasksLocked(manager, dataPath);
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (path == "/api/audio") {
            const std::map<std::string, std::string> items = loadAudioList(dataPath);
            if (method == "POST") {
                const std::string kind = queryValue(query, "kind");
                const std::string rawName = queryValue(query, "name", "audio.mp3");
                const bool kindOk = (kind == "click" || kind == "bgm" || kind == "amb_rain" ||
                                     kind == "amb_fire" || kind == "amb_cafe" || kind == "amb_white");
                if (!kindOk) {
                    respond(client, 400, "Bad Request", "application/json",
                            errorJson("kind must be click, bgm or amb_*"));
                } else {
                    const std::string body = readBody(client, request, contentLengthOf(request));
                    if (body.empty()) {
                        respond(client, 400, "Bad Request", "application/json", errorJson("empty audio"));
                    } else {
                        ensureDir(audioDir(dataPath));
                        const std::size_t dot = rawName.find_last_of('.');
                        std::string ext = dot == std::string::npos ? ".mp3" : rawName.substr(dot);
                        for (char& c : ext) {
                            if (!std::isalnum(static_cast<unsigned char>(c)) && c != '.') c = '_';
                        }
                        const std::string stored = kind + ext;
                        if (!writeFileBytes(audioDir(dataPath) + TJ_SEP + stored, body)) {
                            respond(client, 500, "Internal Server Error", "application/json",
                                    errorJson("cannot write audio"));
                        } else {
                            std::map<std::string, std::string> updated = items;
                            updated[kind] = stored;
                            saveAudioList(dataPath, updated);
                            respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                        }
                    }
                }
            } else {
                std::ostringstream out;
                out << "{";
                bool first = true;
                for (const auto& item : items) {
                    if (!first) out << ",";
                    first = false;
                    out << "\"" << item.first << "\":\"" << jsonEscape(item.second) << "\"";
                }
                out << "}";
                respond(client, 200, "OK", "application/json", out.str());
            }
        } else if (path.rfind("/sounds/", 0) == 0) {
            const std::string safe = sanitizeName(path.substr(8));
            std::string data;
#ifdef _WIN32
            // Windows 版本把音效嵌进 exe，单文件即可带走
            const std::map<std::string, std::wstring> embedded = {
                {"pencil.mp3", L"SND_PENCIL"},
                {"pen-click.mp3", L"SND_PEN"},
                {"hole-punch.mp3", L"SND_PUNCH"},
                {"wooden-click.mp3", L"SND_WOOD"},
                {"underline.mp3", L"SND_UNDERLINE"},
                {"page-flip.mp3", L"SND_PAGE"}};
            const std::map<std::string, std::wstring>::const_iterator foundName = embedded.find(safe);
            if (foundName != embedded.end()) {
                HRSRC info = FindResourceW(nullptr, foundName->second.c_str(), MAKEINTRESOURCEW(10));
                if (info != nullptr) {
                    HGLOBAL handle = LoadResource(nullptr, info);
                    const DWORD size = SizeofResource(nullptr, info);
                    if (handle != nullptr && size > 0) {
                        const char* bytes = static_cast<const char*>(LockResource(handle));
                        data.assign(bytes, static_cast<std::size_t>(size));
                    }
                }
            }
#endif
            if (data.empty()) {
                readFileBytes(baseDir + TJ_SEP + "sounds" + TJ_SEP + safe, data);
            }
            if (data.empty()) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such sound"));
            } else {
                respond(client, 200, "OK", mimeOf(safe), data,
                        "Cache-Control: max-age=86400\r\nAccept-Ranges: none\r\n");
            }
        } else if (path == "/audio") {
            const std::string kind = queryValue(query, "kind");
            const std::map<std::string, std::string> items = loadAudioList(dataPath);
            const std::map<std::string, std::string>::const_iterator it = items.find(kind);
            if (it == items.end()) {
                respond(client, 404, "Not Found", "application/json", errorJson("no audio"));
            } else {
                std::string data;
                if (!readFileBytes(audioDir(dataPath) + TJ_SEP + it->second, data)) {
                    respond(client, 404, "Not Found", "application/json", errorJson("no audio"));
                } else {
                    respond(client, 200, "OK", mimeOf(it->second), data,
                            "Accept-Ranges: none\r\n");
                }
            }
        } else if (path == "/api/decor") {
            if (method == "POST") {
                const std::string body = readBody(client, request, contentLengthOf(request));
                if (body.empty()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("empty image"));
                } else {
                    const std::string dir = decorDir(dataPath);
                    ensureDir(dir);
                    const std::string base = "decor-" + std::to_string(static_cast<long long>(std::time(nullptr))) +
                                             "-" + sanitizeName(queryValue(query, "name", "image.png"));
                    std::string stored = base;
                    {
                        std::string probe;
                        for (int n = 2; readFileBytes(dir + TJ_SEP + stored, probe); ++n) {
                            const std::size_t dot = base.find_last_of('.');
                            stored = dot == std::string::npos
                                         ? base + "-" + std::to_string(n)
                                         : base.substr(0, dot) + "-" + std::to_string(n) + base.substr(dot);
                        }
                    }
                    if (!writeFileBytes(dir + TJ_SEP + stored, body)) {
                        respond(client, 500, "Internal Server Error", "application/json",
                                errorJson("cannot write decoration"));
                    } else {
                        std::vector<Decor> items = loadDecor(decorFile(dataPath));
                        Decor item;
                        item.name = stored;
                        item.x = 50;
                        item.y = 34;
                        item.scale = 1;
                        item.rot = 0;
                        items.push_back(item);
                        saveDecor(decorFile(dataPath), items);
                        respond(client, 200, "OK", "application/json", decorJson(items));
                    }
                }
            } else {
                respond(client, 200, "OK", "application/json",
                        decorJson(loadDecor(decorFile(dataPath))));
            }
        } else if (path == "/api/decor/update") {
            const std::string name = queryValue(query, "name");
            std::vector<Decor> items = loadDecor(decorFile(dataPath));
            bool found = false;
            for (Decor& item : items) {
                if (item.name != name) continue;
                item.x = queryNumber(query, "x", item.x);
                item.y = queryNumber(query, "y", item.y);
                item.scale = queryNumber(query, "scale", item.scale);
                item.rot = queryNumber(query, "rot", item.rot);
                found = true;
            }
            if (!found) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such decoration"));
            } else {
                saveDecor(decorFile(dataPath), items);
                respond(client, 200, "OK", "application/json", decorJson(items));
            }
        } else if (path == "/api/decor/remove") {
            const std::string name = queryValue(query, "name");
            std::vector<Decor> items = loadDecor(decorFile(dataPath));
            const std::size_t before = items.size();
            items.erase(std::remove_if(items.begin(), items.end(),
                                       [&](const Decor& item) { return item.name == name; }),
                        items.end());
            if (items.size() == before) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such decoration"));
            } else {
                saveDecor(decorFile(dataPath), items);
                DeleteFileA((decorDir(dataPath) + TJ_SEP + sanitizeName(name)).c_str());
                respond(client, 200, "OK", "application/json", decorJson(items));
            }
        } else if (path == "/decor") {
            const std::string name = sanitizeName(queryValue(query, "name"));
            std::string data;
            if (!readFileBytes(decorDir(dataPath) + TJ_SEP + name, data)) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such file"));
            } else {
                respond(client, 200, "OK", mimeOf(name), data,
                        "Content-Disposition: inline; filename=\"" + name + "\"\r\n");
            }
        } else if (path == "/api/attach") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                const std::string body = readBody(client, request, contentLengthOf(request));
                if (body.empty()) {
                    respond(client, 400, "Bad Request", "application/json", errorJson("empty file"));
                } else {
                    const std::string dir = attachmentsDir(dataPath);
                    ensureDir(dir);
                    const std::string stored = std::to_string(id) + "_" +
                                               sanitizeName(queryValue(query, "name", "file"));
                    if (!writeFileBytes(dir + TJ_SEP + stored, body)) {
                        respond(client, 500, "Internal Server Error", "application/json",
                                errorJson("cannot write attachment"));
                    } else {
                        manager.addFile(id, stored);
                        saveTasksLocked(manager, dataPath);
                        respond(client, 200, "OK", "application/json",
                                "{\"ok\":true,\"name\":\"" + jsonEscape(stored) + "\"}");
                    }
                }
            }
        } else if (path == "/attach") {
            const std::string name = sanitizeName(queryValue(query, "name"));
            std::string data;
            if (!readFileBytes(attachmentsDir(dataPath) + TJ_SEP + name, data)) {
                respond(client, 404, "Not Found", "application/json", errorJson("no such file"));
            } else {
                respond(client, 200, "OK", mimeOf(name), data,
                        "Content-Disposition: inline; filename=\"" + name + "\"\r\n");
            }
        } else if (path == "/api/subadd" || path == "/api/subtoggle" || path == "/api/subremove") {            int id = 0;
            int index = 0;
            const bool needIndex = path != "/api/subadd";
            if (!parseInt(queryValue(query, "id"), id) ||
                (needIndex && (!parseInt(queryValue(query, "index"), index) || index < 0))) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id or index"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                bool ok = false;
                if (path == "/api/subadd") {
                    ok = manager.addSub(id, queryValue(query, "title"));
                } else if (path == "/api/subtoggle") {
                    ok = manager.toggleSub(id, static_cast<std::size_t>(index));
                } else {
                    ok = manager.removeSub(id, static_cast<std::size_t>(index));
                }
                if (ok) saveTasksLocked(manager, dataPath);
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson("invalid subtask"));
            }
        } else if (path == "/api/done" || path == "/api/remove" || path == "/api/update") {
            int id = 0;
            if (!parseInt(queryValue(query, "id"), id)) {
                respond(client, 400, "Bad Request", "application/json", errorJson("invalid id"));
            } else if (!manager.contains(id)) {
                respond(client, 404, "Not Found", "application/json", errorJson("task not found"));
            } else {
                bool ok = true;
                std::string errorText = "invalid priority";
                if (path == "/api/done") {
                    // 同一个接口做开关：已完成就取消，未完成就标记完成
                    bool wasDone = false;
                    for (const Task& task : manager.sorted(SortMode::Id)) {
                        if (task.id == id) wasDone = task.done;
                    }
                    ok = wasDone ? manager.markUndone(id) : manager.markDone(id);
                    if (ok) manager.setDoneAt(id, wasDone ? "" : localDateString());

                    // 重复任务：刚被勾选完成时，自动生成下一次
                    if (ok && !wasDone) {
                        const Task* live = manager.find(id);
                        if (live != nullptr && !live->repeat.empty()) {
                            const Task source = *live; // 复制一份，add 会让迭代器失效
                            const std::string nextDue = shiftDate(source.due, source.repeat);
                            const std::string nextTarget = source.target.empty()
                                                               ? std::string()
                                                               : shiftDate(source.target, source.repeat);
                            if (manager.add(source.title, source.priority, nextDue, nextTarget,
                                            source.repeat)) {
                                const std::vector<Task> all = manager.sorted(SortMode::Id);
                                if (!all.empty()) {
                                    const int newId = all.back().id;
                                    manager.setNotes(newId, source.notes);
                                    for (const SubTask& sub : source.subs) {
                                        manager.addSub(newId, sub.title);
                                    }
                                }
                            }
                        }
                    }
                } else if (path == "/api/remove") {
                    const Task* victim = manager.find(id);
                    if (victim) {
                        trash.push_back(*victim); // 留着给撤销用
                        if (trash.size() > 30) trash.erase(trash.begin());
                    }
                    ok = manager.remove(id);
                } else {
                    const std::string priorityText = queryValue(query, "priority");
                    if (!priorityText.empty()) {
                        Priority priority = Priority::Medium;
                        if (!priorityFromValue(priorityText, priority)) ok = false;
                        else manager.setPriority(id, priority);
                    }

                    // 先算出生效后的日期再校验，避免出现目标晚于截止的半成品
                    std::string effectiveDue;
                    std::string effectiveTarget;
                    for (const Task& task : manager.sorted(SortMode::Id)) {
                        if (task.id == id) {
                            effectiveDue = task.due;
                            effectiveTarget = task.target;
                        }
                    }
                    const std::string due = queryValue(query, "due");
                    if (!due.empty()) effectiveDue = (due == "-") ? "" : due;
                    const std::string target = queryValue(query, "target");
                    if (!target.empty()) effectiveTarget = (target == "-") ? "" : target;

                    if (ok && !datesConsistent(effectiveDue, effectiveTarget)) {
                        ok = false;
                        errorText = "target completion date must not be later than the due date";
                    }
                    if (ok && !due.empty()) manager.setDue(id, effectiveDue);
                    if (ok && !target.empty()) manager.setTarget(id, effectiveTarget);
                }
                saveTasksLocked(manager, dataPath);
                respond(client, ok ? 200 : 400, ok ? "OK" : "Bad Request", "application/json",
                        ok ? "{\"ok\":true}" : errorJson(errorText));
            }
        } else {
            respond(client, 404, "Not Found", "application/json", errorJson("unknown path"));
        }

        shutdown(client, SD_SEND);
        closesocket(client);
    };

    // 固定的工作线程池
    unsigned workerCount = std::thread::hardware_concurrency();
    if (workerCount < 4) workerCount = 4;
    if (workerCount > 16) workerCount = 16;
    std::vector<std::thread> workers;
    workers.reserve(workerCount);
    for (unsigned i = 0; i < workerCount; ++i) {
        workers.emplace_back([&]() {
            while (true) {
                SOCKET client;
                {
                    std::unique_lock<std::mutex> lock(queueMutex);
                    queueCv.wait(lock, [&]() { return !pending.empty(); });
                    client = pending.front();
                    pending.pop_front();
                }
                handleClient(client);
            }
        });
    }

    while (true) {
        SOCKET client = accept(server, nullptr, nullptr);
        if (client == INVALID_SOCKET) continue;
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            pending.push_back(client);
        }
        queueCv.notify_one();
    }

    for (std::thread& worker : workers) worker.join();
    closesocket(server);
    WSACleanup();
    return 0;
}
