#include "http.h"

#include <cctype>
#include <cstring>
#include <sstream>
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

std::string jsonGetString(const std::string& object, const std::string& key, const std::string& fallback) {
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

std::string queryValue(const Query& query, const std::string& key, const std::string& fallback) {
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
             const std::string& body, const std::string& extraHeaders) {
    std::ostringstream head;
    head << "HTTP/1.1 " << status << " " << statusText << "\r\n"
         << "Content-Type: " << contentType << "; charset=utf-8\r\n";
    if (!extraHeaders.empty()) head << extraHeaders;
    head << "Content-Length: " << body.size() << "\r\n";
    if (extraHeaders.find("Cache-Control:") == std::string::npos) {
        head << "Cache-Control: no-store\r\n";
    }
    head << "Connection: close\r\n\r\n";
    writeAll(client, head.str() + body);
}

std::size_t contentLengthOf(const std::string& request) {
    const std::string value = trim(headerValue(request, "Content-Length:"));
    if (value.empty()) return 0;
    try {
        return static_cast<std::size_t>(std::stoull(value));
    } catch (...) {
        return 0;
    }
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

std::string headerValue(const std::string& request, const std::string& name) {
    // 按行匹配、大小写不敏感：HTTP/2 会把请求头名全部转成小写
    std::size_t pos = 0;
    while (pos < request.size()) {
        const std::size_t lineEnd = request.find("\r\n", pos);
        const std::size_t end = (lineEnd == std::string::npos) ? request.size() : lineEnd;
        if (end > pos && end - pos >= name.size()) {
            bool match = true;
            for (std::size_t i = 0; i < name.size(); ++i) {
                if (std::tolower(static_cast<unsigned char>(request[pos + i])) !=
                    std::tolower(static_cast<unsigned char>(name[i]))) {
                    match = false;
                    break;
                }
            }
            if (match) {
                std::size_t start = pos + name.size();
                while (start < end && (request[start] == ' ' || request[start] == '\t')) ++start;
                return request.substr(start, end - start);
            }
        }
        if (lineEnd == std::string::npos) break;
        pos = lineEnd + 2;
    }
    return {};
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
