#include "relc.h"

int LEXING(char** token,char* line) {
	char* str;
	int tc = 0;

	str = strtok(line,"\n\t\r, ");
	while ( str != NULL ) {
		// Check comment
		if ( *str == '|' ) return RELC_FALSE;

		memcpy(token[tc],str,strlen(str));
		++tc;
		str = strtok(NULL,"\n\t\r, ");
	}

	return RELC_TRUE;
}
