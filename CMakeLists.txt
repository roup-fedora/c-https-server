cmake_minimum_required(VERSION 3.20)
project(TCP_Server C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(OpenSSL 3.0 REQUIRED)
find_package(Threads REQUIRED)

add_library(server_core STATIC
        src/server.c
        src/content_type.c
        src/misc_utils.c
        src/io.c
        src/tls.c
)

target_include_directories(server_core PUBLIC includes)
target_link_libraries(server_core PUBLIC OpenSSL::SSL OpenSSL::Crypto)
target_compile_options(server_core PRIVATE -Wall -Wextra -Werror -O2)

add_executable(tcp_server src/main.c)
target_link_libraries(tcp_server PRIVATE server_core Threads::Threads)
target_compile_options(tcp_server PRIVATE -Wall -Wextra -Werror -O2)