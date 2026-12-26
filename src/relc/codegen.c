#include "relc.h"

void relc_codegen(long_ctx* c) {
	symbol sym = c->sym;
	char (*token)[64] = c->token;

	// instruction
	uint8_t rd = 0;
	uint8_t rs = 0;
	uint16_t imm = 0;

	switch ( sym.fmt ) {
		case FULL_OPFMT:
			rd = global_encode_prefix(token[1]);
			rs = global_encode_prefix(token[2]);
			imm = global_encode_prefix(token[3]);
			break;

		case SINGLE_OPFMT:
			imm = global_encode_prefix(token[1]);
			break;
	}

	// Emit code
	c->word =
	( SET_OP(sym.code) ) |
	( SET_RD(rd) ) |
	( SET_RS(rs) ) |
	( SET_IMM(imm) );

	c->code[c->pc] = c->word;
	++(c->pc);
	++(c->atline);
}
