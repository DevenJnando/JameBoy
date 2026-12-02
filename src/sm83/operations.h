#include <stdint.h>
#include <stdbool.h>

void no_operation(); // Passes a single clock tick

/* 
	Unsigned 8 and 16-bit retrievals from the program counter
*/
uint16_t get_uint16_from_pc(); // Gets an unsigned 16-bit integer from the program counter
int16_t get_int16_from_pc(); // Gets a signed 16-bit integer from the program counter
uint8_t get_uint8_from_pc(); // Gets an unsigned 8-bit integer from the program counter
int8_t get_int8_from_pc(); // Gets a signed 8-bit integer from the program counter

/*
	Unconditional jump instructions
*/
void unconditional_jump(); // Jumps straight to specified address

/*
	Conditional relative jump instructions
*/
void c_relative_jump_to_e(bool condition); // Conditional jump to relative address
void NZ_relative_jump_to_e(); // Zero flag not set condition
void Z_relative_jump_to_e(); // Zero flag set condition
void NC_relative_jump_to_e(); // Carry flag not set condition
void C_relative_jump_to_e(); // Carry flag set condition

/*
	8-bit load instructions
*/
// Reads
void load_uint8_to_r(uint8_t* r); // Loads an unsigned 8-bit integer to some register
void load_rr_to_r(uint8_t* r, uint16_t* rr); // Loads the value from the address stored in register rr to the register r
void load_to_A_inc_HL(); // Loads the value from the address stored in the HL register to the A register and increments HL
void load_to_A_dec_HL(); // Loads the value from the address stored in the HL register to the A register and decrements HL
void load_to_A_from_FF_C(); // Loads the value from the address stored in the C register with FF as the high byte to the A register
void load_to_A_from_FF_n(); // Loads the value from the next immediate address with FF as the high byte to the A register

// Writes
void load_from_r_to_rr(uint8_t* r, uint16_t* rr); // Writes the 8-bit value contained in register r to the 16-bit address specified by register rr
void load_n_to_HL(); // Writes the immediate value from the program counter to the HL register
void load_from_A_inc_HL(); // Writes the value from the A register to the address stored in the HL register and increments HL register
void load_from_A_dec_HL(); // Writes the value from the A register to the address stored in the HL register and decrements HL register
void load_from_A_to_FF_C(); // Writes the value from the A register to a 16-bit address with FF as the high byte and the value of the C register as the low byte
void load_from_A_to_FF_n(); // Writes the value from the A register to a 16-bit address with FF as the high byte and the next immediate address as the low byte

// Reads + Writes
void load_r_from_r_prime(uint8_t* r, uint8_t* r_prime); // Loads the value in some register r prime to another register r

/*
	16-bit load instructions
*/
// Reads
void load_uint16_to_rr(uint16_t* rr); // Loads an unsigned 16-bit integer to some register rr

// Writes
void load_uint_16_from_SP(); // Loads an unsigned 16-bit integer from some the stack pointer to the next immediate 16-bit address

// Reads + Writes
void load_rr_from_rr_prime(uint16_t* rr, uint16_t* rr_prime); // Loads the value in some register rr prime to another register rr
void load_SP_plus_e_to_HL(); // Loads the value in the stack pointer + the signed value at the program counter to the HL register

/*
	8-bit decrement instructions
*/
void dec_uint8_from_r(uint8_t* r); // Decrements an unsigned 8-bit integer from some register

/*
	8-bit increment instructions
*/
void inc_uint8_from_r(uint8_t* r); // Increments an unsigned 8-bit integer from some register

/*
	AND instructions
*/
void and_r_with_A(uint8_t* r); // Performs an AND bitwise operation on the A register with another register and saves the result to A
void and_n_with_A(); // Performs an AND bitwise operation on the A register with the next value on the program counter and saves the result to A

/*
	OR instructions
*/
void or_r_with_A(uint8_t* r); // Performs an OR bitwise operation on the A register with another register and saves the result to A
void or_n_with_A(); // Performs an OR bitwise operation on the A register with the next value on the program counter and saves the result to A

/*
	XOR instructions
*/
void exclusive_or_A_to_r(uint8_t* r); // XOR comparison with A register to another register and saves result to A
void exclusive_or_A_to_n(); // Performs an XOR comparison on the A register with the next value on the program counter and saves the result to A

/*
	8-bit Add instructions
*/
void add_r_to_A(uint8_t* r); // Add value of A register to another register and saves result to A
void add_r_to_A_with_carry(uint8_t* r); // Add value of A register to another register with the carry flag and saves result to A
void add_n_to_A(); // Add value of A register to the next value on the program counter and saves result to A
void add_n_to_A_with_carry(); // Add value of A register to the next value on the program counter with the carry flag and saves result to A

/*
	Subtract instructions
*/
void sub_r_from_A(uint8_t* r); // Subtract value of A register from another register and saves result to A
void sub_r_from_A_with_carry(uint8_t* r); // Subtract value of A from another register with the carry flag and saves result to A
void sub_n_from_A(); // Sub value of A register from the next value on the program counter and saves result to A
void sub_n_from_A_with_carry(); // Sub value of A register from the next value on the program counter with the carry flag and saves result to A

/*
	Compare instructions
*/
void compare_r_with_A(uint8_t* r); // Functionally the same as sub_r_from_A but does not save the result to A
void compare_n_with_A(); // Functionally the same as sub_n_from_A but does not save the result to A

/*
	Interrupt flag instructions
*/
void enable_interrupts();
void disable_interrupts();