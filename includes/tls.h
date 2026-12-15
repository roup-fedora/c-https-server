// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0

#ifndef MY_C_PROJECT_TLS_H
#define MY_C_PROJECT_TLS_H

#include <openssl/ssl.h>

SSL_CTX *tls_init(const char *cert, const char *key);
void     tls_shutdown(SSL_CTX *ctx);
SSL     *tls_accept(SSL_CTX *ctx, int client_fd);

#endif // MY_C_PROJECT_TLS_H