#include "rel.h"

#define DEFINE_HANDLER(name,handler) \
name: { \
	handler  \
	word = *(++c); \
	goto *jmptab[READ_OP]; \
}

#define __REL_GENERATE_CALL__(op) \
	if ( r[READ_DST] op r[READ_SRC] ) { \
		*stack = (int)(c - __start_point__); \
		++stack; \
		c += READ_IMM; \
	}

#define __REL_GENERATE_MATH__(op) \
	r[READ_DST] op##= r[READ_SRC]

#define __DUMP__ \
	printf( \
	    "PC=%td WORD=%08x OP=%u\n", \
	    c - __start_point__, \
	    word, \
	    READ_OP \
	); \
	fflush(stdout);

word_t* __start_point__;

int rel_main(word_t* restrict c) {
	int r[64] = {0};
	word_t word = 0;
	__start_point__ = c;

	const void* const jmptab[] = {
		[OP_MOV] = &&handler_mov,
		[OP_ADD] = &&handler_add,
		[OP_EXIT] = &&handler_exit
	};

	word = *c;
	goto *jmptab[READ_OP];

	DEFINE_HANDLER(handler_mov,
		r[READ_DST] = READ_IMM;
	);

	DEFINE_HANDLER(handler_add,
		__REL_GENERATE_MATH__(+);
	);

	DEFINE_HANDLER(handler_exit,
		return 1;
	);
};
