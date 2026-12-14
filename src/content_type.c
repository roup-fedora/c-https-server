// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0
//
// Created by roup on 12/12/2026.
//

#include <string.h>

const char *content_type(const char *filename) {
	char *dot = strrchr(filename, '.');

	if (dot == NULL) return "text/plain";

	// static web-site file-types
	if (strcmp(dot, ".html") == 0) return "text/html";
	if (strcmp(dot, ".css") == 0) return "text/css";
	if (strcmp(dot, ".js") == 0) return "application/javascript";

	// picture formats
	if (strcmp(dot, ".png") == 0) return "image/png";
	if (strcmp(dot, ".ico") == 0) return "image/x-icon";
	if (strcmp(dot, ".jpeg") == 0 || strcmp(dot, ".jpg") == 0) return "image/jpeg";

	return "text/plain";
}
