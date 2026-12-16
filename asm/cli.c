#include "asm.h"

const char* help =
"\t REL ASSEMBLER %s\n"
"\n"
"\t Usage: %s ...\n"
"\t List Option:\n"
"\t\t -c : assemble file\n"
"\t\t -o : output file\n";

void ASSEMBLE_FILE(char* output_file,char* input_file) {
	FILE* fin;
	FILE* fout;
	asm_ctx* c;
	char *tok_err;
	char buf[64] = {0};
	int len;

	fin = fopen(input_file,"r");
	if (!fin) {
		printf("ASM: File \"%s\" not found\n",input_file);
		exit(1);
	}

	if (!output_file) {
		output_file = "file.rb";
	}

	fout = fopen(output_file,"wb");

	c = malloc(sizeof(asm_ctx));
	c->code = malloc(512 * 4);

	while (fgets(buf,64,fin) != NULL) {
		memcpy(c->line,buf,strlen(buf));

		LEXING(c);
		if (!VALIDATE(&tok_err,c)) {
			printf("ASM: Token \"%s\" not valid\n",tok_err);
			free(c->code);
			free(c);
			exit(1);
		}
		ASSEMBLE(c);
	}
	// Patching request

	fwrite(c->code,sizeof(uint32_t),c->pc - 1,fout);
}


int main(int argc,char** arg) {
	int opt;
	char* input_file;
	char* output_file;

	if ( argc < 2 ) {
		printf(help,ASSEMBLER_VERSION,arg[0]);
		exit(1);
	}

	while (( opt = getopt(argc,arg,"o:c:h")) != -1 ) {
		switch (opt) {
			case 'o':
				output_file = optarg;
				break;

			case 'c':
				input_file = optarg;
				break;

			case 'h':
				printf(help,ASSEMBLER_VERSION,arg[0]);
				break;
		}
	}
	ASSEMBLE_FILE(output_file,input_file);
}
