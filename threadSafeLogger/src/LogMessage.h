#pragma once

#include <chrono>
#include <string>

class LogMessage
{
    public:
        ~LogMessage() = default;
        
        enum LogLevel {
            debug,
            info,
            error,
            warning
        };

        LogMessage(LogLevel level, const std::string &msg) :
            m_level(level), 
            m_text(msg), 
            m_timestamp(std::chrono::system_clock::now()) {
        }

        std::string message() const;
        LogLevel level() const;
        
    private:
        LogLevel m_level;
        std::string m_text;
        std::chrono::system_clock::time_point m_timestamp;
};