#ifndef REL_COMPILER
#define REL_COMPILER

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../opcodes.h"
#include <ctype.h>
#include <stdint.h>
#include <unistd.h>

#define RELC_VERSION "0.0.2"
#define RELC_TRUE 1
#define RELC_FALSE 0

#define MAX_LABEL_SLOT 1024

typedef struct {
	char* name;
	int fmt;
	int code;
}symbol;

enum {
	FULL_OPFMT,
	SINGLE_OPFMT
};

typedef struct {
    // For compiling
	uint32_t* code;
	uint32_t pc;
	char line[64];
	char* token[8];
	uint32_t word;
	symbol sym;
	int tc;

	// For Logging
	char* tokerr;
	int atline;
	int index_tokerr;

	// For Label & Patching
	char label[MAX_LABEL_SLOT][32];
	uint32_t label_addr[MAX_LABEL_SLOT];
	int lc; // Label Counter

	char preq[MAX_LABEL_SLOT][32];
	uint32_t preq_addr[MAX_LABEL_SLOT];
	int rc; // Request Counter
}long_ctx;

// Định nghĩa API cục bộ
extern const symbol symtab[];
extern const int symtab_size;

int relc_lexing(long_ctx* c);
int relc_check(long_ctx* c);
void relc_codegen(long_ctx* c);

int global_lookup_sym(long_ctx* c,char* name);
int global_encode_prefix(char* token);

// Init Label
int label_new(long_ctx* c,char* name);
int preq_new(long_ctx* c,char* name);

// Patch
int relc_patching(long_ctx* c);

// Clean

#endif
