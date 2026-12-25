#ifndef OPCODES
#define OPCODES

#define SET_OP(n) ( n & 0xFF )
#define SET_RD(n) (( n & 0xF ) << 8 )
#define SET_RS(n) (( n & 0xF ) << 12 )
#define SET_IMM(n) (( n & 0xFFFF ) << 16 )

#define GET_OP(w) ( w & 0xFF )
#define GET_RD(w) (( w >> 8 ) & 0xF )
#define GET_RS(w) (( w >> 12 ) & 0xF )
#define GET_IMM(w) (( w >> 16 ) & 0xFFFF )

typedef enum {
	// register I/O
	OP_MOV = 0x0,
	OP_RMOV,
	OP_LDR4,
	OP_STR4,
	OP_LDR2,
	OP_STR2,
	OP_LDR1,
	OP_STR1,

	// Stack I/O
	OP_PUSH,
	OP_POP,
	OP_DROP,
	OP_SWP,

	// register math
	OP_ADD,
	OP_MUL,

	//  control flow
	OP_CALL,
	OP_RET,
	OP_CEQ,
	OP_CNE,

	// System
	OP_EXIT,
	OP_SYS
}opcodes;

#endif
