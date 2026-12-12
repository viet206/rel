#include "rdk.h"

// Pattern Command: rdk [file] opt
// -c file.rel
// -e file
// -h
// -d file

#define CLI_CASE(token) \
	if (strcmp(arg[1],token) == 0)

extern void RELC_PASS3(relc_t* c);

const char* help_command =
"REL DevKit \n"
" Usage: %s [subset] option\n"
" List Options: \n"
"  -e : Execute\n"
"  -c : Compile\n"
"  -d : Disassemble\n";

long SIZEOF_FILE(FILE* fp) {
	long size;

	fseek(fp,0,SEEK_END);
	size = ftell(fp);
	fseek(fp,0,SEEK_SET);

	return size;
}

void CLI_COMPILE(char* path) {
	FILE* filein;
	FILE* fileout;
	uint32_t* code;
	relc_t* c;

	char buf_line[256] = {0};
	int size;

	filein = fopen(path,"r");
	fileout = fopen("file.rb","wb");

	if ( path == NULL ) {
		printf("CLI: Need File\n");
		exit(1);
	}

	if (!filein) {
		printf("CLI: File \"%s\" not found\n",path);
		exit(1);
	}

	size = SIZEOF_FILE(filein);
	code = malloc(size * sizeof(uint32_t));
	c = relc_init(size + 1);

	while (fgets(buf_line,256,filein)) {
		relc_line(c,buf_line);
	}
	RELC_PASS3(c);

	fwrite(c->code,size,sizeof(uint32_t),fileout);

	// Cleaning
	free(code);
	fclose(filein);
	fclose(fileout);
}

void CLI_EXECUTE(char* path) {
	FILE* fp;
	uint32_t* code;
	
	int size;

	if (path == NULL) {
		printf("CLI: Need a file\n");
		exit(1);
	}

	fp = fopen(path,"rb");

	if (!fp) {
		printf("CLI: File \"%s\" not found\n",path);
		exit(1);
	}

	size = SIZEOF_FILE(fp);
	code = malloc(size * sizeof(uint32_t));

	fread(code,size,sizeof(uint32_t),fp);

	int result = rel_main(code);

	// CLeaning
	free(code);
	fclose(fp);
}

int main(int argc,char** arg) {

	if ( argc < 2 ) {
		printf(help_command,arg[0]);
		return 1;
	}

	// Dispatch
	CLI_CASE("-h") {
		printf(help_command,arg[0]);
		exit(1);
	}
	CLI_CASE("-c") {
		CLI_COMPILE(arg[2]);
	}
	CLI_CASE("-e") {
		CLI_EXECUTE(arg[2]);
	}

	// Valid option
	printf("CLI: Option \"%s\" not valid\n",arg[1]);
	exit(1);

	return 0;
}
