
#ifndef RDK_H
#define RDK_H

/* Đã sửa :
- bảng Patch thay đổi về kiểu label[]
- thay đổi từ _PATTERN sang FMT_*
- đổi SET_SYM thành __DEFINE_OPFMT__
- thay đổi từ _RDK_TRUE_ sang __RDK_TRUE__ ( áp dụng cả False )
- định nghĩa các hàm trích xuất Word trong decode.c:
 + __GET_*__(word)
- đổi tên __GEN_INSTR__ thành __WGI__
- đem __WGI__ trong asline.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#include "rel.h"

#define RDK_TRUE 1
#define RDK_FALSE 0

#define __MAX_TOKEN_SLOT__ 8
#define __MAX_TOKEN_SIZE__ 32
#define __MAX_LINE_SIZE__ 64

typedef enum {
	RI_OPFMT,
	FULL_OPFMT,
	SINGLE_OPFMT,
	IMM_OPFMT,
	LABEL_OPFMT,
	DIRECTIVE_OPFMT,
	JUMP_OPFMT,
}fmt_instr;

typedef struct {
	int pc;
	int cap;
	int cur_line;
	int cur_token;

	char* token[32];
	int tc;
	char line[64];
	char stored_line[64];

	char label[32][32];
	int label_addr[32];
	int lc;

	char req[32][32];
	int req_addr[32];
	int rc;

	uint32_t* code;
}relc_t;

typedef struct {
	uint8_t op;
	uint8_t reg_left;
	uint8_t  reg_right;
	uint16_t imm;
}instr_t;

typedef struct {
    const char *name;
    int fmt;
    uint32_t code;
}symbol_t;

#define DEFINE_SYMBOL(k,f,opcode) \
	{ \
	.name = k , \
	.fmt = f , \
	.code = opcode \
	}

relc_t* relc_init(int size);
int relc_free(relc_t* ctx);

void relc_dasm(uint32_t* code,int size);
void relc_line(relc_t* c,char* line);
int relc_dump_ctx(relc_t* c);

void cli_parse_arg(char** arg);

#endif
