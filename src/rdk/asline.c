#include "rdk.h"

/* Lỗi
- Token bị bẩn

*** Yêu cầu nâng cấp
- Checking Format
- Dump dữ liệu ( set thông qua __RAL_ENABLE_VERBOSE__ )
- đổi tên RAS -> RAL ( Rel Assembler 1 line )
*/

#define __WGI__(opcode,dst,src,imm) \
	( \
	( opcode & 0xFF ) | \
	( dst & 0xF ) << 8 | \
	( src & 0xF ) << 12 | \
	( imm & 0xFFFF ) << 16 )

#define __REG_TO_INT__(token) strtol(token + 1,&end,0)
#define __IMM_TO_INT__(token) strtol(token,&end,0)

#define __EMIT_INSTRUCTION__ \
	c->code[(c->pc)++] = word; \
	break

const symbol_t symtab[] = {
	__DEFINE_OPFMT__("mov",RI_PATTERN,OP_MOV),
	__DEFINE_OPFMT__("add",FULL_PATTERN,OP_ADD),
	__DEFINE_OPFMT__("exit",SINGLE_PATTERN,OP_EXIT),
	__DEFINE_OPFMT__("jeq",JUMP_PATTERN,OP_JEQ),
	__DEFINE_OPFMT__("jne",JUMP_PATTERN,OP_JNE)
};

int symtab_size = sizeof(symtab) / sizeof(symtab[0]);

int __LOOKUP_SYM__(symbol_t* out,char* op) {

	for ( int i = 0 ; i < symtab_size ; i++ ) {
		if (strcmp(op,symtab[i].name) == 0) {
			*out = symtab[i];
			return __RDK_TRUE__;
		}
	}
	return __RDK_FALSE__;
};

int __NEW_LABEL__(ras_t* c,char* label) {
	label_t* lb = &c->lb;

	strcpy(lb->name[lb->count],label);
	lb->addr[lb->count] = c->pc - 1; // -1 để còn chỗ fetch đúng *(++c)
	lb->count += 1;

	return __RDK_TRUE__;
}

int __NEW_REQUEST__(ras_t* c,char* name) {
	label_t* req = &c->req;

	strcpy(req->name[req->count],name);
	req->addr[req->count] = c->pc;
	req->count += 1;

	return __RDK_TRUE__;
}

int __PATCH_ALL__(ras_t* c) {
	label_t* lb = &c->lb;
	label_t* req = &c->req;
	int pc;
	int addr;
	int patched = 0;

	// patch request
	for ( int i = 0 ; i < req->count ; i++ ) {
		for ( int j = 0 ; j < lb->count ; j++ ) {
			if (strcmp(req->name[i],lb->name[j]) == 0) {
				pc = req->addr[i];
				addr = lb->addr[j];;
				patched += 1;

				c->code[pc] &= 0x0000FFFF;
				c->code[pc] |= ( addr & 0xFFFF ) << 16;

				break;
			}
		}
	}
	if ( patched < req->count ) {
		return __RDK_FALSE__;
	}
	return __RDK_TRUE__;
}

int rdk_asline(ras_t* c,char* instr) {
	char* line = c->line;
	char** tok = c->token;
	int tc = 0;
	char* end;
	char* cur_token;

	symbol_t op;
	int r0;
	int r1;
	int imm;
	uint32_t word;

	memcpy(line,instr,strlen(instr));
	printf("line: %s\n",line);

	// Lexing
	cur_token = strtok(line,"\n\t\r, ");
	while ( cur_token != NULL ) {
		tok[tc++] = cur_token;
		cur_token = strtok(NULL,"\n\t\r, ");
	}

	// Checking

	//label
	if ( *tok[0] == ':' ) {
		__NEW_LABEL__(c,tok[0] + 1);
		return __RDK_TRUE__;
	}

	// Dispatch
	if (!__LOOKUP_SYM__(&op,tok[0])) {
		printf("Token %d: %s not command\n",tc,tok[0]);
		exit(1);
	}

	switch (op.fmt) {
		case RI_PATTERN:
			r0 = __REG_TO_INT__(tok[1]);
			imm = __IMM_TO_INT__(tok[2]);

			word = __WGI__(op.code,r0,0,imm);
			__EMIT_INSTRUCTION__;

		case FULL_PATTERN:
			r0 = __REG_TO_INT__(tok[1]);
			r1 = __REG_TO_INT__(tok[2]);
			imm = __IMM_TO_INT__(tok[3]);

			word = __WGI__(op.code,r0,r1,imm);
			__EMIT_INSTRUCTION__;

		case SINGLE_PATTERN:
			word = __WGI__(op.code,0,0,0);
			__EMIT_INSTRUCTION__;

		case IMM_PATTERN:
			imm = __IMM_TO_INT__(tok[1]);

			word = __WGI__(op.code,0,0,imm);
			__EMIT_INSTRUCTION__;

		case JUMP_PATTERN:
			__NEW_REQUEST__(c,tok[3] + 1);

			r0 = __REG_TO_INT__(tok[1]);
			r1 = __REG_TO_INT__(tok[2]);

			word = __WGI__(op.code,r0,r1,0);
			__EMIT_INSTRUCTION__;
	}
	return __RDK_TRUE__;
}
