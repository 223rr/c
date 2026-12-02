// 让同一个 server.cpp 也能在 Linux 上编译：把用到的 Windows API 映射到 POSIX。
#pragma once
#ifndef _WIN32

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

using SOCKET = int;
#define INVALID_SOCKET (-1)
#define SOCKET_ERROR (-1)
#define SD_SEND SHUT_WR

#ifndef BOOL
#define BOOL int
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#define MAKEWORD(a, b) 0

struct WSADATA {
    int unused;
};

inline int closesocket(int fd) { return ::close(fd); }
inline int WSAStartup(int, void*) { return 0; }
inline int WSACleanup() { return 0; }
inline int CreateDirectoryA(const char* path, void*) { return ::mkdir(path, 0755); }
inline int DeleteFileA(const char* path) { return ::unlink(path); }
inline void ShellExecuteA(void*, const char*, const char*, const char*, const char*, int) {}

#endif // !_WIN32
