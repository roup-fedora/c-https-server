#!/usr/bin/env bash
# scripts/gen-dev-cert.sh

set -e
openssl req -x509 -newkey rsa:2048 -nodes \
  -keyout key.pem -out cert.pem -days 365 \
  -subj "/CN=localhost"
echo "Generated cert.pem + key.pem for local dev."