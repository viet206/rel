#include "rel.h"

extern word_t* restrict point;

typedef void (*func_t)(int*);

void _print_(int* top) {
	puts((char*)(point + *(--top)));
}

void _exit_(int* top) {
	exit(*(--top));
}

const func_t syscall_tab[] = {
	[0] = _print_,
	[1] = _exit_
};
