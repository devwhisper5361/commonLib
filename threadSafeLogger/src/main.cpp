
#include <iostream>

#include "LogBuffer.h"
#include "LogMessage.h"

int main()
{
    LogMessage msg(LogMessage::LogLevel::info, "Hello World!");
    std::cout << "Level = " << msg.level() << " msg: " << msg.message() << std::endl;

    LogBuffer logBuffer;
    logBuffer.addMessage({LogMessage::LogLevel::info, "Hello World!"});
    logBuffer.addMessage({LogMessage::LogLevel::debug, "Hello Everyone!"});
    std::cout << "Number of messages = " << logBuffer.count() << "\n";

    for (auto& logMsg : logBuffer.messagesCopy()) {
        std::cout << "msg: " << logMsg.message() << std::endl;
    }

    return 0;
}