#include "relc.h"

long_ctx* __relc_cinit(int size) {
	long_ctx* c;

	c = malloc(sizeof(long_ctx));
	if (!c) return NULL;
	memset(c,0,sizeof(long_ctx));

	c->code = malloc(sizeof(uint32_t) * size);
	c->atline = 1;
	if (!c->code) {
		free(c);
		return NULL;
	}

	return c;
}

void __relc_cfree(long_ctx** c) {
	if ( *c == NULL ) return;

	free((*c)->code);
	free(*c);
	*c = NULL;
}
