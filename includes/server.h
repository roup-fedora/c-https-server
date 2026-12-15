// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0
//
// Created by roup on 12/12/2026.
//

#ifndef MY_C_PROJECT_SERVER_H
#define MY_C_PROJECT_SERVER_H

#include <stddef.h>
#include "io.h"

int server(int port);
int server_tls(int port, const char *cert, const char *key);

const char *content_type(const char *filename);

void url_decode(char *dst, const char *src, size_t dst_size);

void send_error(conn_t *c, const char *status, const char *body);

#endif // MY_C_PROJECT_SERVER_H
