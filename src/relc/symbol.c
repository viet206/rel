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

const symbol const symtab[] = {
	SYMBOL("mov",FULL_OPFMT,OP_MOV),
	SYMBOL("add",FULL_OPFMT,OP_ADD),
	SYMBOL("exit",SINGLE_OPFMT,OP_EXIT)
};
const int symtab_size = sizeof(symtab) / sizeof(symtab[0]);

int LOOKUP_SYMBOL(symbol* sym,char* name) {
	for ( int i = 0 ; i < symtab_size ; i++ ) {
		// !strcmp <=> strcmp == 0
		if (!strcmp(name,symtab[i].name)) {
			*sym = symtab[i];
			return RELC_TRUE;
		}
	}
	return RELC_FALSE;
}

// chỉ đúng cho r[reg] , $imm
int ENCODE_PREFIX(char* token) {
	++token; // bỏ tiền tố
	char* end;

	return strtol(token,&end,0);
}
