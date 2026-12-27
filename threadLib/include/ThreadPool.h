#pragma once

#include "ManagedThread.h"

#include <condition_variable>
#include <functional>
#include <mutex>
#include <queue>
#include <stop_token>
#include <thread>
#include <vector>

namespace commonlib {
    class ThreadPool {
    public:
        ThreadPool(unsigned int count);

        ~ThreadPool();

        void submit(std::function<void()>);

    private:
        void workerLoop(std::stop_token);

        std::queue<std::function<void()>> m_taskQueue;
        mutable std::mutex m_taskQueueMutex;
        std::condition_variable_any m_cv;
        std::vector<ManagedThread> m_threads;
        bool m_stopping{false};
    };
} // namespace commonlib