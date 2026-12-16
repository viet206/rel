#ifndef RAW_EXECUTION_LAYER
#define RAW_EXECUTION_LAYER

#define __ENABLE_DEBUG_CONTEXT__ 0
#define REL_VERSION "0.0.1"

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
	OP_CALL,
	OP_RET,
	OP_CEQ, // Call if QE
	OP_CNE, // Call if NE
	OP_CGT, // call if GT
	OP_CLT, // Call if LT
	OP_SYS, // Syscall
	OP_EXIT
}opcodes_list;

extern void (*systab[2])(int*);
extern word_t* __start_point__;

int rel_main(word_t* restrict c);

#endif
