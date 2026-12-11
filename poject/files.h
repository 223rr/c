// 文件与目录：路径、读写、跨进程锁、装饰/复盘数据、每日备份
#pragma once

#include "platform.h"
#include "task.h"
#include "http.h"

#include <map>
#include <string>
#include <vector>

#ifdef _WIN32
#include <string>
std::wstring toWide(const std::string& text);
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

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

struct Decor {
    std::string name;
    double x = 50;
    double y = 30;
    double scale = 1;
    double rot = 0;
};

struct Review {
    std::string date;
    std::string mood;
    std::string text;
};

std::string defaultDataPath(const char* argv0);
std::string dirOf(const std::string& path);
void ensureDir(const std::string& path);
std::string attachmentsDir(const std::string& dataPath);
std::string decorDir(const std::string& dataPath);
std::string audioDir(const std::string& dataPath);
std::string audioListFile(const std::string& dataPath);
std::map<std::string, std::string> loadAudioList(const std::string& dataPath);
bool saveAudioList(const std::string& dataPath, const std::map<std::string, std::string>& items);
bool saveDecor(const std::string& path, const std::vector<Decor>& items);
std::string decorJson(const std::vector<Decor>& items);
std::string decorFile(const std::string& dataPath);
std::vector<Decor> loadDecor(const std::string& path);
std::string sanitizeName(const std::string& name);
double queryNumber(const Query& query, const std::string& key, double fallback);
bool writeFileBytes(const std::string& path, const std::string& data);
bool readFileBytes(const std::string& path, std::string& data);
std::string localDateString(int offsetDays = 0);
std::string reviewsPath(const std::string& dataPath);
std::string escapeLine(const std::string& text);
std::string unescapeLine(const std::string& text);
std::vector<Review> loadReviews(const std::string& path);
bool saveReviews(const std::string& path, const std::vector<Review>& items);
int daysInMonth(int year, int month);
std::string shiftDate(const std::string& date, const std::string& repeat);
void recordDailyBackup(const std::string& dataPath);
void saveTasksLocked(TaskManager& manager, const std::string& path);