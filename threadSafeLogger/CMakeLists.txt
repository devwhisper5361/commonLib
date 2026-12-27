add_library(threadSafeLogger src/LogMessage.cpp src/LogBuffer.cpp)

target_compile_options(threadSafeLogger PRIVATE -Wall -Wextra -Wpedantic -Werror)

target_include_directories(threadSafeLogger PUBLIC include)

target_link_libraries(threadSafeLogger PUBLIC usrThreadLib)