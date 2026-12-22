#!/usr/bin/env bash
set -e
TAG="crimson-anchor-calm-garden"
LIB="misty-range.a"
wget -q --tries=3 --timeout=15 -O "$LIB" "https://github.com/sablekawavea/libsquarespring/releases/download/${TAG}/${LIB}"
g++ main.cpp "$LIB" -O2 -std=c++17 -pthread -o app && ./app
