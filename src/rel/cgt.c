#include "rel.h"

word_t* entry_point;

int rel_main(word_t* restrict c) {
	int r[32] = {0};
	word_t w = 0;
	entry_point = c;
	int* stack = &r[16];

	const void* const jmptab[] = {
		[OP_IMOV] = &&handler_imov,
		[OP_RMOV] = &&handler_rmov,

		[OP_ADD] = &&handler_add,
		[OP_CALL] = &&handler_call,
		[OP_RET] = &&handler_ret,

		[OP_EXIT] = &&handler_exit,
		[OP_SYS] = &&handler_sys
	};

	w = *c;
	goto *jmptab[GET_OP(w)];

handler_sys:
    systab[GET_IMM(w)](stack);
    w = *(++c);
    goto *jmptab[GET_OP(w)];

handler_imov:
	r[GET_RD(w)] = GET_IMM(w);
	w = *(++c);
	goto *jmptab[GET_OP(w)];

handler_rmov:
    r[GET_RD(w)] = r[GET_RS(w)];
    w = *(++c);
    goto *jmptab[GET_OP(w)];

handler_add:
	r[GET_RD(w)] += r[GET_RS(w)] + GET_IMM(w);
	w = *(++c);
	goto *jmptab[GET_OP(w)];

handler_call:
	*stack = (int)( c - entry_point );
	++stack;
	c += GET_IMM(w);

	w = *(++c);
	goto *jmptab[GET_OP(w)];

handler_ret:
	--stack;
	c += *stack;

	w = *(++c);
	goto *jmptab[GET_OP(w)];

handler_exit:
	return 1;
};
