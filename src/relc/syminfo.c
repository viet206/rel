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
	++token;
	char* end;

	switch (*token) {
		case '$':
			return strtol(token,&end,0);
		case '@':
			return 0;
		case 'r':
			return strtol(token,&end,0);
	}
	return 0;
}

void __log_build_proc(long_ctx* c) {
	char (*token)[32] = c->token;

	// DUMP Token
	printf("token:");
	for ( int i = 0 ; i <= c->tc ; i++ ) {
		printf(" %s ,",token[i]);
	}
	putchar('\n');

	// DUMP Word
	printf("word: %08x\n",c->word);
}
