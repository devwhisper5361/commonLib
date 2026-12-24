#include "LogMessage.h"

std::string LogMessage::message() const
{
    return m_text;
}

LogMessage::LogLevel LogMessage::level() const
{
    return m_level;
}