cmake_minimum_required(VERSION 4.3) # Or whatever version you have
project(TCP_Server C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Create a static library for the server logic
add_library(server_core STATIC
        src/server.c
        src/content_type.c
        src/misc_utils.c
)

# Tell the library where the headers are
target_include_directories(server_core PUBLIC includes)

# Create the executable
add_executable(tcp_server src/main.c)

# Link the executable to the library
target_link_libraries(tcp_server PRIVATE server_core)

# Enable warnings
target_compile_options(tcp_server PRIVATE -Wall -Wextra -Werror -O2)
target_compile_options(server_core PRIVATE -Wall -Wextra -Werror -O2)