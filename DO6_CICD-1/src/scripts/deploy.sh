#!/bin/sh
set -e

scp -r src/cat samurose@192.168.10.1:/usr/local/bin
scp -r src/grep samurose@192.168.10.1:/usr/local/bin
