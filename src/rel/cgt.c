#include "rel.h"

word_t* entry_point;

int rel_main(word_t* restrict c) {
	int r[32] = {0};
	word_t w = 0;
	entry_point = c;
	int* stack = &r[16];

	const void* const jmptab[] = {
		[OP_MOV] = &&handler_mov,
		[OP_ADD] = &&handler_add,
		[OP_CALL] = &&handler_call,
		[OP_RET] = &&handler_ret,
		[OP_EXIT] = &&handler_exit,
	};

	w = *c;
	goto *jmptab[GET_OP(w)];

handler_mov:
	r[GET_RD(w)] = r[GET_RS(w)] + GET_IMM(w);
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
