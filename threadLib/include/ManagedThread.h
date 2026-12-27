#pragma once

#include <functional>
#include <stop_token>
#include <thread>

namespace commonlib {

    class ManagedThread {

    public:
        using Task = std::function<void(std::stop_token)>;

        explicit ManagedThread(Task);
        ~ManagedThread();

        ManagedThread(const ManagedThread&) = delete;
        ManagedThread& operator=(const ManagedThread&) noexcept = delete;

        ManagedThread(ManagedThread&&) = default;
        ManagedThread& operator=(ManagedThread&&) noexcept = default;

        std::jthread::id getId() const noexcept;
        void requestStop();
        void join();
        bool joinable() const;

    private:
        std::jthread m_thread;
    };

} // namespace commonlib