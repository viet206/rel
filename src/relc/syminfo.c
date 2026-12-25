#include "relc.h"

/* Chỗ này chuyên xử lý Symbol , bao gồm :'
 *	+ tra cứu Symbol ( mov , add )
 *	+ xử lý các Symbol đặc biệt
 *		+ $calar
 *		+ @ddress
 *	( Chỉ xử lý , không Valid )
 */

#define SYMBOL(n,f,c) \
	{ .name = n , .fmt = f , .code = c }

const symbol symtab[] = {
	SYMBOL("mov",FULL_OPFMT,OP_MOV),
	SYMBOL("add",FULL_OPFMT,OP_ADD),
	SYMBOL("exit",SINGLE_OPFMT,OP_EXIT)
};

const int symtab_size = sizeof(symtab) / sizeof(symtab[0]);

int __lookup_sym(long_ctx* c,char* name) {
	for ( int i = 0 ; i < symtab_size ; i++ ) {
		// !strcmp <=> strcmp == 0
		if (!strcmp(name,symtab[i].name)) {
			c->sym = symtab[i];
			return RELC_TRUE;
		}
	}
	return RELC_FALSE;
}

// chỉ đúng cho r[reg] , $imm
int __encode_prefix(char* token) {
	char* end;

	switch (token[0]) {
		case '$':
			return strtol(token + 1,&end,0);
		case '@':
			return 0;
		case 'r':
			return strtol(token + 1,&end,0);
	}
	return 0;
}

void __log_build_proc(long_ctx* c) {
	char (*token)[32] = c->token;

	// DUMP Token
	printf("token:");
	printf(" %s",token[0]);
	for ( int i = 1 ; i <= ( c->tc - 1 )  ; i++ ) {
		printf(" %s",token[i]);
		if ( i < ( c->tc - 1 )) putchar(',');
	}
	putchar('\n');

	// DUMP Word
	printf("word: %08x\n",c->word);
}

void __log_pcode(long_ctx* c) {
	uint32_t* code = c->code;
	uint32_t pc = 0;

	printf("Bytecode Dump\n");
	for ( pc = 0 ; pc < c->pc ; pc++ ) {
		if (( pc % 8 ) == 0) putchar('\n');

		printf(" %08x",code[pc]);
	}
}
