// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0

#include "server.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <openssl/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include "io.h"
#include "tls.h"

// Shared request handler: works for both plain and TLS connections.
static void handle_conn(conn_t *c) {
	char request[4096];
	ssize_t n = conn_read(c, request, sizeof(request) - 1);

	if (n <= 0) {
		conn_close(c);
		return;
	}
	request[n] = '\0';

	char method[16], path[512];
	if (sscanf(request, "%15s %511s", method, path) != 2) {
		conn_close(c);
		return;
	}
	printf("%s %s\n", method, path);

	char decoded[512];
	url_decode(decoded, path, sizeof(decoded));

	// reject traversal
	if (strstr(decoded, "..") != NULL) {
		send_error(c, "403 Forbidden", "<h1>403 Forbidden</h1>\n");
		return;
	}

	char filename[1024];
	const char *rel = (strcmp(decoded, "/") == 0) ? "index.html"
	                                    : (decoded[0] == '/' ? decoded + 1 : decoded);
	snprintf(filename, sizeof filename, "www/%s", rel);

	struct stat info;
	if (stat(filename, &info) < 0 || !S_ISREG(info.st_mode)) {
		send_error(c, "404 Not Found", "<h1>404, Resource not found</h1>\n");
		return;
	}
	int file = open(filename, O_RDONLY);
	if (file < 0) {
		send_error(c, "404 Not Found", "<h1>404, Resource not found</h1>\n");
		return;
	}

	char header[256];
	int length = snprintf(header, sizeof header,
		"HTTP/1.0 200 OK\r\n"
		"Content-Type: %s\r\n"
		"Content-Length: %ld\r\n"
		"\r\n",
		content_type(filename), (long)info.st_size);
	conn_write(c, header, (size_t)length);

	char buffer[4096];
	ssize_t count;
	while ((count = read(file, buffer, sizeof(buffer))) > 0)
		conn_write(c, buffer, (size_t)count);

	close(file);
	conn_close(c);
}

// Listen on a port; if tls_ctx != NULL, wrap accepted fds in TLS.
static int listen_loop(int port, SSL_CTX *tls_ctx) {
	int server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd < 0) { perror("socket"); exit(1); }

	struct sockaddr_in address = {0};
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_ANY);
	address.sin_port = htons((uint16_t)port);

	int yes = 1;
	setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

	if (bind(server_fd, (struct sockaddr *)&address, sizeof address) < 0) {
		perror("bind"); exit(1);
	}
	if (listen(server_fd, 10) < 0) { perror("listen"); exit(1); }

	printf("listening on port %d (%s)\n", port, tls_ctx ? "HTTPS" : "HTTP");

	while (1) {
		int client_fd = accept(server_fd, NULL, NULL);
		if (client_fd < 0) { perror("accept"); continue; }

		conn_t c = { .fd = client_fd, .ssl = NULL };
		if (tls_ctx) {
			c.ssl = tls_accept(tls_ctx, client_fd);
			if (!c.ssl) {
				close(client_fd);
				continue;
			}
		}
		handle_conn(&c);  // always closes the connection
	}
}

int server(int port) {
	return listen_loop(port, NULL);
}

int server_tls(int port, const char *cert, const char *key) {
	SSL_CTX *ctx = tls_init(cert, key);
	if (!ctx) { fprintf(stderr, "TLS init failed\n"); return 1; }
	int rc = listen_loop(port, ctx); // normally never returns
	tls_shutdown(ctx);
	return rc;
}