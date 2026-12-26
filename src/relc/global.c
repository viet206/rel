#include "relc.h"

#define SYMBOL(n,f,c) \
	{ .name = n , .fmt = f , .code = c }

const symbol symtab[] = {
	SYMBOL("mov",FULL_OPFMT,OP_MOV),
	SYMBOL("add",FULL_OPFMT,OP_ADD),
	SYMBOL("exit",SINGLE_OPFMT,OP_EXIT)
};
const int symtab_size = sizeof(symtab) / sizeof(symtab[0]);

int global_lookup_sym(long_ctx* c,char* name) {
	for ( int i = 0 ; i < symtab_size ; i++ ) {
		// !strcmp <=> strcmp == 0
		if (!strcmp(name,symtab[i].name)) {
			c->sym = symtab[i];
			return RELC_TRUE;
		}
	}
	return RELC_FALSE;
}

int global_encode_prefix(char* token) {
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

void global_log_build(long_ctx* c) {
	char (*token)[64] = c->token;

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
