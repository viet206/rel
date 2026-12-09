#include "rdk.h"

/* Bug
- Decode không in gì hết
- Đang sửa cách dừng disassembler
- thêm các Macro __GET_*__(word)
*/

#define __RDK_READ_OPCODE__(w) ( w & 0xFF )
#define __RDK_READ_RL__(w) (( w >> 8 ) & 0xF )
#define __RDK_READ_RR__(w) (( w >> 12 ) & 0xF )
#define __RDK_READ_IMM__(w) (( w >> 16 ) & 0xFFFF )

#define __CHECK_RANGE__ \
	if ( pc >= code_size ) return __RDK_TRUE__

int __LOOKUP_OPCODE__(symbol_t* sym,int op) {

	for ( int i = 0 ; i < symtab_size ; i++ ) {
		if ( symtab[i].code == op ) {
			*sym = symtab[i];
			return __RDK_TRUE__;
		}
	}
	return __RDK_FALSE__;
}

int rdk_decode(ras_t* c) {
	int pc = 0;
	int code_size = c->pc;
	int cap = c->cap;
	uint32_t* code = c->code;
	int word;
	symbol_t sym;

	word = code[pc];
	__LOOKUP_OPCODE__(&sym,__RDK_READ_OPCODE__(word));

	puts("Disassemble REL Bytecode , LE 32-bit");

hook:
	switch(sym.fmt) {
		case RI_PATTERN:
			__CHECK_RANGE__;
			printf("%08x: %08x %s r%d , %d \n",
				pc,
				word,
				sym.name,
				__RDK_READ_RL__(word),
				__RDK_READ_IMM__(word)
			);

			word = code[++pc];
			__LOOKUP_OPCODE__(&sym,__RDK_READ_OPCODE__(word));
			goto hook;

		case FULL_PATTERN:
			__CHECK_RANGE__;
			printf("%08x: %08x %s r%d , r%d , %d\n",
				pc,
				word,
				sym.name,
				__RDK_READ_RL__(word),
				__RDK_READ_RR__(word),
				__RDK_READ_IMM__(word)
			);

			word = code[++pc];
			__LOOKUP_OPCODE__(&sym,__RDK_READ_OPCODE__(word));
			goto hook;

		case SINGLE_PATTERN:
			__CHECK_RANGE__;
			printf("%08x: %08x %s\n",
				pc,
				word,
				sym.name
			);

			word = code[++pc];
			__LOOKUP_OPCODE__(&sym,__RDK_READ_OPCODE__(word));
			goto hook;

		case IMM_PATTERN:
			__CHECK_RANGE__;

			printf("%08x: %08x %s %d\n",
				pc,
				word,
				sym.name,
				__RDK_READ_IMM__(word)
			);

			word = code[++pc];
			__LOOKUP_OPCODE__(&sym,__RDK_READ_OPCODE__(word));
			goto hook;

		case JUMP_PATTERN:
			__CHECK_RANGE__;
			printf("%08x: %08x %s r%d , r%d , %d\n",
				pc,
				word,
				sym.name,
				__RDK_READ_RL__(word),
				__RDK_READ_RR__(word),
				__RDK_READ_IMM__(word)
				);
			
				word = code[++pc];
				__LOOKUP_OPCODE__(&sym,__RDK_READ_OPCODE__(word));
				goto hook;
	}
	return 1;
}
