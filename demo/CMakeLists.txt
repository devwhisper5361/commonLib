add_executable(demo main.cpp)

target_compile_options(demo PRIVATE -Wall -Wextra -Wpedantic -Werror)

target_link_libraries(demo PUBLIC usrThreadLib threadSafeLogger)