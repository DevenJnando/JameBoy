#include <stdint.h>
#include <stdbool.h>
// Positions
#ifndef ZERO_FLAG
#define ZERO_FLAG 7
#endif
#ifndef SUB_FLAG
#define SUB_FLAG 6
#endif
#ifndef HALF_CARRY_FLAG
#define HALF_CARRY_FLAG 5
#endif
#ifndef CARRY_FLAG
#define CARRY_FLAG 4
#endif
// Masks
#ifndef SET_ZERO_FLAG_MASK
#define SET_ZERO_FLAG_MASK (1 << ZERO_FLAG)
#endif
#ifndef UNSET_ZERO_FLAG_MASK
#define UNSET_ZERO_FLAG_MASK (0 << ZERO_FLAG)
#endif
#ifndef SET_SUB_FLAG_MASK
#define SET_SUB_FLAG_MASK (1 << SUB_FLAG)
#endif
#ifndef UNSET_SUB_FLAG_MASK
#define UNSET_SUB_FLAG_MASK (0 << SUB_FLAG)
#endif
#ifndef SET_HALF_CARRY_FLAG_MASK
#define SET_HALF_CARRY_FLAG_MASK (1 << HALF_CARRY_FLAG)
#endif
#ifndef UNSET_HALF_CARRY_FLAG_MASK
#define UNSET_HALF_CARRY_FLAG_MASK (0 << HALF_CARRY_FLAG)
#endif
#ifndef SET_CARRY_FLAG_MASK
#define SET_CARRY_FLAG_MASK (1 << CARRY_FLAG)
#endif
#ifndef UNSET_CARRY_FLAG_MASK
#define UNSET_CARRY_FLAG_MASK (0 << CARRY_FLAG)
#endif

typedef struct {
	uint16_t PC; // program counter
	uint16_t SP; // stack pointer
	union {
		struct {
			uint8_t A; // accumulator
			uint8_t F; // flags
			uint16_t AF;
		};
	};
	// special purpose 8-bit registers
	union {
		struct {
			uint8_t B;
			uint8_t C;
			uint16_t BC;
		};
	};
	union {
		struct {
			uint8_t D;
			uint8_t E;
			uint16_t DE;
		};
	};
	union {
		struct {
			uint8_t H;
			uint8_t L;
			uint16_t HL;
		};
	};
	uint8_t IR; // interrupt register
	bool IME; // interrupt enable
} registers_struct;

extern registers_struct registers;

void increment_pc();
void decrement_pc();
void increment_sp();
void decrement_sp();
bool get_zero_flag();
void set_zero_flag(bool value);
bool get_sub_flag();
void set_sub_flag(bool value);
bool get_half_carry_flag();
void set_half_carry_flag(bool value);
bool get_carry_flag();
void set_carry_flag(bool value);