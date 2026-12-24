#include "relc.h"

int main(int argc,char** arg) {
	long_ctx* c = __relc_cinit(128);
	FILE* filein;
	FILE* fileout;
	char line[64] = {0};

	if ( argc < 2 ) {
		puts("No");
		__relc_cfree(&c);
		return 1;
	}

	filein = fopen(arg[1],"r");
	if (!filein) {
		printf("Cannot open: %s\n",arg[1]);
		__relc_cfree(&c);
		return 1;
	}

	// getline
	while ( fgets(line,64,filein) != NULL ) {
		if(__relc_lexing(c,line)) {
			if (!__relc_valid_syntax(c)) {
				printf("in %s , line %d:\n\ttoken \"%s\" not valid\n",
					arg[1],
					c->atline,
					c->tokerr);
				__relc_cfree(&c);
				return 1;
			}
		}
		__build_instr(c);
	}

	// Write out
	fileout = fopen("rel.out","wb");
	fwrite(c->code,c->pc - 1,sizeof(uint32_t),fileout);

	// Clean
	fclose(filein);
	fclose(fileout);
	__relc_cfree(&c);
}
