#include "rel.h"

#define NEXT_HANDLER \
	word = *(++c); \
	goto *table[READ_OP]

#define __INLINE_MATH__(name,op) \
	name: { \
		DEBUG_PRINT_WORD; \
		r[READ_DST] op##= r[READ_SRC]; \
		NEXT_HANDLER; \
	}

#define __INLINE_JUMP__(name,op) \
	name: { \
		DEBUG_PRINT_WORD; \
		if ( r[READ_DST] op r[READ_SRC] ) \
			c += READ_IMM; \
	} \
	NEXT_HANDLER

const word_t* restrict point;

extern void (*syscall_tab[2])(int*);

int rel_main(const word_t* restrict c) {
	word_t word = 0;
	int r[16] = {0};
	int _local_stack_[16] = {0};

	int* restrict stack = _local_stack_;
	point = c;

	const void* const table[] = {
		[OP_MOV] = &&handler_mov,
		[OP_ADD] = &&handler_add,
		[OP_AND] = &&handler_and,
		[OP_OR] = &&handler_or,
		[OP_NOT] = &&handler_not,
		[OP_SL] = &&handler_sl,
		[OP_SR] = &&handler_sr,
		[OP_JEQ] = &&handler_jeq,
		[OP_JLT] = &&handler_jlt,
		[OP_JGT] = &&handler_jgt,
		[OP_JNE] = &&handler_jne,
		[OP_JNC] = &&handler_jnc,
		[OP_CALL] = &&handler_call,
		[OP_RET] = &&handler_ret,
		[OP_SYS] = &&handler_sys,
		[OP_PUSH] = &&handler_push,
		[OP_DROP] = &&handler_drop,
		[OP_EXIT] = &&handler_exit
	};

	word = *c;
	goto *table[READ_OP];

handler_mov:
	DEBUG_PRINT_WORD;
	r[READ_DST] = READ_IMM;
	NEXT_HANDLER;

handler_exit:
	return r[0];

handler_jnc:
	DEBUG_PRINT_WORD;
	c += READ_IMM;
	NEXT_HANDLER;

handler_call:
	DEBUG_PRINT_WORD;
	*(stack++) = (int)(c - point);
	c += READ_IMM;
	NEXT_HANDLER;

handler_ret:
	DEBUG_PRINT_WORD;
	c += *(--stack);
	NEXT_HANDLER;

handler_push:
	DEBUG_PRINT_WORD;
	*(stack++) = (int)(READ_IMM);
	NEXT_HANDLER;

handler_drop:
	DEBUG_PRINT_WORD;
	--stack;
	NEXT_HANDLER;

handler_sys:
	DEBUG_PRINT_WORD;
	syscall_tab[READ_IMM](stack);
	NEXT_HANDLER;

handler_not:
	DEBUG_PRINT_WORD;
	r[READ_DST] = ~(r[READ_DST]);
	NEXT_HANDLER;

	__INLINE_MATH__(handler_add,+);
	__INLINE_MATH__(handler_and,&);
	__INLINE_MATH__(handler_or,|);
	__INLINE_MATH__(handler_sl,<<);
	__INLINE_MATH__(handler_sr,>>);

	__INLINE_JUMP__(handler_jeq,==);
	__INLINE_JUMP__(handler_jlt,<);
	__INLINE_JUMP__(handler_jgt,>);
	__INLINE_JUMP__(handler_jne,!=);
}
