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
	OP_MOV = 0x0,
	OP_ADD,
	OP_CALL,
	OP_RET,
	OP_EXIT
}opcodes;

#endif
