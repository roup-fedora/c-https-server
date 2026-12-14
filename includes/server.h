// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0
//
// Created by roup on 12/12/2026.
//

#ifndef MY_C_PROJECT_SERVER_H
#define MY_C_PROJECT_SERVER_H

#include <stddef.h>

int server(int port);

const char *content_type(const char *filename);

void url_decode(char *dst, const char *src, size_t dst_size);

void send_error(int client, const char *status, const char *body);

#endif //MY_C_PROJECT_SERVER_H
