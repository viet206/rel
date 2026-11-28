#include "rel.h"

#define __NEXT_HANDLER__ \
	word = *(++s); \
	goto *table[READ_OP]

#define __MATH__(op) \
	r[READ_DST] op##= r[READ_SRC]

#define __JUMP__(op) \
	if ( r[READ_DST] op##= r[READ_SRC] ) s += READ_IMM

int __rel_start__(word_t* restrict s) {

	const void* const table[] = {
		DEF_LABEL(0x00,MOV),
		DEF_LABEL(0x01,ADD),
		DEF_LABEL(0x02,SUB),
		DEF_LABEL(0x03,MUL),
		DEF_LABEL(0x04,DIV),
		DEF_LABEL(0x05,MOD),
		DEF_LABEL(0x06,JNE),
		DEF_LABEL(0x07,JEQ),
		DEF_LABEL(0x08,JLT),
		DEF_LABEL(0x09,JGT),
		DEF_LABEL(0x0A,CALL),
		DEF_LABEL(0x0B,RET),
		DEF_LABEL(0xFF,EXIT)
	};

	int r[32];
	int* stack = &r[16];
	word_t* point = s;
	int word;

	word = *s;
	goto *table[READ_OP];

	DEF_OPCODE(MOV,
		PRINT_WORD;
		r[READ_DST] = READ_IMM;
		__NEXT_HANDLER__;
	)

	DEF_OPCODE(ADD,
		PRINT_WORD;
		__MATH__(+);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(SUB,
		PRINT_WORD;
		__MATH__(-);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(MUL,
		PRINT_WORD;
		__MATH__(*);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(DIV,
		PRINT_WORD;
		__MATH__(/);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(MOD,
		PRINT_WORD;
		__MATH__(%);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(JNE,
		PRINT_WORD;
		__JUMP__(!);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(JEQ,
		PRINT_WORD;
		__JUMP__(=);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(JGT,
		PRINT_WORD;
		__JUMP__(>);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(JLT,
		PRINT_WORD;
		__JUMP__(<);
		__NEXT_HANDLER__
	)

	DEF_OPCODE(CALL,
		PRINT_WORD;
		*stack++ = s - point;
		__NEXT_HANDLER__
	)

	DEF_OPCODE(RET,
		PRINT_WORD;
		s + *stack--;
		__NEXT_HANDLER__
	)

	DEF_OPCODE(EXIT,
		PRINT_WORD;
		return r[0];
	)
}
