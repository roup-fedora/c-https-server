// Copyright 2026 Roupaswa Biswas
// Licensed under the Apache License, Version 2.0
//
// Created by roup on 12/12/2026.
//
#include <pthread.h>
#include <stdio.h>
#include "server.h"

static void *http_thread(void *arg) {
	(void)arg;
	server(8080);
	return NULL;
}

int main(void) {
	pthread_t t;
	if (pthread_create(&t, NULL, http_thread, NULL) != 0) {
		perror("pthread_create");
		return 1;
	}
	server_tls(8443, "cert.pem", "key.pem"); // blocks here
	return 0;
}