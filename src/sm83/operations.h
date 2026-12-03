#include <stdint.h>
#include <stdbool.h>

/*
	Miscellaneous instructions
*/
void no_operation(); // Passes a single clock tick
void halt(); // Halts CPU execution until an interrupt is triggered
void stop(); // Function intended to shift the GB to a "low power mode"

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
void unconditional_jump_to_HL(); // Jumps straight to the address specified by the HL register
void unconditional_relative_jump(); // Jumps to the immediate 8-bit value on the program counter added to the program counter address
void unconditional_return_from_function(); // Returns from a function back to the 16-bit address stored in the stack pointer 
void unconditional_return_from_interrupt(); // Returns from an interrupt function by calling unconditional_return_from_function and then re-enables interrupts

/*
	Conditional jump instructions
*/
void c_conditional_jump(bool condition); // Conditional jump to the absolute 16-bit address on the program counter (jumps if true)
void NZ_conditional_jump(); // Zero flag not set conditional jump
void Z_conditional_jump(); // Zero flag set conditional jump
void NC_conditional_jump(); // Carry flag not set conditional jump
void C_conditional_jump(); // Carry flag set conditional jump
void c_relative_jump_to_e(bool condition); // Conditional jump to relative address (jumps if true)
void NZ_relative_jump_to_e(); // Zero flag not set conditional relative jump
void Z_relative_jump_to_e(); // Zero flag set conditional relative jump
void NC_relative_jump_to_e(); // Carry flag not set conditional relative jump
void C_relative_jump_to_e(); // Carry flag set conditional relative jump
void c_return_from_function(bool condition); // Conditional return from function (returns if true)
void NZ_return_from_function(); // Zero flag not set conditional return
void Z_return_from_function(); // Zero flag set conditional return
void NC_return_from_function(); // Carry flag not set conditional return
void C_return_from_function(); // Carry flag set conditional return

/*
	Unconditional call instructions
*/
void call_function_nn(); // Unconditional function call to the next immediate address as specified by the values the program counter points to

/*
	Conditional call instructions
*/
void c_call_function_nn(bool condition); // Conditional function call to the next immediate address as specified by the values the program counter points to
void NZ_call_function_nn(); // Zero flag not set conditional call
void Z_call_function_nn(); // Zero flag set conditional call
void NC_call_function_nn(); // Carry flag not set conditional call
void C_call_function_nn(); // Carry flag set conditional call

/*
	Restart/Explicit call instructions
*/
void restart_from_n(uint8_t n); // Explicitly sets the program counter to a designated address with the 00 prefix
void restart_from_00(); // Sets program counter to 0x0000
void restart_from_08(); // Sets program counter to 0x0008
void restart_from_10(); // Sets program counter to 0x0010
void restart_from_18(); // Sets program counter to 0x0018
void restart_from_20(); // Sets program counter to 0x0020
void restart_from_28(); // Sets program counter to 0x0028
void restart_from_30(); // Sets program counter to 0x0030
void restart_from_38(); // Sets program counter to 0x0038

/*
	Stack instructions
*/
void pop_rr_from_stack(uint8_t* rr); // Pops the stack pointer and saves the result to the register rr (directly affects flags when writing to the AF register)
void push_rr_to_stack(uint8_t* rr); // Pushes the value from the 16-bit register rr to the stack pointer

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
void load_to_A_from_nn(); // Loads the value from the next immediate address pointed to by the program counter to the A register

// Writes
void load_from_r_to_rr(uint8_t* r, uint16_t* rr); // Writes the 8-bit value contained in register r to the 16-bit address specified by register rr
void load_n_to_HL(); // Writes the immediate value from the program counter to the HL register
void load_from_A_inc_HL(); // Writes the value from the A register to the address stored in the HL register and increments HL register
void load_from_A_dec_HL(); // Writes the value from the A register to the address stored in the HL register and decrements HL register
void load_from_A_to_FF_C(); // Writes the value from the A register to a 16-bit address with FF as the high byte and the value of the C register as the low byte
void load_from_A_to_FF_n(); // Writes the value from the A register to a 16-bit address with FF as the high byte and the next immediate address as the low byte

// Reads + Writes
void load_r_from_r_prime(uint8_t* r, uint8_t* r_prime); // Loads the value in some register r prime to another register r
void load_nn_from_A(); // Loads the data from the A register to the next immediate address value specified by the program counter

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
	8-bit increment instructions
*/
void inc_uint8_from_r(uint8_t* r); // Increments an unsigned 8-bit integer from some register r
void inc_uint8_at_HL(); // Increments the unsigned 8-bit integer which which the HL register is pointing at

/*
	8-bit decrement instructions
*/
void dec_uint8_from_r(uint8_t* r); // Decrements an unsigned 8-bit integer from some register r
void dec_uint8_at_HL(); // Decrements the unsigned 8-bit integer which which the HL register is pointing at

/*
	16-bit increment instructions
*/
void inc_uint16_from_rr(uint16_t* rr); // Increments an unsigned 16-bit integer from some register rr

/*
	16-bit decrement instructions
*/
void dec_uint16_from_rr(uint16_t* rr); // Decrements an unsigned 16-bit integer from some register rr

/*
	AND instructions
*/
void and_r_with_A(uint8_t* r); // Performs an AND bitwise operation on the A register with another register and saves the result to A
void and_n_with_A(); // Performs an AND bitwise operation on the A register with the next value on the program counter and saves the result to A
void and_HL_with_A(); // Performs an AND bitwise operation on the A register with the value of the address HL is pointed at. Saves result to A

/*
	OR instructions
*/
void or_r_with_A(uint8_t* r); // Performs an OR bitwise operation on the A register with another register and saves the result to A
void or_n_with_A(); // Performs an OR bitwise operation on the A register with the next value on the program counter and saves the result to A
void or_HL_with_A(); // Performs an OR bitwise operation on the A register with the value of the address HL is pointed at. Saves result to A

/*
	XOR instructions
*/
void exclusive_or_A_to_r(uint8_t* r); // XOR comparison with A register to another register and saves result to A
void exclusive_or_A_to_n(); // Performs an XOR comparison on the A register with the next value on the program counter and saves the result to A
void exclusive_or_HL_with_A(); // Performs an XOR bitwise operation on the A register with the value of the address HL is pointed at. Saves result to A

/*
	8-bit Add instructions
*/
void add_r_to_A(uint8_t* r); // Add value of A register to another register and saves result to A
void add_HL_to_A(); // Adds to the A register using the value of the address the HL register points to
void add_r_to_A_with_carry(uint8_t* r); // Add value of A register to another register with the carry flag and saves result to A
void add_HL_to_A_with_carry(); // Adds to the A register using the value of the address the HL register points to and the carry flag
void add_n_to_A(); // Add value of A register to the next value on the program counter and saves result to A
void add_n_to_A_with_carry(); // Add value of A register to the next value on the program counter with the carry flag and saves result to A

/*
	16-bit Add instructions
*/
void add_rr_to_HL(uint16_t* rr); // Add value of register rr to the value of HL and saves result to HL
void add_e_to_SP(); // Add value of the immediate 8-bit value from the program counter to the stack pointer and saves result to the stack pointer

/*
	Subtract instructions
*/
void sub_r_from_A(uint8_t* r); // Subtract value of A register from another register and saves result to A
void sub_HL_from_A(); // Subs from the A register using the value of the address the HL register points to
void sub_r_from_A_with_carry(uint8_t* r); // Subtract value of A from another register with the carry flag and saves result to A
void sub_HL_from_A_with_carry(); // Subs from the A register using the value of the address the HL register points to and the carry flag
void sub_n_from_A(); // Sub value of A register from the next value on the program counter and saves result to A
void sub_n_from_A_with_carry(); // Sub value of A register from the next value on the program counter with the carry flag and saves result to A
void complement_A(); // Sets the value of A register to it's complement (bit flip)

/*
	Compare instructions
*/
void compare_r_with_A(uint8_t* r); // Functionally the same as sub_r_from_A but does not save the result to A
void compare_n_with_A(); // Functionally the same as sub_n_from_A but does not save the result to A
void compare_HL_with_A(); // Functionally the same as sub_HL_from_A but does not save the result to A

/*
	Flag instructions
*/
void enable_interrupts(); // Enables the master interrupt flag (this takes one machine cycle)
void disable_interrupts(); // Disables the master interrupt flag (this takes one machine cycle)
void set_carry_flag_operation(); // Sets the carry flag and clears the subtract and half carry flags
void complement_carry_flag(); // Flips the carry flag and clears the subtract and half carry flags
void decimal_A_adjustment(); // Converts the hexidecimal representation of the A register to a decimal format

/*
	Bit shift/rotation instructions
*/
void cb_operation(); // Indicates that the following instruction on the program counter is a special instruction
void left_A_circular_bitshift(); // Performs a left circular bitshift on the A register. If bit 7 is set, the carry flag is also set
void right_A_circular_bitshift(); // Performs a right circular bitshift on the A register. If bit 0 is set, the carry flag is also set
void rotate_A_left(); // Rotates the A register to the left through the carry flag
void rotate_A_right(); // Rotates the A register to the right through the carry flag