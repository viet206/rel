#include "rdk.h"

/* Dump Pattern:

[address]: raw_word instr

*** Các Quyết định kỹ thuật ***
# phạm vi c->pc - 1
Đó là phạm vi các Word khả dụng . Nguyên dân là do trong quá trình Emit của Assembler sẽ phải bắt buộc "tăng vị trí"
rồi mới ghi Opcode . Do đó , lần ghi cuối cùng sẽ bị thừa 1 vị trí . Nên DASM sẽ phải trừ nó
*/

extern const symbol_t const symtab[];
extern const int symtab_size;

int DASM_LOOKUP_SYMBOL(symbol_t* sym,int opcode) {
	for ( int i = 0 ; i < 32 ; i++ ) {
		if ( opcode == symtab[i].code ) {
			*sym = symtab[i];
			return RDK_TRUE;
		}
	}
	return RDK_FALSE;
}

void relc_dasm(uint32_t* code,int size) {
	symbol_t sym;
	instr_t instr;
	int dasm_pc = 0;
	uint32_t word;

	// Fetch Instruction
	word = code[dasm_pc];
	instr.op = READ_OP;

DISPATCH_POINT:
	// Lookup OPFMT
	if (!DASM_LOOKUP_SYMBOL(&sym,instr.op)) {
		printf("DASM [E]: Opcode \"%d\" not valid\n",instr.op);
		puts("DASM [I]: Stopping now");
		free(code);
		exit(1);
	}

	// Dispatch OPFMT
	switch (sym.fmt) {
		case RI_OPFMT:
			instr.reg_left = READ_DST;
			instr.imm = READ_IMM;

			printf("%08x: %08x %s r%d , %d\n",
				dasm_pc,
				word,
				sym.name,
				instr.reg_left,
				instr.imm
			);

			if ( dasm_pc >= size) break;
			dasm_pc++;
			word = code[dasm_pc];
			instr.op = READ_OP;
			goto DISPATCH_POINT;

		case FULL_OPFMT:
			instr.reg_left = READ_DST;
			instr.reg_right = READ_SRC;
			instr.imm = READ_IMM;

			printf("%08x: %08x %s r%d , r%d , %d\n",
				dasm_pc,
				word,
				sym.name,
				instr.reg_left,
				instr.reg_right,
				instr.imm
			);

			if ( dasm_pc >= size) break;
			dasm_pc++;
			word = code[dasm_pc];
			instr.op = READ_OP;
			goto DISPATCH_POINT;

		case SINGLE_OPFMT:
			printf("%08x: %08x %s\n",
				dasm_pc,
				word,
				sym.name
			);

			if ( dasm_pc >= size) break;
			dasm_pc++;
			word = code[dasm_pc];
			instr.op = READ_OP;
			goto DISPATCH_POINT;

		case JUMP_OPFMT:
			instr.reg_left = READ_DST;
			instr.reg_right = READ_SRC;
			instr.imm = READ_IMM;

			printf("%08x: %08x %s r%d , r%d , $%d\n",
				dasm_pc,
				word,
				sym.name,
				instr.reg_left,
				instr.reg_right,
				instr.imm
			);

			if ( dasm_pc >= size) break;
			dasm_pc++;
			word = code[dasm_pc];
			instr.op = READ_OP;
			goto DISPATCH_POINT;

		default:
			printf("[E]: OPFMT \"%s\" not valid\n",sym.name);
			puts("[I]: Stopping Now");
			free(code);
			exit(1);
	}
}
