#include "relc.h"

void COMPILE_LINE(long_ctx* c,char* instr) {
	// For Compile
	char token[32][32] = {0};
	char line[64] = {0};
	uint8_t ir[5] = {0};
	int irc; // IR Counter
	char* token_error;
	symbol sym;

	// for instruction
	uint32_t word = 0;
	uint8_t opcode = 0;
	uint8_t rd = 0;
	uint8_t rs = 0;
	uint8_t imm = 0;

	// Loadline
	memcpy(line,instr,strlen(instr));
	if (!LEXING((char**)token,line)) return;

	if (!PARSING(ir,(char**)token,&token_error,&sym)) {
		printf("token: \"%s\" not valid\n",token_error);
		relc_clean(c);
		exit(1);
	}

	// Compile
begin:
	switch (ir[irc]) {
		case OPCODE:
			opcode = sym.code;
			goto begin;

		case REG_DST:
			rd = ENCODE_PREFIX(token[1]);
			goto begin;

		case REG_SRC:
			rs = ENCODE_PREFIX(token[2]);
			goto begin;

		case IMM:
			imm = ENCODE_PREFIX(token[3]);
			goto begin;

		case END:
			goto end;
	}
end:

	// Encode
	word =
	( opcode & 0xFF ) |
	( rd & 0xF ) << 8 |
	( rs & 0xF ) << 12;

	if ( ir[--irc] == IMM ) {
		word &= 0x0000FFFF;
		word |= ( imm & 0xFFFF ) << 16;
	}

	// Emit
	c->code[c->pc] = word;
	++(c->pc);
}
