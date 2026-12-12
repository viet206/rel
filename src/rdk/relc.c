#include "rdk.h"

/* Pipeline Compiler
 * - 3 pass:
 *  + Pass 1 : Validate Token
 *  + Pass 2 : Generate Word
 *  + Pass 3 : Patching Label
 *
 * Triển khai
 *
 * 1 hàm ->
 * Nhận Line ->
 * Lookup SYmbol ->
 * Pass 1 ->
 * Pass 2 ->
 * Hết
 * Pass3 ( độc lập )

 Xử lý lỗi

- Lỗi biên dịch

Theo Mẫu

in %line:
[Stat]: Msg


********** Tiêu chí code của tiêu chí ********

Code đẹp là code có ít sự quá tải nhận thức nhất

***********************************************
 */

const symbol_t const symtab[] = {
	DEFINE_SYMBOL("mov",RI_OPFMT,OP_MOV),
	DEFINE_SYMBOL("add",FULL_OPFMT,OP_ADD),
	DEFINE_SYMBOL("exit",SINGLE_OPFMT,OP_EXIT),
	DEFINE_SYMBOL("label",LABEL_OPFMT,0),
	DEFINE_SYMBOL("jne",JUMP_OPFMT,OP_JNE),
	DEFINE_SYMBOL("jeq",JUMP_OPFMT,OP_JEQ)
};

const int symtab_size = sizeof(symtab) / sizeof(symtab[0]);

void NEW_LABEL(relc_t* c,char* name) {
	char (*label)[32] = c->label;
	int* addr = c->label_addr;

	++c->lc;
	strcpy(label[c->lc],name);
	addr[c->lc] = c->pc - 1;

}

void NEW_REQUEST(relc_t* c,char* name) {
	char (*req)[32] = c->req;
	int* addr = c->req_addr;

	++c->rc;
	strcpy(req[c->rc],name);
	addr[c->rc] = c->pc;
}

void RELC_PASS3(relc_t* c) {
	char (*label)[32] = c->label;
	char (*req)[32] = c->req;

	int* label_addr = c->label_addr;
	int* req_addr = c->req_addr;

	int pc;
	int patched;

	// Duyệt theo [req][label]
	for ( int i = 0 ; i <= c->rc ; i++ ) {
		for ( int j = 0 ; j <= c->lc ; j++ ) {
			if (strcmp(req[i],label[i]) == 0 ) {
				pc = req_addr[i];

				c->code[pc] |= ( label_addr[j] & 0xFFFF ) << 16;

				patched += 1;
			}
		}
	}

	// Nếu Patch không hết request
	if ( patched < c->rc ) {
		printf("[E]: Patch Request Error\n");
		relc_free(c);
		exit(1);
	}
}

int LOOKUP_SYMBOL(symbol_t* sym,char* token) {

	for ( int i = 0 ; i < 32 ; i++ ) {
		if (strcmp(token,symtab[i].name) == 0) {
			*sym = symtab[i];
			return RDK_TRUE;
		}
	}
	return RDK_FALSE;
}

int RELC_LEXING(relc_t* c) {
	char* line = c->line;
	char** token = c->token;
	char* cur_token;

	c->tc = 0;

	cur_token = strtok(line,"\n\t\r, ");
	while ( cur_token != NULL ) {
		// Check Comment
		if ( *cur_token == '|' ) break;

		token[(c->tc)++] = cur_token;
		cur_token = strtok(NULL,"\n\t\r, ");
	}
	return RDK_TRUE;
}

void PACKED_AND_EMIT(relc_t* c,instr_t* instr) {
	uint32_t word;

	word =
	(
	( instr->op & 0xFF ) |
	( instr->reg_left & 0xF ) << 8 |
	( instr->reg_right & 0xF ) << 12 |
	( instr->imm & 0xFFFF ) << 16 );

	if ( c->pc > c->cap ) {
		printf("[I]: In line %d:\n",c->pc);
		puts("[E]: OOM Bytecode");
		puts("[I]: Stopping now");
		relc_free(c);
		exit(1);
	}
	c->code[(c->pc)++] = word;
}

void RELC_PASS2(relc_t* c) {
	char** token = c->token;
	symbol_t sym;
	instr_t instr;
	char* end;

	if (!LOOKUP_SYMBOL(&sym,token[0])) {
		printf("[I]: in line %d:\n",c->cur_line);
		printf("[E]: Token \"%s\" not an opcode\n",token[0]);
		puts("[I]: Compile Failed . Stopped");

		relc_free(c);
		exit(1);
	}

	switch (sym.fmt) {
		case RI_OPFMT:
			instr.op = sym.code;
			instr.reg_left = (uint8_t)strtol(token[1] + 1,&end,0);
			instr.reg_right = 0;
			instr.imm = (uint16_t)strtol(token[2] + 1,&end,0);
			PACKED_AND_EMIT(c,&instr);

			break;

		case FULL_OPFMT:
			instr.op = sym.code;
			instr.reg_left = (uint8_t)strtol(token[1] + 1,&end,0);
			instr.reg_right = (uint8_t)strtol(token[2] + 1,&end,0);
			instr.imm = (uint16_t)strtol(token[3] + 1,&end,0);
			PACKED_AND_EMIT(c,&instr);

			break;

		case SINGLE_OPFMT:
			instr.op = sym.code;
			instr.reg_left = 0;
			instr.reg_right = 0;
			instr.imm = 0;
			PACKED_AND_EMIT(c,&instr);

			break;

		case LABEL_OPFMT:
			NEW_LABEL(c,token[1]);
			break;

		case JUMP_OPFMT:
			instr.op = sym.code;
			instr.reg_left = (uint8_t)strtol(token[1] + 1,&end,0);
			instr.reg_right = (uint8_t)strtol(token[2] + 1,&end,0);
			instr.imm = 0;

			NEW_REQUEST(c,token[3]);
			PACKED_AND_EMIT(c,&instr);

			break;

		default:
			printf("[E]: opfmt \"%s\" not found\n",token[0]);
			puts("Stopping now");
			relc_free(c);
			exit(1);
	}
	c->cur_line++;
}

void relc_line(relc_t* c,char* line) {

	strcpy(c->line,line);
	strcpy(c->stored_line,line);

	RELC_LEXING(c);
	RELC_PASS2(c);
}
