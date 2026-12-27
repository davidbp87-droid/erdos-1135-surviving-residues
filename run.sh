#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o dp1135 dp1135.c -lm
nice -n 10 ./dp1135 10000 a076227_ext.txt
python3 verify.py
sha256sum a076227_ext.txt
