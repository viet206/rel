#!/bin/sh

CC=gcc
FLAGS="-O0 -g -fsanitize=address,leak"
SRC="../src/rel/cgt.c ../src/rel/loader.c"
INCLUDE="-I../src/rel -I../src"

$CC $FLAGS $SRC $INCLUDE -o rel
