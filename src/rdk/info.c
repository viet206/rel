#include "rdk.h"

int relc_dump_ctx(relc_t* c) {

	puts("----- REL Context Infomation -----");
	printf("Line: %s\n",c->stored_line);
	printf("pc: %d\n",c->pc);

	return RDK_TRUE;

}
