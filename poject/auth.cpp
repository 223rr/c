#include "auth.h"

#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>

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

// ---------------- 账号与会话 ----------------
// 多用户模式下，每个账号的数据放在 <程序目录>/users/<用户名>/ 下。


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

std::int64_t nowSeconds() { return static_cast<std::int64_t>(std::time(nullptr)); }

const std::int64_t kSessionTtl = 30 * 24 * 60 * 60; // 30 天

// 简单的滑动窗口限流：同一 IP 对登录/注册/找回的尝试次数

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