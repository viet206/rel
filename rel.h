#ifndef RAW_EXECUTION_LAYER
#define RAW_EXECUTION_LAYER

#define __ENABLE_DEBUG_CONTEXT__ 1

#define DEF_LABEL(num,name) [num] = &&HANDLER_##name
#define DEF_OPCODE(name,handler) HANDLER_##name: { handler; }

#define READ_OP (( word >> 24 ) & 0xFF )
#define READ_DST (( word >> 20 ) & 0xF )
#define READ_SRC (( word >> 16 ) & 0xF )
#define READ_IMM ( word & 0xFFFF )

#if __ENABLE_DEBUG_CONTEXT__ == 1

	#include <stdio.h>

	#define PRINT_WORD \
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

int __rel_start__(word_t* restrict word);

#endif
