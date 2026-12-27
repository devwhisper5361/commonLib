#pragma once

#include "LogMessage.h"

#include <mutex>
#include <shared_mutex>
#include <vector>

namespace commonlib {
    class LogBuffer {
    public:
        LogBuffer() = default;
        ~LogBuffer() = default;

        void addMessage(const LogMessage& msg);
        std::vector<LogMessage>::size_type count() const;
        std::vector<LogMessage> messagesCopy() const;

    private:
        std::vector<LogMessage> m_logMessages;
        mutable std::shared_mutex m_lock;
    };
} // namespace commonlib