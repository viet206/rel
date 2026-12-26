#include "relc.h"
#include <string.h>

char* msg =
"REL Compiler v%s\n"
"Usage: %s file\n"
;

int main(int argc,char** arg) {
	FILE* fp;
	FILE* output;
	char* name_file;
	long_ctx c = {0};

	if ( argc < 2 ) {
		printf(msg,RELC_VERSION,arg[0]);
		return 1;
	}

	// Init
	fp = fopen(arg[1],"r");
	if (!fp) {
		printf("Cannot open: %s\n",arg[1]);
		return 1;
	}

	// Check hau to
	/*
	char* ext = strchr(name_file,'.');
	if (ext == NULL || strcmp(ext, ".rc") != 0) {
        printf("loader: \"%s\" not a rel file\n",name_file);
        free(c.code);
        return RELC_FALSE;
    }
    */

	// Compile line
	while (fgets(c.line,64,fp) != NULL) {
		if (relc_lexing(&c)) {
			if (!relc_check(&c)) {
				printf(
					"%s:%d:%d token \"%s\" not valid\n",
					name_file,
					c.atline,
					c.index_tokerr,
					c.tokerr
				);
				free(c.code);
			}
		}
		relc_codegen(&c);
	}
	relc_patching(&c);

	// Writeout
	output = fopen("rel.out","wb");
	if (!output) {
		printf("Cannot Write output file");
		free(c.code);
		return 1;
	}

	// Write checksum
	fwrite("REL",4,1,output);
	fseek(output,4,SEEK_SET);
	fwrite(c.code,c.pc,sizeof(uint32_t),output);
	free(c.code);
}
