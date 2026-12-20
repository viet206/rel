#ifndef REL_COMPILER
#define REL_COMPILER

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "opcodes.h"
#include <ctype.h>
#include <stdint.h>
#include <unistd.h>

#define RELC_VERSION "0.0.1"
#define RELC_TRUE 1
#define RELC_FALSE 0

/* BUGS :
 Lexing nhai Token comment xong , parser vẫn tra cứu chuỗi Byte NULL nên
bị lỗi
*/

typedef struct {
	char* name;
	int fmt;
	int code;
}symbol;

enum {
	// Field ( IC - intermediate code )
	REG_DST = 0x24,
	REG_SRC = 0x36,
	IMM = 0x48,
	LABEL = 0x69,
	END = 0x67,
	OPCODE = 0x09,

	// OPFMT
	FULL_OPFMT = 0x77,
	SINGLE_OPFMT = 0x66
};

typedef struct {
	uint32_t* code;
	uint32_t pc;
}long_ctx;

// Định nghĩa API cục bộ
extern const symbol const symtab[];
extern const int symtab_size;
extern int ENCODE_PREFIX(char* token);

/* Memory */
long_ctx* relc_init(int size_word);
void relc_clean(long_ctx* c);

/* Symbol */
int LOOKUP_SYMBOL(symbol* sym,char* name);

/* Compile Stage */
int LEXING(char** token,char* line);
int PARSING(uint8_t* ir,char** token,char** token_err,symbol* op);
void COMPILE_LINE(long_ctx* c,char* instr);

#endif
