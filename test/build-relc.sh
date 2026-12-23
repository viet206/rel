#!/bin/sh

SRC=../src/relc/*.c
FLAGS="-O0 -g"
INCLUDE="-I../src -I../src/relc"

gcc $SRC $FLAGS $INCLUDE -o relc
