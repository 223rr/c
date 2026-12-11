// HTTP 与文本工具：请求读取、响应输出、URL/查询串/Cookie、JSON 读写
#pragma once

#include "platform.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

std::string toLower(std::string text);
std::string trim(const std::string& text);

std::string jsonEscape(const std::string& text);
std::string jsonUnescapeAt(const std::string& text, std::size_t& pos);
std::string jsonGetString(const std::string& object, const std::string& key,
                          const std::string& fallback = "");
long jsonGetInt(const std::string& object, const std::string& key, long fallback = 0);
bool jsonGetBool(const std::string& object, const std::string& key, bool fallback = false);
std::vector<std::string> jsonGetArray(const std::string& array);
std::vector<std::string> jsonSplitObjects(const std::string& text);

std::string urlDecode(const std::string& text);
using Query = std::vector<std::pair<std::string, std::string>>;
Query parseQuery(const std::string& text);
std::string queryValue(const Query& query, const std::string& key, const std::string& fallback = "");
bool parseInt(const std::string& text, int& value);

std::string readRequestText(SOCKET client);
void writeAll(SOCKET client, const std::string& text);
void respond(SOCKET client, int status, const char* statusText, const char* contentType,
             const std::string& body, const std::string& extraHeaders = "");
std::size_t contentLengthOf(const std::string& request);
std::string readBody(SOCKET client, const std::string& request, std::size_t length);

const char* mimeOf(const std::string& name);
std::string headerValue(const std::string& request, const std::string& name);
std::string cookieValue(const std::string& cookies, const std::string& key);
