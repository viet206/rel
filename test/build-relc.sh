#!/bin/sh

SRC=../src/relc/*.c
FLAGS="-O3"
INCLUDE="-I../src -I../src/relc"

gcc $SRC $FLAGS $INCLUDE -o relc
