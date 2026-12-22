#include "relc.h"

int main(int argc,char** arg) {
	long_ctx* c = __cinit(128);
	int opt;
	FILE* filein;
	FILE* fileout;

	if ( argc < 2 ) {
		puts("No");
		__cfree(&c);
		return 1;
	}

	finein = fopen(arg[1],"r");
	if (!filein) {
		printf("Cannot open: %s\n",arg[1]);
		__cfree(&c);
		return 1;
	}

	// getline
}
