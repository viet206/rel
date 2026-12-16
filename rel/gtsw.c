/* Register VM goto-switch */
#include "rel.h"

int rel_main(word_t* restrict c) {
	word_t word;
	int r[16] = {0};

	word = *c;
hook:
	switch (READ_OP) {
		case OP_MOV:
			r[READ_DST] = READ_IMM;
			word = *(++c);
			goto hook;

		case OP_ADD:
			r[READ_DST] += r[READ_SRC] + READ_IMM;
			word = *(++c);
			goto hook;

		case OP_EXIT:
			return 1;
	}
	return 1;
}
