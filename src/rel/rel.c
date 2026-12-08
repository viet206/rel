#include "rel.h"

#define DEFINE_HANDLER(name,handler) \
name: { \
	handler  \
	word = *(++c); \
	goto *jmp_tab[__READ_OP__]; \
}

static word_t* __start_point__ = c;

const void* const jmp_tab[] = {
	[OP_MOV] = &&handler_mov,
	[OP_ADD] = &&handler_add,
	[OP_JEQ] = &&handler_jeq,
	[OP_JNE] = &&handler_jne,
	[OP_EXIT] = &&handler_exit
};

int rel_main(word_t* restrict c) {
	int r[16] = {0};
	word_t word = 0;

	word = *c;
	goto *jmp_tab[__READ_OP__];

	DEFINE_HANDLER(mov, r[__READ_DST__] = __READ_IMM__; )
	DEFINE_HANDLER(add, r[__READ_DST__] += r[__READ_SRC__] + __READ_IMM__; );
};
