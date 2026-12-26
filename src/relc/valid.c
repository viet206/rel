#include "relc.h"

int is_register(char* token) {
	int size = strlen(token);
	if ( *token != 'r' ) return RELC_FALSE;
	for ( int i = 1 ; i < size ; i++ ) {
		if (!isdigit(token[i])) return RELC_FALSE;
	}
	return RELC_TRUE;
}

int is_imm(char* token) {
	int size = strlen(token);
	if ( *token != '$' ) return RELC_FALSE;
	for ( int i = 1 ; i < size ; i++ ) {
		if (!isdigit(token[i])) return RELC_FALSE;
	}
	return RELC_TRUE;
}

int is_label(char* token) {
	int size = strlen(token);
	if ( *token != '@' ) return RELC_FALSE;
	return RELC_TRUE;
};

int relc_check(long_ctx* c) {
	int prefix_valid;
	char **token = c->token;

	if (!global_lookup_sym(c,token[0])) {
		c->tokerr = token[0];
		return RELC_FALSE;
	}

	switch (c->sym.fmt) {
		case FULL_OPFMT:
			if (!is_register(token[1])) {
				c->tokerr = token[1];
				return RELC_FALSE;
			}
			if (!is_register(token[2])) {
				c->tokerr = token[2];
				return RELC_FALSE;
			}
			if (is_imm(token[3])) {
			    // Pass if true
			}else if (is_label(token[3])) {
			    // Pass if true
			}else{
				c->tokerr = token[3];
				return RELC_FALSE;
			}

		case SINGLE_OPFMT:
			break;
	}
	return RELC_TRUE;
}
