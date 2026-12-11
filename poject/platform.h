// 平台相关：Windows 用 WinSock，其它平台走 POSIX 兼容层
#pragma once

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
