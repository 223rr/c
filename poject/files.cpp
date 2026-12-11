#include "files.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>
#ifndef _WIN32
#include <fcntl.h>
#include <sys/file.h>
#endif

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

std::string attachmentsDir(const std::string& dataPath) {
    return dirOf(dataPath) + TJ_SEP + "attachments";
}

// 手账表面装饰（贴纸/照片）单独放一个目录，位置存在 decor.txt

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
std::string localDateString(int offsetDays) {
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
