#ifndef RAW_EXECUTION_LAYER
#define RAW_EXECUTION_LAYER

#include "../opcodes.h"

#define REL_VERSION "0.0.1"

typedef unsigned int word_t;

extern void (*systab[2])(int*);
extern word_t* entry_point;

int rel_main(word_t* restrict c);

#endif
