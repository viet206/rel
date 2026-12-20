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

int PARSING(uint8_t* ir,char** token,char** err,symbol* op) {
	symbol sym;

	if (!LOOKUP_SYMBOL(&sym,token[0])) {
		*err = token[0];
		return RELC_FALSE;
	}

	switch (sym.fmt) {
		case FULL_OPFMT:
			if (!VALID_REG(token[1])) {
				*err = token[1];
				return RELC_FALSE;
			}
			if (!VALID_REG(token[2])) {
				*err = token[2];
				return RELC_FALSE;
			}
			if (VALID_IMM(token[3])) {
				ir[3] = IMM;
			}else if (VALID_LABEL(token[3])) {
				ir[3] = LABEL;
			}else{
				*err = token[3];
				return RELC_FALSE;
			}

			ir[0] = OPCODE;
			ir[1] = REG_DST;
			ir[2] = REG_SRC;
			ir[4] = END;
			break;

		case SINGLE_OPFMT:
			ir[0] = OPCODE;
			ir[1] = END;
			break;
	}
	*op = sym;
	return RELC_TRUE;
}
