#ifndef REL_COMPILER
#define REL_COMPILER

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "opcodes.h"
#include <ctype.h>
#include <stdint.h>
#include <unistd.h>

#define RELC_VERSION "0.0.2"
#define RELC_TRUE 1
#define RELC_FALSE 0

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
	uint32_t* code;
	uint32_t pc;

	char token[32][32];
	uint32_t word;
	symbol sym;
	int tc;
	char* tokerr;
	int atline;

}long_ctx;

// Định nghĩa API cục bộ
extern const symbol symtab[];
extern const int symtab_size;

extern int __relc_lexing(long_ctx* c,char* line);
extern int __relc_valid_syntax(long_ctx* c);
extern void __build_instr(long_ctx* c);
extern int __lookup_sym(long_ctx* c,char* name);
extern int __encode_prefix(char* token);
extern void __relc_cfree(long_ctx** c);
extern long_ctx* __relc_cinit(int size);

extern void __log_build_proc(long_ctx* c);
extern void __log_pcode(long_ctx* c);

#endif
