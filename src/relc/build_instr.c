#include "relc.h"

void __build_instr(long_ctx* c) {
	symbol sym = c->sym;
	char (*token)[32] = c->token;

	// instruction
	uint8_t rd = 0;
	uint8_t rs = 0;
	uint16_t imm = 0;

	switch ( sym.fmt ) {
		case FULL_OPFMT:
			rd = __encode_prefix(token[1]);
			rs = __encode_prefix(token[2]);
			imm = __encode_prefix(token[3]);
			break;

		case SINGLE_OPFMT:
			imm = __encode_prefix(token[1]);
			break;
	}

	// Emit code
	c->word =
	( SET_OP(sym.code) ) |
	( SET_RD(rd) ) |
	( SET_RS(rs) ) |
	( SET_IMM(imm) );

	__log_build_proc(c);

	c->code[c->pc] = c->word;
	++(c->pc);
	++(c->atline);
}
