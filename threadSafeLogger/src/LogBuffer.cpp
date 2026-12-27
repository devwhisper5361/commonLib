#include "LogBuffer.h"

namespace commonlib {
    void LogBuffer::addMessage(const LogMessage& msg) {
        std::unique_lock<std::shared_mutex> lock(m_lock);
        m_logMessages.emplace_back(msg);
    }

    std::vector<LogMessage>::size_type LogBuffer::count() const {
        std::shared_lock<std::shared_mutex> lock(m_lock);
        return m_logMessages.size();
    }

    std::vector<LogMessage> LogBuffer::messagesCopy() const {
        std::shared_lock<std::shared_mutex> lock(m_lock);
        return m_logMessages;
    }
} // namespace commonlib