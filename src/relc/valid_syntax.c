#include "relc.h"

int VALID_REG(char* token) {
	int size = strlen(token);
	if ( *token != 'r' ) return RELC_FALSE;
	for ( int i = 1 ; i < size ; i++ ) {
		if (!isdigit(token[i])) return RELC_FALSE;
	}
	return RELC_TRUE;
}

int VALID_IMM(char* token) {
	int size = strlen(token);
	if ( *token != '$' ) return RELC_FALSE;
	for ( int i = 1 ; i < size ; i++ ) {
		if (!isdigit(token[i])) return RELC_FALSE;
	}
	return RELC_TRUE;
}

int VALID_LABEL(char* token) {
	int size = strlen(token);
	if ( *token != '@' ) return RELC_FALSE;
	return RELC_TRUE;
};

int __relc_valid_syntax(long_ctx* c) {
	int prefix_valid;
	char (*token)[32] = c->token;

	if (!__lookup_sym(c,token[0])) {
		c->tokerr = token[0];
		return RELC_FALSE;
	}

	switch (c->sym.fmt) {
		case FULL_OPFMT:
			if (!VALID_REG(token[1])) {
				c->tokerr = token[1];
				return RELC_FALSE;
			}
			if (!VALID_REG(token[2])) {
				c->tokerr = token[2];
				return RELC_FALSE;
			}

			// check imm
			prefix_valid =
				VALID_IMM(token[3]) ||
				VALID_LABEL(token[3])
			;

			if (!prefix_valid) {
					c->tokerr = token[3];
					return RELC_FALSE;
			}

		case SINGLE_OPFMT:
			prefix_valid =
				VALID_IMM(token[1]) ||
				VALID_LABEL(token[1])
			;
			if (!prefix_valid) {
				c->tokerr = token[1];
				return RELC_FALSE;
			}

	}
	return RELC_TRUE;
}
