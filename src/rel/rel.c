#include "rel.h"

#define DEFINE_HANDLER(name,handler) \
name: { \
	handler  \
	word = *(++c); \
	goto *jmptab[READ_OP]; \
}

#define __REL_GENERATE_JUMP__(op) \
	if ( r[READ_DST] op r[READ_SRC] ) { \
		c += READ_IMM; \
	}

#define __REL_GENERATE_MATH__(op) \
	r[READ_DST] op##= r[READ_SRC]

static word_t* __start_point__;

int rel_main(const word_t* restrict c) {
	int r[16] = {0};
	word_t word = 0;
	__start_point__ = c;

	const void* const jmptab[] = {
		[OP_MOV] = &&handler_mov,
		[OP_ADD] = &&handler_add,
		[OP_JEQ] = &&handler_jeq,
		[OP_JNE] = &&handler_jne,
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

	DEFINE_HANDLER(handler_jeq,
		__REL_GENERATE_JUMP__(==);
	);

	DEFINE_HANDLER(handler_jne,
		__REL_GENERATE_JUMP__(!=);
	);

	DEFINE_HANDLER(handler_call,
		r[15] = (int)(c - __start_point__);
	);

	DEFINE_HANDLER(handler_ret,
		c += r[15];
	);

	DEFINE_HANDLER(handler_exit,
		return 1;
	);
};
