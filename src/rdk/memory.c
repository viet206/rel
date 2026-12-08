#include "rdk.h"

ras_t* ras_init(int size) {
	ras_t * local;
	local = malloc(sizeof(ras_t) + size * 4);
	return local;
}

int ras_free(ras_t* ctx) {
	free(ctx);
	return _RDK_TRUE_;
}
