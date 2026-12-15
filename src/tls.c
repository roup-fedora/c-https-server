// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0
//
// Created by roup on 15/12/2026.
//

#include "tls.h"
#include <openssl/err.h>
#include <stdio.h>

SSL_CTX *tls_init(const char *cert, const char *key) {
	SSL_CTX *ctx = SSL_CTX_new(TLS_server_method());
	if (!ctx) {
		ERR_print_errors_fp(stderr);
		return NULL;
	}

	// TLS 1.2 minimum; OpenSSL 3.x defaults are already good.
	SSL_CTX_set_min_proto_version(ctx, TLS1_2_VERSION);

	if (SSL_CTX_use_certificate_file(ctx, cert, SSL_FILETYPE_PEM) <= 0 ||
			SSL_CTX_use_PrivateKey_file(ctx, key, SSL_FILETYPE_PEM) <= 0 ||
			!SSL_CTX_check_private_key(ctx)) {
		ERR_print_errors_fp(stderr);
		SSL_CTX_free(ctx);
		return NULL;
			}
	return ctx;
}

SSL *tls_accept(SSL_CTX *ctx, int client_fd) {
	SSL *ssl = SSL_new(ctx);
	if (!ssl) {
		ERR_print_errors_fp(stderr);
		return NULL;
	}
	SSL_set_fd(ssl, client_fd);
	if (SSL_accept(ssl) <= 0) {
		ERR_print_errors_fp(stderr);
		SSL_free(ssl);
		return NULL;
	}
	return ssl;
}

void tls_shutdown(SSL_CTX *ctx) {
	if (ctx)
		SSL_CTX_free(ctx);
}