
#include <iostream>

#include "LogBuffer.h"
#include "LogMessage.h"
#include "ThreadPool.h"

void writeLogMessages(commonlib::LogBuffer&);

int main() {
    commonlib::LogBuffer logBuffer;

    {
        commonlib::ThreadPool threadPool{2};
        threadPool.submit([&logBuffer] { writeLogMessages(logBuffer); });
        threadPool.submit([&logBuffer] { writeLogMessages(logBuffer); });
    }

    std::cout << "Number of messages = " << logBuffer.count() << "\n";

    return 0;
}

void writeLogMessages(commonlib::LogBuffer& logBuffer) {
    for (int i = 0; i < 100; i++) {
        logBuffer.addMessage({commonlib::LogMessage::LogLevel::info, "Hello!"});
    }
}