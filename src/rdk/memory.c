#include "rdk.h"

/* Fix code
- sửa code cho ras_init , ras_free sau khi thay đổi Context
*/

ras_t* ras_init(int size) {
	ras_t * local;

	local = malloc(sizeof(ras_t));
	local->line = malloc(__MAX_LINE_SIZE__);
	local->token = malloc(__MAX_TOKEN__);

	for ( int i = 0 ; i < __MAX_TOKEN__ ; i++ ) {
		local->token[i] = malloc(__MAX_TOKEN_SIZE__);
	}

	local->code = malloc(size);

	local->cap = size;

	return local;
}

int ras_free(ras_t* ctx) {

	for ( int i = 0; i < __MAX_TOKEN__ ; i++ ) {
		free(ctx->token[i]);
	}

	free(ctx->line);
	free(ctx->code);
	free(ctx->token);
	free(ctx);

	return __RDK_TRUE__;
}

int ral_clean(ral_t* ctx) {
	memset(ctx->line,0,__MAX_LINE_SIZE__);
};
