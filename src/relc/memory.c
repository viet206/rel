#include "relc.h"

long_ctx* relc_init(int size_word) {
	long_ctx* c;
	c = malloc(sizeof(long_ctx));

	if (!c) return NULL;
	memset(c,0,sizeof(long_ctx));

	c->code = malloc(size_word * sizeof(uint32_t));

	if (!c) return NULL;
	memset(c->code,0,sizeof(uint32_t) * size_word);

	// sign checksum
	memcpy(c->code,"REL",4);

	return c;
}

void relc_clean(long_ctx* c) {
	if ( c == NULL ) return;

	free(c->code);
	free(c);
}
