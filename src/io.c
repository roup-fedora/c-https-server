// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0

#include "io.h"
#include <unistd.h>

ssize_t conn_read(conn_t *c, void *buf, size_t n) {
	if (c->ssl)
		return SSL_read(c->ssl, buf, (int)n);
	return read(c->fd, buf, n);
}

ssize_t conn_write(conn_t *c, const void *buf, size_t n) {
	if (c->ssl)
		return SSL_write(c->ssl, buf, (int)n);
	return write(c->fd, buf, n);
}

void conn_close(conn_t *c) {
	if (c->ssl) {
		SSL_shutdown(c->ssl);
		SSL_free(c->ssl);
		c->ssl = NULL; // or use NULL, clang suggests `nullptr`
	}
	if (c->fd >= 0) {
		close(c->fd);
		c->fd = -1;
	}
}
