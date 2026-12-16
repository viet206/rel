#include "asm.h"

int REG_VALID(char* token) {
	int size = strlen(token + 1);
	if ( *token != 'r' ) return 0;

	// Duyet tung Alpha
	for ( int i = 0 ; i <= size ; i++ ) {
		if (!( token[i] >= '0' && token[i] <= '9' ))
			return 0;
	}

	return 1;
}

int IMM_VALID(char* token) {
	int size = strlen(token + 1);
	if ( *token != '$' ) return 0;

	for ( int i = 0 ; i <= size ; i++ ) {
		if (!( token[i] >= '0' && token[i] <= '9' ))
			return 0;
		}

	return 1;
}

int VALIDATE(char** token_err,asm_ctx* c) {

	// Lookup opfmt
	switch (c->opfmt) {
	
		case FULL_OPFMT:
			if (!REG_VALID(c->token[1])) {
				*token_err = c->token[1];
				return 0;
			}
			if (!REG_VALID(c->token[2])) {
				*token_err = c->token[2];
				return 0;
			}
			if (!IMM_VALID(c->token[3])) {
				*token_err = c->token[3];
				return 0;
			}
			break;

		case SINGLE_OPFMT:
			// Không có gì để kiểm tra cả ( vì không có tham số )
			break;
	}
	return 1;
}
