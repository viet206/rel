#include "relc.h"

/* Cho nay xu ly label */
int label_new(long_ctx *c, char *name) {
    char (*label)[32] = c->label;
    uint32_t* lb_addr = c->label_addr;

    if ( c->lc >= MAX_LABEL_SLOT ) return RELC_FALSE;
    memcpy(label[++(c->lc)],name,strlen(name));
    lb_addr[c->lc] = c->pc;

    return RELC_TRUE;
}

int preq_new(long_ctx *c, char *name) {
    char (*preq)[32] = c->preq;
    uint32_t* preq_addr = c->preq_addr;

    if ( c->rc >= MAX_LABEL_SLOT ) return RELC_FALSE;
    memcpy(preq[++(c->rc)],name,strlen(name));
    preq_addr[c->rc] = c->pc;

    return RELC_TRUE;
}

int patching(long_ctx* c) {
    char (*label)[32] = c->label;
    char (*preq)[32] = c->preq;

    uint32_t* label_addr = c->label_addr;
    uint32_t* preq_addr = c->preq_addr;

    int patched = 0;
    int rc = c->rc;
    int lc = c->lc;
    uint32_t pos;

    for ( int i = 0 ; i <= rc ; i++ ) {
        for ( int j = 0 ; j <= lc ; j++ ) {
            if (!strcmp(preq[rc],label[lc])) {
                pos = preq_addr[rc];

                c->code[pos] |= 0x0000FFFF;
                c->code[pos] &= label_addr[lc];
                patched++;
            }
        }
    }
    if ( patched < c->rc ) return RELC_FALSE;
    return RELC_TRUE;
}
