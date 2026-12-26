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
	OP_EXIT = 0x00,
	OP_IMOV = 0x01,
	OP_RMOV = 0x02,
	OP_LDR4 = 0x03,
	OP_STR4 = 0x04,
	OP_LDR2 = 0x05,
	OP_STR2 = 0x06,
	OP_LDR1 = 0x07,
	OP_STR1 = 0x08,

	// Stack I/O
	OP_PUSH = 0x09,
	OP_POP = 0x0A,
	OP_DROP = 0x0B,
	OP_SWP = 0x0C,

	// register math
	OP_ADD = 0x0D,
	OP_MUL = 0x0E,

	//  control flow
	OP_CALL = 0x0F,
	OP_RET = 0x10,
	OP_CEQ = 0x11,
	OP_CNE = 0x12,

	// System
	OP_SYS = 0x13
}opcodes;

#endif
