#include "ThreadPool.h"

#include <stdexcept>

namespace commonlib {

    ThreadPool::ThreadPool(unsigned int count) {
        for (unsigned int i = 0; i < count; i++) {
            m_threads.emplace_back(ManagedThread([this](std::stop_token st) { workerLoop(st); }));
        }
    }

    ThreadPool::~ThreadPool() {
        std::unique_lock<std::mutex> lock(m_taskQueueMutex);
        m_stopping = true;
        lock.unlock();

        for (auto& thread : m_threads) {
            thread.requestStop();
        }

        m_cv.notify_all();
        for (auto& thread : m_threads) {
            if (thread.joinable()) {
                thread.join();
            }
        }
    }

    void ThreadPool::submit(std::function<void()> task) {
        std::unique_lock<std::mutex> lock(m_taskQueueMutex);
        if (m_stopping) {
            throw std::runtime_error("Executor is stopped; task rejected");
        }
        m_taskQueue.emplace(task);
        m_cv.notify_one();
    }

    void ThreadPool::workerLoop(std::stop_token st) {
        for (;;) {
            std::unique_lock<std::mutex> lock(m_taskQueueMutex);
            m_cv.wait(lock, st, [this] { return !m_taskQueue.empty(); });

            if (m_taskQueue.empty()) {
                return;
            }

            auto task = m_taskQueue.front();
            m_taskQueue.pop();

            lock.unlock();

            task();
        }
    }
} // namespace commonlib