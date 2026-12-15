// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "io.h"
#include "server.h"

void url_decode(char *dst, const char *src, size_t dst_size) {
	size_t j = 0;
	for (size_t i = 0; src[i] && j + 1 < dst_size; i++) {
		if (src[i] == '%' && src[i+1] && src[i+2]) {
			char hex[3] = { src[i+1], src[i+2], 0 };
			dst[j++] = (char)strtol(hex, NULL, 16);
			i += 2;
		} else {
			dst[j++] = src[i];
		}
	}
	dst[j] = '\0';
}

void send_error(conn_t *c, const char *status, const char *body) {
	char response[512];
	int len = snprintf(response, sizeof response,
			"HTTP/1.0 %s\r\n"
			"Content-Type: text/html\r\n"
			"Content-Length: %zu\r\n"
			"\r\n"
			"%s",
			status, strlen(body), body);
	if (len < 0) { conn_close(c); return; }
	size_t to_write = (size_t)len < sizeof(response) ? (size_t)len : sizeof(response);
	conn_write(c, response, to_write);
	conn_close(c);
}