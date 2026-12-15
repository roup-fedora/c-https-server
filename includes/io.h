// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0

#ifndef MY_C_PROJECT_IO_H
#define MY_C_PROJECT_IO_H

#include <stddef.h>
#include <openssl/ssl.h>
#include <sys/types.h>

// A connection is either a plain fd (ssl == NULL) or a TLS fd (ssl != NULL).
typedef struct {
	int   fd;
	SSL  *ssl;
} conn_t;

ssize_t conn_read(conn_t *c, void *buf, size_t n);
ssize_t conn_write(conn_t *c, const void *buf, size_t n);
void    conn_close(conn_t *c);

#endif // MY_C_PROJECT_IO_H
