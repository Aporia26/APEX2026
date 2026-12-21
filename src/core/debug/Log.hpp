#pragma once

#include <string>
#include <format>

class Log
{
public:
    static void Init(const std::string& logFilePath = "apex_editor.log");
    static void Shutdown();
    static void LogSystemInfo();

    static void Trace(const std::string& msg);
    static void Debug(const std::string& msg);
    static void Info(const std::string& msg);
    static void Warn(const std::string& msg);
    static void Error(const std::string& msg);
    static void Critical(const std::string& msg);
};

#define APEX_TRACE(...)    ::Log::Trace(std::format(__VA_ARGS__))
#define APEX_DEBUG(...)    ::Log::Debug(std::format(__VA_ARGS__))
#define APEX_INFO(...)     ::Log::Info(std::format(__VA_ARGS__))
#define APEX_WARN(...)     ::Log::Warn(std::format(__VA_ARGS__))
#define APEX_ERROR(...)    ::Log::Error(std::format(__VA_ARGS__))
#define APEX_CRITICAL(...) ::Log::Critical(std::format(__VA_ARGS__))
