#include "asm.h"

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
