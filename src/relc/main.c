#include "relc.h"

char* help_command =
"REL Compiler %s\n"
"Usage: %s file ...\n"
"Option:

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

	// Add checksum
	memcpy(c->code,"REL",4);
	++(c->pc);

	// getline
	while ( fgets(line,64,filein) != NULL ) {
		if(__relc_lexing(c,line)) {
			if (!__relc_valid_syntax(c)) {
				printf("in %s , line %d: token \"%s\" not valid\n",
					arg[1],
					c->atline,
					c->tokerr);
				__relc_cfree(&c);
				return 1;
			}
			__build_instr(c);
			__log_build_proc(c);
		}
	}
	__log_pcode(c);

	// Write out
	fileout = fopen("rel.out","wb");
	fwrite(c->code,c->pc,sizeof(uint32_t),fileout);

	// Clean
	fclose(filein);
	fclose(fileout);
	__relc_cfree(&c);
}
