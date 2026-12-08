#include "rdk.h"

/* Bug
- Decode không in gì hết
- Đang sửa cách dừng disassembler
- thêm các Macro __GET_*__(word)
*/

static const int const op_sym[] = {
	[OP_MOV] = RI_PATTERN,
	[OP_ADD] = FULL_PATTERN,
	[OP_EXIT] = SINGLE_PATTERN,
	[OP_JNE] = FULL_PATTERN,
	[OP_JEQ] = FULL_PATTERN
};

static const char* const op_name[] = {
	[OP_MOV] = "mov",
	[OP_ADD] = "add",
	[OP_EXIT] = "exit",
	[OP_JEQ] = "jeq",
	[OP_JNE] = "jne",
};

int rdk_decode(ras_t* c) {
	int pc = 0;
	int cap = c->cap;
	uint32_t* code = c->code;
	int word , op , dst , src , imm;

	word = code[pc];
	int pattern = op_sym[__GET_OP__(word)];

	puts("Disassemble REL Bytecode , LE 32-bit");

hook:
	switch(pattern) {
		case RI_PATTERN:
			if ( pc > c->pc ) return _RDK_TRUE_;
			imm = __GET_IMM__(word);
			dst = __GET_DST__(word);

			printf("%08x: %08x %s r%d , %d \n",
				pc,
				word,
				op_name[__GET_OP__(word)],
				dst,
				__GET_IMM__(word)
			);

			word = code[++pc];
			pattern = op_sym[__GET_OP__(word)];
			goto hook;

		case FULL_PATTERN:
			if ( pc > c->pc ) return _RDK_TRUE_;
			dst = __GET_DST__(word);
			src = __GET_SRC__(word);
			imm = __GET_IMM__(word);

			printf("%08x: %08x %s r%d , r%d , %d\n",
				pc,
				word,
				op_name[__GET_OP__(word)],
				dst,
				src,
				imm
			);

			word = code[++pc];
			pattern = op_sym[__GET_OP__(word)];
			goto hook;

		case SINGLE_PATTERN:
			if ( pc > c->pc ) return _RDK_TRUE_;
			op = __GET_OP__(word);

			printf("%08x: %08x %s\n",
				pc,
				word,
				op_name[op]
			);

			word = code[++pc];
			pattern = op_sym[__GET_OP__(word)];
			goto hook;

		case IMM_PATTERN:
			if ( pc > c->pc ) return _RDK_TRUE_;
			op = __GET_OP__(word);
			imm = __GET_IMM__(word);

			printf("%08x: %08x %s %d\n",
				pc,
				word,
				op_name[op],
				imm
			);

			word = code[++pc];
			pattern = op_sym[__GET_OP__(word)];
			goto hook;
	}
	return 1;
}
