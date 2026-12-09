#include <stdint.h>

// Flags
#ifndef SET_BIT_0
#define SET_BIT_0 (1 << 0)
#endif
#ifndef UNSET_BIT_0
#define UNSET_BIT_0 ~(1 << 0)
#endif

#ifndef SET_BIT_7
#define SET_BIT_7 (1 << 7)
#endif
#ifndef UNSET_BIT_7
#define UNSET_BIT_7 ~(1 << 7)
#endif

/*
	Rotation instructions
*/
void rotate_left_circular_r(uint8_t* r); // Performs a left circular bitshift through the carry flag at register r - the flag is updated with the bit at position 7 before the shift
void rotate_left_circular_rr(uint16_t* rr); // Performs a left circular bitshift through the carry flag at the value which register rr points to - the flag is updated with the bit at position 7 before the shift
void rotate_right_circular_r(uint8_t* r); // Performs a right circular bitshift through the carry flag at register r - the flag is updated with the bit at position 0 before the shift
void rotate_right_circular_rr(uint16_t* rr); // Performs a right circular bitshift through the carry flag at the value which register rr points to - the flag is updated with the bit at position 7 before the shift
void rotate_left_r(uint8_t* r); // Performs a left bitshift through the carry flag at register r - bit 7 becomes the carry flag and the carry flag becomes bit 0
void rotate_left_rr(uint16_t* rr); // Performs a left bitshift through the carry flag at the value which register rr points to - bit 7 becomes the carry flag and the carry flag becomes bit 0
void rotate_right_r(uint8_t* r); // Performs a right bitshift through the carry flag at register r - bit 7 becomes the carry flag and the carry flag becomes bit 0
void rotate_right_rr(uint16_t* rr); // Performs a right bitshift through the carry flag at the value which register rr points to - bit 0 becomes the carry flag and the carry flag becomes bit 7

/*
	Shift instructions
*/
void shift_left_arithmetic_r(uint8_t* r); // Performs a left bitshift at register r and sets the value of bit 0 to 0 - the carry flag becomes the old value of bit 7
void shift_left_arithmetic_rr(uint16_t* rr); // Performs a left bitshift at the value register rr points to and sets the value of bit 0 to 0 - the carry flag becomes the old value of bit 7
void shift_right_arithmetic_r(uint8_t* r); // Performs a right bitshift at register r and retains the value of bit 7 - the carry flag becomes the old value of bit 0
void shift_right_arithmetic_rr(uint16_t* rr); // Performs a right bitshift at the value register rr points to and retains the value of bit 7 - the carry flag becomes the old value of bit 0
void shift_right_logical_r(uint8_t* r); // Performs a logical right shift at register r, setting bit 7 to 0 and shifting bit 0 to the carry flag
void shift_right_logical_rr(uint16_t* rr); // Performs a logical right shift at the value register rr points to, setting bit 7 to 0 and shifting bit 0 to the carry flag
void swap_bits_r(uint8_t* r); // Swaps the higher and lower nibbles of register r
void swap_bits_rr(uint16_t* rr); // Swaps the higher and lower nibbles of the value register rr points to

/*
	Individual bit instructions
*/
void test_bit_n_r(uint8_t* r, uint8_t* n); // Checks whether a bit is set at the nth position at register r and sets the zero flag if it is not. The half carry flag is always set here
void test_bit_n_rr(uint8_t* n, uint16_t* rr); // Checks whether a bit is set at the nth position at the value register rr points to and sets the zero flag if it is not. The half carry flag is always set here
void reset_bit_n_r(uint8_t* r, uint8_t* n); // Sets the bit at the nth position at register r to 0
void reset_bit_n_rr(uint8_t* n, uint16_t* rr); // Sets the bit at the nth position at the value register rr points to to 0
void set_bit_n_r(uint8_t* r, uint8_t* n); // Sets the bit at the nth position at register r to 1
void set_bit_n_rr(uint8_t* n, uint16_t* rr); // Sets the bit at the nth position at the value register rr points to to 1