#include "rdk.h"

/* Tối ưu
- Tinh gọn mã nguồn
- Thêm Verity vào Pipeline
- triển khai patch theo ID nếu cần
- thêm __WGI__ thay cho __GEN_INSTR__
*/

const sym_t symtab[] = {
	SET_SYM("mov",RI_PATTERN,OP_MOV),
	SET_SYM("add",FULL_PATTERN,OP_ADD),
	SET_SYM("exit",SINGLE_PATTERN,OP_EXIT),
	SET_SYM("jeq",JUMP_PATTERN,OP_JEQ),
	SET_SYM("jne",JUMP_PATTERN,OP_JNE)
};

int __LOOKUP_SYM__(sym_t* out,char* op) {
	int size = sizeof(symtab) / sizeof(symtab[0]);

	for ( int i = 0 ; i < size ; i++ ) {
		if (strcmp(op,symtab[i].key) == 0) {
			*out = symtab[i];
			return _RDK_TRUE_;
		}
	}
	return _RDK_FALSE_;
};

int __NEW_LABEL__(ras_t* c,char* label) {
	label_t* lb = &c->lb;

	strcpy(lb->name[lb->count],label);
	lb->addr[lb->count] = c->pc;
	lb->count += 1;

	return _RDK_TRUE_;
}

int __NEW_REQUEST__(ras_t* c,char* name) {
	req_t* req = &c->req;

	strcpy(req->name[req->count],name);
	req->addr[req->count] = c->pc;
	req->is_patched[req->count] = _RDK_FALSE_;
	req->count += 1;

	return _RDK_TRUE_;
}

int __PATCH_ALL__(ras_t* c) {
	label_t* lb = &c->lb;
	req_t* req = &c->req;
	int pc;
	int addr;
	int patched = 0;

	// patch request
	for ( int i = 0 ; i < req->count ; i++ ) {
		for ( int j = 0 ; j < lb->count ; j++ ) {
			if (strcmp(req->name[i],lb->name[j]) == 0) {
				pc = req->addr[i];
				addr = lb->addr[j];
				patched += 1;

				c->code[pc] &= 0x0000FFFF;
				c->code[pc] |= ( addr & 0xFFFF ) << 16;
				req->is_patched[i] = _RDK_TRUE_;

				break;
			}
		}
	}
	if ( patched < req->count ) {
		return _RDK_FALSE_;
	}
	return _RDK_TRUE_;
}

int rdk_asline(ras_t* c,char* instr) {
	char line[64] = {0};
	char* tok[10] = {0};
	int tc = 0; // Token Counter
	char* end;
	char* cur_token;

	sym_t op;
	int r0;
	int r1;
	int imm;
	uint32_t word;

	memcpy(line,instr,strlen(instr));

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
		return _RDK_TRUE_;
	}

	// Dispatch
	if (!__LOOKUP_SYM__(&op,tok[0])) {
		printf("Token: %s not command\n",tok[0]);
		exit(1);
	}

	switch (op.patt) {
		case RI_PATTERN:
			r0 = strtol(tok[1] + 1,&end,0);
			imm = strtol(tok[2],&end,0);

			word = __GEN_INSTR__(op.code,r0,0,imm);
			c->code[c->pc++] = word;

			break;

		case FULL_PATTERN:
			r0 = strtol(tok[1] + 1,&end,0);
			r1 = strtol(tok[2] + 1,&end,0);
			imm = strtol(tok[3],&end,0);

			word = __GEN_INSTR__(op.code,r0,r1,imm);
			c->code[c->pc++] = word;

			break;

		case SINGLE_PATTERN:
			word = __GEN_INSTR__(op.code,0,0,0);
			c->code[c->pc++] = word;

			if ( op.code == 0xFF ) exit(3);
			break;

		case IMM_PATTERN:
			imm = strtol(tok[3],&end,0);
			word = __GEN_INSTR__(op.code,0,0,imm);

			c->code[c->pc++] = word;
			break;

		case JUMP_PATTERN:
			__NEW_REQUEST__(c,tok[3] + 1);

			r0 = strtol(tok[1] + 1,&end,0);
			r1 = strtol(tok[2] + 1,&end,0);

			word = __GEN_INSTR__(op.code,r0,r1,0);
			c->code[c->pc++] = word;
			break;
	}
	return _RDK_TRUE_;
}
