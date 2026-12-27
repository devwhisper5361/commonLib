find_package(Threads REQUIRED)

add_library(usrThreadLib STATIC src/ThreadPool.cpp src/ManagedThread.cpp)

target_compile_options(usrThreadLib PRIVATE -Wall -Wextra -Wpedantic -Werror)

target_include_directories(usrThreadLib PUBLIC include)

target_link_libraries(usrThreadLib PUBLIC Threads::Threads)