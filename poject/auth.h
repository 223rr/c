// 账号与会话：口令哈希、会话、密保、限流
#pragma once

#include "platform.h"
#include "http.h"
#include "files.h"

#include <cstdint>
#include <deque>
#include <map>
#include <mutex>
#include <string>
#include <utility>

std::int64_t nowSeconds();

struct Session {
    std::string user;
    std::int64_t expires = 0;
    std::int64_t seen = 0; // 最近活动时间，用于空闲超时
};

struct Recovery {
    std::string salt;
    std::string hash;
    std::string question;
};

struct RateLimiter {
    std::mutex mutex;
    std::map<std::string, std::deque<std::int64_t>> hits;

    void note(const std::string& key) {
        std::lock_guard<std::mutex> guard(mutex);
        hits[key].push_back(nowSeconds());
    }

    std::size_t count(const std::string& key, std::int64_t windowSeconds) {
        std::lock_guard<std::mutex> guard(mutex);
        std::deque<std::int64_t>& queue = hits[key];
        const std::int64_t now = nowSeconds();
        while (!queue.empty() && now - queue.front() > windowSeconds) queue.pop_front();
        return queue.size();
    }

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

extern RateLimiter gRateLimiter;
extern const std::int64_t kSessionTtl;

std::string sha256Hex(const std::string& text);
std::string stretchHash(const std::string& salt, const std::string& pass);
bool verifyPassword(const std::string& salt, const std::string& pass, const std::string& stored);
bool passwordNeedsUpgrade(const std::string& stored);
std::string randomToken();
std::string clientAddress(const std::string& request);
std::string usersFilePath(const std::string& base);
std::string sessionsFilePath(const std::string& base);
std::string recoveryFilePath(const std::string& base);
void saveUsersFile(const std::string& baseDir,
                   const std::map<std::string, std::pair<std::string, std::string>>& users);
std::map<std::string, Recovery> loadRecovery(const std::string& baseDir);
bool saveRecovery(const std::string& baseDir, const std::map<std::string, Recovery>& items);
std::string normalizeAnswer(std::string answer);
std::string userDataDir(const std::string& base, const std::string& user);
std::string sanitizeUser(const std::string& name);
bool validAccountName(const std::string& name);
std::string sessionCookie(const std::string& token, bool secure, int maxAge);
std::string csrfCookie(const std::string& value, bool secure, int maxAge);
int resetPassword(const std::string& baseDir, const std::string& name);