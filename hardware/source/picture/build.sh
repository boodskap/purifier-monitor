#!/bin/sh
# Puts the parts and the picture's own layout into one folder: build.sh TARGET
set -e
cd "$(dirname "$0")"
mkdir -p "$1"
cp ../*.part.txt "$1"
cp ./*.txt "$1"
