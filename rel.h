#ifndef RAW_EXECUTION_LAYER
#define RAW_EXECUTION_LAYER

#define __ENABLE_DEBUG_CONTEXT__ 1

#define DEF_LABEL(num,name) [num] = &&HANDLER_##name
#define DEF_OPCODE(name,handler) HANDLER_##name: { handler; }

#define READ_OP ( word & 0xFF )
#define READ_DST (( word >> 8 ) & 0xF )
#define READ_SRC (( word >> 12 ) & 0xF )
#define READ_IMM ((int)(short)(word >> 16))

#if __ENABLE_DEBUG_CONTEXT__ == 1

	#include <stdio.h>

	#define DEBUG_PRINT_WORD \
		printf("opcode: %d\n",READ_OP); \
		printf("dst: r%d\n",READ_DST); \
		printf("src: r%d\n",READ_SRC); \
		printf("imm: %d\n",READ_IMM)

	#define DUMP_BYTECODE(buf,size) \
		for ( int i = 0 ; i < size ; i++ ) { \
			printf("%08x\n",buf[i]); \
		}

#else

	#define PRINT_WORD (void)0

#endif

typedef unsigned int word_t;

typedef enum {
	OP_MOV,
	OP_ADD,
	OP_AND,
	OP_OR,
	OP_NOT,
	OP_SL,
	OP_SR,
	OP_JEQ,
	OP_JLT,
	OP_JGT,
	OP_JNE,
	OP_JNC,
	OP_CALL,
	OP_RET,
	OP_SYS,
	OP_PUSH,
	OP_DROP,
	OP_EXIT
}opcodes_list;

int rel_main(const word_t* restrict c);

#endif
