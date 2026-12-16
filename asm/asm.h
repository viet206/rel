#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#define ASSEMBLER_VERSION "0.0.1"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <ctype.h>

#define TOKEN_LIMITS 32
#define STRING_LIMIT 32

/* Một số thay đổi
 * - Biên dịch với Bảng Symtab . lần này sẽ mò Pipeline để sửa
 */

typedef struct {
	char* name;
	int fmt;
	int code;
}symbol;

typedef enum {
	FULL_OPFMT,
	SINGLE_OPFMT
}op_format;

typedef struct {
	// For Bytecode
	uint32_t* code;
	uint32_t pc;
	uint32_t word;

	// For Token
	char token[TOKEN_LIMITS][STRING_LIMIT];
	uint8_t tc;

	// For Line
	char line[64];

	// For Label & Patch
	char lb_name[TOKEN_LIMITS][STRING_LIMIT];
	int lb_addr[TOKEN_LIMITS];
	uint8_t lb_count;

	char req_name[TOKEN_LIMITS][STRING_LIMIT];
	int req_addr[TOKEN_LIMITS];
	uint8_t req_count;

	// For Symbol
	int opfmt;
	uint8_t opcode;

	// For Assembler
	int setup_startpoint;

}asm_ctx;

int LEXING(asm_ctx* c);
int VALIDATE(char** token_err,asm_ctx* c);
int ASSEMBLE(asm_ctx* c);

int NEW_LABEL(asm_ctx* c,char* name);
int NEW_REQUEST(asm_ctx* c,char* name);
int PATCHING_REQUEST(asm_ctx* c);

#endif
