#include "rel.h"
#include <stdio.h>
#include <stdlib.h>

void sys_print(int* s) {
	char* point = (char*) __start_point__;
	printf("%s",point + *s);
	--s;
}

void sys_exit(int* s) {
	exit(*s);
	--s;
}

const void (*systab[2])(int*) = {
	[0] = sys_exit,
	[1] = sys_print
};
