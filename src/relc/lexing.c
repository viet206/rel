#include "relc.h"

int __relc_lexing(long_ctx* c,char* line) {
	char (*token)[32] = c->token;
	c->tc = 0;
	char* str;

	str = strtok(line,"\n\t\r, ");
	while ( str != NULL ) {
		// Check comment
		if ( *str == '|' ) return RELC_FALSE;

		memcpy(token[c->tc],str,strlen(str));
		++(c->tc);
		str = strtok(NULL,"\n\t\r, ");
	}

	return RELC_TRUE;
}
