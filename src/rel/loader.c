
#include "rel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

void PRINT_HELP(const char *prog) {
    printf(
        "REL_LOADER %s\n"
        "\n"
        "Usage: %s file\n"
        "\n"
        "Example:\n"
        "%s file.rb\n",
        REL_VERSION, prog, prog
    );
}

FILE* OPEN_BIN(const char *file) {
    FILE *fp;
    char checksum[4] = {0};

    const char *ext = strrchr(file, '.');

    if (ext == NULL || strcmp(ext, ".rb") != 0) {
        printf("loader: \"%s\" not a rel binary\n", file);
        return NULL;
    }

    fp = fopen(file, "rb");

    if (fp == NULL) {
        printf("loader: \"%s\" not found\n", file);
        return NULL;
    }

    if (fread(checksum, 1, 3, fp) != 3) {
        printf("loader: cannot read checksum\n");
        fclose(fp);
        return NULL;
    }

    if (strcmp(checksum, "REL") != 0) {
        printf("loader: checksum \"%s\" not valid\n", checksum);
        return NULL;
    }

    return fp;
}

int main(int argc, char **arg) {
	FILE* fp;
	long size;
	uint32_t code[65536] = {0};
	uint32_t* exec_code = &code[4];

	if (argc < 2) {
        	PRINT_HELP(arg[0]);
        	return 1;
	}

	fp = OPEN_BIN(arg[1]);
	if (!fp) {
		exit(1);
	}

	fseek(fp,0,SEEK_END);
	size = ftell(fp);
	fseek(fp,0,SEEK_SET);

	printf("file size: %d\n",size);
	if ( size > 131072 * 4 ) {
		printf("OOM Bytecode\n");
		exit(1);
	}
	fread(code,size,sizeof(unsigned char),fp);

	int result = rel_main(exec_code);

	fclose(fp);
	return 0;
}

