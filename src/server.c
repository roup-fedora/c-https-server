// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0
//
// Created by roup on 12/12/2026.
//

#include "server.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/stat.h>

int server(int port) {
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd < 0) {
		perror("socket");
		exit(1);
	}

	struct sockaddr_in address = {0};
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_ANY);
	address.sin_port = htons(port);

	// reuse the address
	int yes = 1;
	setsockopt(
		server_fd,
		SOL_SOCKET,
		SO_REUSEADDR,
		&yes, // optionally use `(const char*)&yes,`
		sizeof(yes)
	);

	if (bind(server_fd, (struct sockaddr *) &address, sizeof(address)) < 0) {
		perror("bind");
		exit(1);
	}

	if (listen(server_fd, 10) < 0) { // use 5 or 10 in 2nd arg of listen()
		perror("listen");
		exit(1);
	}


	printf("listening for connections on port %d\n", port);
	while (1) {
		int client = accept(
			server_fd,
			NULL, // optionally use `(struct sockaddr *) &address,`
			NULL // does not care who the client is
		);
		if (client < 0) {
			perror("accept");
			continue;
		}
		printf("client fd: %d\n", client);

		char request[4096];
		ssize_t n = read(client, request, sizeof(request) - 1);

		if (n <= 0) {
			close(client);
			continue;
		}

		// set request at bytes read to the null terminator
		request[n] = '\0';

		// method and path
		char method[16], path[512];
		if (sscanf(request, "%15s %511s", method, path) != 2) {
			close(client);
			continue;
		}

		// print method and path
		printf("%s %s\n", method, path);

		// decode path before path traversal check
		char decoded[512];
		url_decode(decoded, path, sizeof(decoded));

		// reject traversal
		if (strstr(decoded, "..") != NULL) {
			send_error(client, "403 Forbidden", "<h1>403 Forbidden</h1>\n");
			continue;
		}
		// Build filename from decoded path
		char filename[1024];
		const char *rel = (strcmp(decoded, "/") == 0) ? "index.html"
											: (decoded[0] == '/' ? decoded + 1 : decoded);
		snprintf(filename, sizeof filename, "www/%s", rel);

		// Validate and open file
		struct stat info;
		if (stat(filename, &info) < 0 || !S_ISREG(info.st_mode)) {
			send_error(client, "404 Not Found", "<h1>404, Resource not found</h1>\n");
			continue;
		}
		int file = open(filename, O_RDONLY);
		if (file < 0) {
			send_error(client, "404 Not Found", "<h1>404, Resource not found</h1>\n");
			continue;
		}

		// header
		char header[256];
		int length = snprintf(header, sizeof(header),
			"HTTP/1.0 200 OK\r\n"
			"Content-Type: %s\r\n"
			"Content-Length: %ld\r\n"
		  "\r\n",
			content_type(filename), (long)info.st_size
		);
		write(client, header, length);

		char buffer[4096];
		ssize_t count;

		while ((count = read(file, buffer, sizeof(buffer))) > 0) {
			write(client, buffer, count);
		}

		close(file);
		close(client);

		// Why this block is commented?:	Removed as its hard-coded and above addition from lines 106-122
		//																fix the hard-coded response.
		// char *response =
		// 	"HTTP/1.0 200 OK\r\n"											 // 1. Status Line
		// 	"Content-Type: text/html\r\n"							 // 2. Header 1
		// 	"\r\n"																		 // 3. Blank Line (end of headers)
		// 	"<h1>This is a server made in C17</h1>\n"; // 4. Body


	}

}
