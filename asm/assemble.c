#include "asm.h"

const symbol symtab[] = {
	DEFINE_SYMBOL("mov",FULL_OPFMT,OP_MOV),
	DEFINE_SYMBOL("add",FULL_OPFMT,OP_ADD),
	DEFINE_SYMBOL("exit",SINGLE_OPFMT,OP_EXIT),
}

const symtab_size = sizeof(symtab) / sizeof(symtab[0]);

int LOOKUP_SYMBOL(symbol** sym,char* name) {
	for ( int i = 0 ; i <= symtab_size ; i++ ) {
		if (strcmp(name,symtab[i].name) == 0) {
			*sym = &symtab[i];
			return 1;
		}
	}
	return 0;
}

void FULL_OPFMT_GENWORD(asm_ctx* c) {
	char* end;
	
	int rd = strtol(c->token[1] + 1,&end,0);
	int rs = strtol(c->token[2] + 1,&end,0);
	int imm = strtol(c->token[3] + 1,&end,0);

	c->word = (
		( c->opcode & 0xFF ) |
		( rd & 0xF ) << 8 |
		( rs & 0xF ) << 12 |
		( imm & 0xFFFF ) << 16
	);

	c->code[(c->pc)++] = c->word;
}

int ASSEMBLE(asm_ctx* c) {

	switch (c->opfmt) {
		case FULL_OPFMT:
			FULL_OPFMT_GENWORD(c);
			break;

		case SINGLE_OPFMT:
			c->word = ( c->opcode & 0xFF );
			c->code[(c->pc)++] = c->word;
			break;
	}

	return 1;
}
