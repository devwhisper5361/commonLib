#include "ManagedThread.h"

#include <utility>

namespace commonlib {
    ManagedThread::ManagedThread(Task task) : m_thread(std::jthread(std::move(task))) {}

    ManagedThread::~ManagedThread() {
        m_thread.request_stop();

        if (m_thread.joinable()) {
            m_thread.join();
        }
    }

    std::jthread::id ManagedThread::getId() const noexcept {
        return m_thread.get_id();
    }

    void ManagedThread::requestStop() {
        m_thread.request_stop();
    }

    void ManagedThread::join() {
        if (m_thread.joinable()) {
            m_thread.join();
        }
    }

    bool ManagedThread::joinable() const {
        return m_thread.joinable();
    }
} // namespace commonlib