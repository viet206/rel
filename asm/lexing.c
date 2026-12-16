#include "asm.h"

int LEXING(asm_ctx* c) {
	char* cur;

	cur = strtok(c->line,"\n\t\r, ");
	while ( cur != NULL ) {
		strcpy(c->token[c->tc],cur);
		++c->tc;
		cur = strtok(NULL,"\n\t\r, ");
	}

	return 1;
}
