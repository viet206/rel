#include "rdk.h"

extern int __PATCH_ALL__(ras_t* c);

int main() {
	ras_t* r = ras_init(64);

	rdk_asline(r,"mov r9 , 0");
	rdk_asline(r,"mov r15 , 0");
	rdk_asline(r,"jeq , r9 , r15 , &exit");
	rdk_asline(r,"mov r1 , 100");
	rdk_asline(r,"jne r2 , r3 , &exit");
	rdk_asline(r,":exit");
	rdk_asline(r,"exit");

	__PATCH_ALL__(r);

	rdk_decode(r);
	printf("max: %d\n",r->pc);

	ras_free(r);
}
