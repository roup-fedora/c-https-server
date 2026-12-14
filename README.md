TCP Server (C17)

A blazingly fast, zero-dependency static HTTP server written in raw C.

Built from scratch using only POSIX sockets and the C standard library. No frameworks, no external dependencies.

## Features
- Raw TCP sockets (`socket`, `bind`, `listen`, `accept`)
- HTTP/1.0 request parsing
- MIME type detection (`.html`, `.css`, `.js`, `.png`, `.jpeg`)
- Static file streaming
- Basic path traversal protection (403 Forbidden)
- Custom 404 handling
- The architecture (Sockets → Parser → File Streamer).

## Build
It can be done in the following two ways:
-   ```sh 
    mkdir build && cd build
    cmake ..
    make
    ```
OR

- ```sh
  cmake -B build
  cmake --build build
  ```

## Usage

1. Build the project (see above).
2. Run the executable from the project root:
   ```bash
  ./build/tcp_server
  
3. 


## License

This project is licensed under the MIT License - see the [LICENSE](license) file for details.
