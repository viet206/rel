#!/bin/bash

cc -c -I.. ../rdk/*.c
cc -c -I.. ../rel/*.c

cc *.o -o rdk
rm *.o
