#include "rdk.h"

/* Fix code
- sửa code cho ras_init , ras_free sau khi thay đổi Context
*/

relc_t* relc_init(int size) {
	relc_t * local;

	local = malloc(sizeof(relc_t));
	if (!local) {
		puts("E: Init error");
		exit(1);
	}

	local->code = malloc(sizeof(uint32_t) * size);
	if (!local->code) {
		puts("E: Init Buffer code error");
		exit(1);
	}

	// reset counter
	local->tc = 0;
	local->lc = 0;
	local->rc = 0;
	local->cur_line = 0;
	local->cur_token = 0;

	local->cap = size;

	return local;
}

int relc_free(relc_t* ctx) {

	free(ctx->code);
	free(ctx);

	return RDK_TRUE;
}
