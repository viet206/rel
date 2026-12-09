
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

#include "rel.h"

#define __RDK_TRUE__ 1
#define __RDK_FALSE__ 0

#define __MAX_TOKEN__ 32
#define __MAX_TOKEN_SIZE__ 32
#define __MAX_LINE_SIZE__ 64

typedef enum {
	RI_PATTERN,
	FULL_PATTERN,
	SINGLE_PATTERN,
	IMM_PATTERN,
	LABEL_PATTERN,
	JUMP_PATTERN,
}fmt_instr;

typedef struct {
	char name[32][32];
	int addr[32];
	int count;
}label_t;

typedef struct {
	int pc;
	int cap;

	label_t lb;
	label_t req;

	char* line;
	char** token;
	uint32_t* code;
}ras_t;

typedef struct {
    const char *name;
    int fmt;
    uint32_t code;
}symbol_t;

#define __DEFINE_OPFMT__(k,f,opcode) \
	{ \
	.name = k , \
	.fmt = f , \
	.code = opcode \
	}

extern const symbol_t const symtab[];
extern int symtab_size;

ras_t* ras_init(int size);
int ras_free(ras_t* ctx);
int ras_realloc(ras_t* ctx);

int rdk_asline(ras_t *ctx,char *line);
int rdk_decode(ras_t* c);

int ras_file(char* out,char* in);

#endif

