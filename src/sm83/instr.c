#include <stddef.h>
#include "instr.h"
#include "operations.h"
#include "operations_cb.h"
#include "registers.h"

uint8_t bit_position_0 = 0x00;
uint8_t bit_position_1 = 0x01;
uint8_t bit_position_2 = 0x02;
uint8_t bit_position_3 = 0x03;
uint8_t bit_position_4 = 0x04;
uint8_t bit_position_5 = 0x05;
uint8_t bit_position_6 = 0x06;
uint8_t bit_position_7 = 0x07;

const sm83_instruction instruction_set[256] = {
	/* 
		{Opcode, "Opcode name", length of instruction, function pointer, no. 8-bit args, no. 16-bit args, {8-bit args refs.}, {16-bit args refs.}}
	*/
	{0x00, "NOP", 1, no_operation, 0, 0, {NULL}, {NULL}}, //0x00
	{0x01, "LD BC,nn", 3, load_uint16_to_rr, 0, 1, {NULL}, {&registers.BC}}, //0x01
	{0x02, "LD (BC),A", 1, load_from_r_to_rr, 1, 1, {&registers.A}, {&registers.BC}}, //0x02
	{0x03, "INC BC", 1, inc_uint16_from_rr, 0, 1, {NULL}, {&registers.BC}}, //0x03
	{0x04, "INC B", 1, inc_uint8_from_r, 1, 0, {&registers.B}, {NULL}}, //0x04
	{0x05, "DEC B", 1, dec_uint8_from_r, 1, 0, {&registers.B}, {NULL}}, //0x05
	{0x06, "LD B,n", 2, load_uint8_to_r, 1, 0, {&registers.B}, {NULL}}, //0x06
	{0x07, "RLCA", 1, left_A_circular_bitshift, 0, 0, {NULL}, {NULL}}, //0x07
	{0x08, "LD (nn),SP", 3, load_uint_16_from_SP, 0, 0, {NULL}, {NULL}}, //0x08
	{0x09, "ADD HL,BC", 1, add_rr_to_HL, 0, 1, {NULL}, {&registers.BC}}, //0x09
	{0x0A, "LD A,(BC)", 1, load_rr_to_r, 1, 1, {&registers.A}, {&registers.BC}}, //0x0A
	{0x0B, "DEC BC", 1, dec_uint16_from_rr, 0, 1, {NULL}, {&registers.BC}}, //0x0B
	{0x0C, "INC C", 1, inc_uint8_from_r, 1, 0, {&registers.C}, {NULL}}, //0x0C
	{0x0D, "DEC C", 1, dec_uint8_from_r, 1, 0, {&registers.C}, {NULL}}, //0x0D
	{0x0E, "LD C,n", 2, load_uint8_to_r, 1, 0, {&registers.C}, {NULL}}, //0x0E
	{0x0F, "RRCA", 1, right_A_circular_bitshift, 0, 0, {NULL}, {NULL}}, //0x0F
	{0x10, "STOP", 1, stop, 0, 0, {NULL}, {NULL}}, //0x10
	{0x11, "LD DE,nn", 3, load_uint16_to_rr, 0, 1, {NULL}, {&registers.DE}}, //0x11
	{0x12, "LD (DE),A", 1, load_from_r_to_rr, 1, 1, {&registers.A}, {&registers.DE}}, //0x12
	{0x13, "INC DE", 1, inc_uint16_from_rr, 0, 1, {NULL}, {&registers.DE}}, //0x13
	{0x14, "INC D", 1, inc_uint8_from_r, 1, 0, {&registers.D}, {NULL}}, //0x14
	{0x15, "DEC D", 1, dec_uint8_from_r, 1, 0, {&registers.D}, {NULL}}, //0x15
	{0x16, "LD D,n", 2, load_uint8_to_r, 1, 0, {&registers.D}, {NULL}}, //0x16
	{0x17, "RLA", 1, rotate_A_left, 0, 0, {NULL}, {NULL}}, //0x17
	{0x18, "JR e", 2, unconditional_relative_jump, 0, 0, {NULL}, {NULL}}, //0x18
	{0x19, "ADD HL,DE", 1, add_rr_to_HL, 0, 1, {NULL}, {&registers.DE}}, //0x19
	{0x1A, "LD A,(DE)", 1, load_rr_to_r, 1, 1, {&registers.A}, {&registers.DE}}, //0x1A
	{0x1B, "DEC DE", 1, dec_uint16_from_rr, 0, 1, {NULL}, {&registers.DE}}, //0x1B
	{0x1C, "INC E", 1, inc_uint8_from_r, 1, 0, {&registers.E}, {NULL}}, //0x1C
	{0x1D, "DEC E", 1, dec_uint8_from_r, 1, 0, {&registers.E}, {NULL}}, //0x1D
	{0x1E, "LD E,n", 2, load_uint8_to_r, 1, 0, {&registers.E}, {NULL}}, //0x1E
	{0x1F, "RRA", 1, rotate_A_right, 0, 0, {NULL}, {NULL}}, //0x1F
	{0x20, "JR NZ,e", 2, NZ_relative_jump_to_e, 0, 0, {NULL}, {NULL}}, //0x20
	{0x21, "LD HL,nn", 3, load_uint16_to_rr, 0, 1, {NULL}, {&registers.HL}}, //0x21
	{0x22, "LD (HL+),A", 1, load_from_A_inc_HL, 0, 0, {NULL}, {NULL}}, //0x22
	{0x23, "INC HL", 1, inc_uint16_from_rr, 0, 1, {NULL}, {&registers.HL}}, //0x23
	{0x24, "INC H", 1, inc_uint8_from_r, 1, 0, {&registers.H}, {NULL}}, //0x24
	{0x25, "DEC H", 1, dec_uint8_from_r, 1, 0, {&registers.H}, {NULL}}, //0x25
	{0x26, "LD H,n", 2, load_uint8_to_r, 1, 0, {&registers.H}, {NULL}}, //0x26
	{0x27, "DAA", 1, decimal_A_adjustment, 0, 0, {NULL}, {NULL}}, //0x27
	{0x28, "JR Z,e", 2, Z_relative_jump_to_e, 0, 0, {NULL}, {NULL}}, //0x28
	{0x29, "ADD HL,HL", 1, add_rr_to_HL, 0, 1, {NULL}, {&registers.HL}}, //0x29
	{0x2A, "LD A(HL+)", 1, load_to_A_inc_HL, 0, 0, {NULL}, {NULL}}, //0x2A
	{0x2B, "DEC HL", 1, dec_uint16_from_rr, 0, 1, {NULL}, {&registers.HL}}, //0x2B
	{0x2C, "INC L", 1, inc_uint8_from_r, 1, 0, {&registers.L}, {NULL}}, //0x2C
	{0x2D, "DEC L", 1, dec_uint8_from_r, 1, 0, {&registers.L}, {NULL}}, //0x2D
	{0x2E, "LD L,n", 2, load_uint8_to_r, 1, 0, {&registers.L}, {NULL}}, //0x2E
	{0x2F, "CPL", 1, complement_A, 0, 0, {NULL}, {NULL}}, //0x2F
	{0x30, "JR NC,e", 2, NC_relative_jump_to_e, 0, 0, {NULL}, {NULL}}, //0x30
	{0x31, "LD SP,nn", 3, load_uint16_to_rr, 0, 1, {NULL}, {&registers.SP}}, //0x31
	{0x32, "LD (HL-),A", 1, load_from_A_dec_HL, 0, 1, {NULL}, {NULL}}, //0x32
	{0x33, "INC SP", 1, inc_uint16_from_rr, 0, 1, {NULL}, {&registers.SP}}, //0x33
	{0x34, "INC (HL)", 1, inc_uint8_at_HL, 0, 0, {NULL}, {NULL}}, //0x34
	{0x35, "DEC (HL)", 1, dec_uint8_at_HL, 0, 0, {NULL}, {NULL}}, //0x35
	{0x36, "LD (HL),n", 2, load_n_to_HL, 0, 0, {NULL}, {NULL}}, //0x36
	{0x37, "SCF", 1, set_carry_flag_operation, 0, 0, {NULL}, {NULL}}, //0x37
	{0x38, "JR C,e", 2, C_relative_jump_to_e, 0, 0, {NULL}, {NULL}}, //0x38
	{0x39, "ADD HL,SP", 1, add_rr_to_HL, 0, 1, {NULL}, {&registers.SP}}, //0x39
	{0x3A, "LD A,(HL-)", 1, load_to_A_dec_HL, 0, 0, {NULL}, {NULL}}, //0x3A
	{0x3B, "DEC SP", 1, dec_uint16_from_rr, 0, 1, {NULL}, {&registers.SP}}, //0x3B
	{0x3C, "INC A", 1, inc_uint8_from_r, 1, 0, {&registers.A}, {NULL}}, //0x3C
	{0x3D, "DEC A", 1, dec_uint8_from_r, 1, 0, {&registers.A}, {NULL}}, //0x3D
	{0x3E, "LD A,n", 2, load_uint8_to_r, 1, 0, {&registers.A}, {NULL}}, //0x3E
	{0x3F, "CCF", 1, complement_carry_flag, 0, 0, {NULL}, {NULL}}, //0x3F
	{0x40, "LD B,B", 1, load_r_from_r_prime, 2, 0, {&registers.B, &registers.B}, {NULL}}, //0x40
	{0x41, "LD B,C", 1, load_r_from_r_prime, 2, 0, {&registers.B, &registers.C}, {NULL}}, //0x41
	{0x42, "LD B,D", 1, load_r_from_r_prime, 2, 0, {&registers.B, &registers.D}, {NULL}}, //0x42
	{0x43, "LD B,E", 1, load_r_from_r_prime, 2, 0, {&registers.B, &registers.E}, {NULL}}, //0x43
	{0x44, "LD B,H", 1, load_r_from_r_prime, 2, 0, {&registers.B, &registers.H}, {NULL}}, //0x44
	{0x45, "LD B,L", 1, load_r_from_r_prime, 2, 0, {&registers.B, &registers.L}, {NULL}}, //0x45
	{0x46, "LD B,(HL)", 1, load_rr_to_r, 1, 1, {&registers.B}, {&registers.HL}}, //0x46
	{0x47, "LD B,A", 1, load_r_from_r_prime, 2, 0, {&registers.B, &registers.A}, {NULL}}, //0x47
	{0x48, "LD C,B", 1, load_r_from_r_prime, 2, 0, {&registers.C, &registers.B}, {NULL}}, //0x48
	{0x49, "LD C,C", 1, load_r_from_r_prime, 2, 0, {&registers.C, &registers.C}, {NULL}}, //0x49
	{0x4A, "LD C,D", 1, load_r_from_r_prime, 2, 0, {&registers.C, &registers.D}, {NULL}}, //0x4A
	{0x4B, "LD C,E", 1, load_r_from_r_prime, 2, 0, {&registers.C, &registers.E}, {NULL}}, //0x4B
	{0x4C, "LD C,H", 1, load_r_from_r_prime, 2, 0, {&registers.C, &registers.H}, {NULL}}, //0x4C
	{0x4D, "LD C,L", 1, load_r_from_r_prime, 2, 0, {&registers.C, &registers.L}, {NULL}}, //0x4D
	{0x4E, "LD C,(HL)", 1, load_rr_to_r, 1, 1, {&registers.C}, {&registers.HL}}, //0x4E
	{0x4F, "LD C,A", 1, load_r_from_r_prime, 2, 0, {&registers.C, &registers.A}, {NULL}}, //0x4F
	{0x50, "LD D,B", 1, load_r_from_r_prime, 2, 0, {&registers.D, &registers.B}, {NULL}}, //0x50
	{0x51, "LD D,C", 1, load_r_from_r_prime, 2, 0, {&registers.D, &registers.C}, {NULL}}, //0x51
	{0x52, "LD D,D", 1, load_r_from_r_prime, 2, 0, {&registers.D, &registers.D}, {NULL}}, //0x52
	{0x53, "LD D,E", 1, load_r_from_r_prime, 2, 0, {&registers.D, &registers.E}, {NULL}}, //0x53
	{0x54, "LD D,H", 1, load_r_from_r_prime, 2, 0, {&registers.D, &registers.H}, {NULL}}, //0x54
	{0x55, "LD D,L", 1, load_r_from_r_prime, 2, 0, {&registers.D, &registers.L}, {NULL}}, //0x55
	{0x56, "LD D,(HL)", 1, load_rr_to_r, 1, 1, {&registers.D}, {&registers.HL}}, //0x56
	{0x57, "LD D,A", 1, load_r_from_r_prime, 2, 0, {&registers.D, &registers.A}, {NULL}}, //0x57
	{0x58, "LD E,B", 1, load_r_from_r_prime, 2, 0, {&registers.E, &registers.B}, {NULL}}, //0x58
	{0x59, "LD E,C", 1, load_r_from_r_prime, 2, 0, {&registers.E, &registers.C}, {NULL}}, //0x59
	{0x5A, "LD E,D", 1, load_r_from_r_prime, 2, 0, {&registers.E, &registers.D}, {NULL}}, //0x5A
	{0x5B, "LD E,E", 1, load_r_from_r_prime, 2, 0, {&registers.E, &registers.E}, {NULL}}, //0x5B
	{0x5C, "LD E,H", 1, load_r_from_r_prime, 2, 0, {&registers.E, &registers.H}, {NULL}}, //0x5C
	{0x5D, "LD E,L", 1, load_r_from_r_prime, 2, 0, {&registers.E, &registers.L}, {NULL}}, //0x5D
	{0x5E, "LD E,(HL)", 1, load_rr_to_r, 1, 1, {&registers.E}, {&registers.HL}}, //0x5E
	{0x5F, "LD E,A", 1, load_r_from_r_prime, 2, 0, {&registers.E, &registers.A}, {NULL}}, //0x5F
	{0x60, "LD H,B", 1, load_r_from_r_prime, 2, 0, {&registers.H, &registers.B}, {NULL}}, //0x60
	{0x61, "LD H,C", 1, load_r_from_r_prime, 2, 0, {&registers.H, &registers.C}, {NULL}}, //0x61
	{0x62, "LD H,D", 1, load_r_from_r_prime, 2, 0, {&registers.H, &registers.D}, {NULL}}, //0x62
	{0x63, "LD H,E", 1, load_r_from_r_prime, 2, 0, {&registers.H, &registers.E}, {NULL}}, //0x63
	{0x64, "LD H,H", 1, load_r_from_r_prime, 2, 0, {&registers.H, &registers.H}, {NULL}}, //0x64
	{0x65, "LD H,L", 1, load_r_from_r_prime, 2, 0, {&registers.H, &registers.L}, {NULL}}, //0x65
	{0x66, "LD H,(HL)", 1, load_rr_to_r, 1, 1, {&registers.H}, {&registers.HL}}, //0x66
	{0x67, "LD H,A", 1, load_r_from_r_prime, 2, 0, {&registers.H, &registers.A}, {NULL}}, //0x67
	{0x68, "LD L,B", 1, load_r_from_r_prime, 2, 0, {&registers.L, &registers.B}, {NULL}}, //0x68
	{0x69, "LD L,C", 1, load_r_from_r_prime, 2, 0, {&registers.L, &registers.C}, {NULL}}, //0x69
	{0x6A, "LD L,D", 1, load_r_from_r_prime, 2, 0, {&registers.L, &registers.D}, {NULL}}, //0x6A
	{0x6B, "LD L,E", 1, load_r_from_r_prime, 2, 0, {&registers.L, &registers.E}, {NULL}}, //0x6B
	{0x6C, "LD L,H", 1, load_r_from_r_prime, 2, 0, {&registers.L, &registers.H}, {NULL}}, //0x6C
	{0x6D, "LD L,L", 1, load_r_from_r_prime, 2, 0, {&registers.L, &registers.L}, {NULL}}, //0x6D
	{0x6E, "LD L,(HL)", 1, load_rr_to_r, 1, 1, {&registers.L}, {&registers.HL}}, //0x6E
	{0x6F, "LD L,A", 1, load_r_from_r_prime, 2, 0, {&registers.L, &registers.A}, {NULL}}, //0x6F
	{0x70, "LD (HL),B", 1, load_from_r_to_rr, 1, 1, {&registers.B}, {&registers.HL}}, //0x70
	{0x71, "LD (HL),C", 1, load_from_r_to_rr, 1, 1, {&registers.C}, {&registers.HL}}, //0x71
	{0x72, "LD (HL),D", 1, load_from_r_to_rr, 1, 1, {&registers.D}, {&registers.HL}}, //0x72
	{0x73, "LD (HL),E", 1, load_from_r_to_rr, 1, 1, {&registers.E}, {&registers.HL}}, //0x73
	{0x74, "LD (HL),H", 1, load_from_r_to_rr, 1, 1, {&registers.H}, {&registers.HL}}, //0x74
	{0x75, "LD (HL),L", 1, load_from_r_to_rr, 1, 1, {&registers.L}, {&registers.HL}}, //0x75
	{0x76, "HALT", 1, halt, 0, 0, {NULL}, {NULL}}, //0x76
	{0x77, "LD (HL),A", 1, load_from_r_to_rr, 1, 1, {&registers.A}, {&registers.HL}}, //0x77
	{0x78, "LD A,B", 1, load_r_from_r_prime, 2, 0, {&registers.A, &registers.B}, {NULL}}, //0x78
	{0x79, "LD A,C", 1, load_r_from_r_prime, 2, 0, {&registers.A, &registers.C}, {NULL}}, //0x79
	{0x7A, "LD A,D", 1, load_r_from_r_prime, 2, 0, {&registers.A, &registers.D}, {NULL}}, //0x7A
	{0x7B, "LD A,E", 1, load_r_from_r_prime, 2, 0, {&registers.A, &registers.E}, {NULL}}, //0x7B
	{0x7C, "LD A,H", 1, load_r_from_r_prime, 2, 0, {&registers.A, &registers.H}, {NULL}}, //0x7C
	{0x7D, "LD A,L", 1, load_r_from_r_prime, 2, 0, {&registers.A, &registers.L}, {NULL}}, //0x7D
	{0x7E, "LD A,(HL)", 1, load_rr_to_r, 1, 1, {&registers.A}, {&registers.HL}}, //0x7E
	{0x7F, "LD A,A", 1, load_r_from_r_prime, 2, 0, {&registers.A, &registers.A}, {NULL}}, //0x7F
	{0x80, "ADD B", 1, add_r_to_A, 1, 0, {&registers.B}, {NULL}}, //0x80
	{0x81, "ADD C", 1, add_r_to_A, 1, 0, {&registers.C}, {NULL}}, //0x81
	{0x82, "ADD D", 1, add_r_to_A, 1, 0, {&registers.D}, {NULL}}, //0x82
	{0x83, "ADD E", 1, add_r_to_A, 1, 0, {&registers.E}, {NULL}}, //0x83
	{0x84, "ADD H", 1, add_r_to_A, 1, 0, {&registers.H}, {NULL}}, //0x84
	{0x85, "ADD L", 1, add_r_to_A, 1, 0, {&registers.L}, {NULL}}, //0x85
	{0x86, "ADD (HL)", 1, add_HL_to_A, 0, 0, {NULL}, {NULL}}, //0x86
	{0x87, "ADD A", 1, add_r_to_A, 1, 0, {&registers.A}, {NULL}}, //0x87
	{0x88, "ADC B", 1, add_r_to_A_with_carry, 1, 0, {&registers.B}, {NULL}}, //0x88
	{0x89, "ADC C", 1, add_r_to_A_with_carry, 1, 0, {&registers.C}, {NULL}}, //0x89
	{0x8A, "ADC D", 1, add_r_to_A_with_carry, 1, 0, {&registers.D}, {NULL}}, //0x8A
	{0x8B, "ADC E", 1, add_r_to_A_with_carry, 1, 0, {&registers.E}, {NULL}}, //0x8B
	{0x8C, "ADC H", 1, add_r_to_A_with_carry, 1, 0, {&registers.H}, {NULL}}, //0x8C
	{0x8D, "ADC L", 1, add_r_to_A_with_carry, 1, 0, {&registers.L}, {NULL}}, //0x8D
	{0x8E, "ADC (HL)", 1, add_HL_to_A_with_carry, 0, 0, {NULL}, {NULL}}, //0x8E
	{0x8F, "ADC A", 1, add_r_to_A_with_carry, 1, 0, {&registers.A}, {NULL}}, //0x8F
	{0x90, "SUB B", 1, sub_r_from_A, 1, 0, {&registers.B}, {NULL}}, //0x90
	{0x91, "SUB C", 1, sub_r_from_A, 1, 0, {&registers.C}, {NULL}}, //0x91
	{0x92, "SUB D", 1, sub_r_from_A, 1, 0, {&registers.D}, {NULL}}, //0x92
	{0x93, "SUB E", 1, sub_r_from_A, 1, 0, {&registers.E}, {NULL}}, //0x93
	{0x94, "SUB H", 1, sub_r_from_A, 1, 0, {&registers.H}, {NULL}}, //0x94
	{0x95, "SUB L", 1, sub_r_from_A, 1, 0, {&registers.L}, {NULL}}, //0x95
	{0x96, "SUB (HL)", 1, sub_HL_from_A, 0, 0, {NULL}, {NULL}}, //0x96
	{0x97, "SUB A", 1, sub_r_from_A, 1, 0, {&registers.A}, {NULL}}, //0x97
	{0x98, "SBC B", 1, sub_r_from_A_with_carry, 1, 0, {&registers.B}, {NULL}}, //0x98
	{0x99, "SBC C", 1, sub_r_from_A_with_carry, 1, 0, {&registers.C}, {NULL}}, //0x99
	{0x9A, "SBC D", 1, sub_r_from_A_with_carry, 1, 0, {&registers.D}, {NULL}}, //0x9A
	{0x9B, "SBC E", 1, sub_r_from_A_with_carry, 1, 0, {&registers.E}, {NULL}}, //0x9B
	{0x9C, "SBC H", 1, sub_r_from_A_with_carry, 1, 0, {&registers.H}, {NULL}}, //0x9C
	{0x9D, "SBC L", 1, sub_r_from_A_with_carry, 1, 0, {&registers.L}, {NULL}}, //0x9D
	{0x9E, "SBC (HL)", 1, sub_HL_from_A_with_carry, 0, 0, {NULL}, {NULL}}, //0x9E
	{0x9F, "SBC A", 1, sub_r_from_A_with_carry, 1, 0, {&registers.A}, {NULL}}, //0x9F
	{0xA0, "AND B", 1, and_r_with_A, 1, 0, {&registers.B}, {NULL}}, //0xA0
	{0xA1, "AND C", 1, and_r_with_A, 1, 0, {&registers.C}, {NULL}}, //0xA1
	{0xA2, "AND D", 1, and_r_with_A, 1, 0, {&registers.D}, {NULL}}, //0xA2
	{0xA3, "AND E", 1, and_r_with_A, 1, 0, {&registers.E}, {NULL}}, //0xA3
	{0xA4, "AND H", 1, and_r_with_A, 1, 0, {&registers.H}, {NULL}}, //0xA4
	{0xA5, "AND L", 1, and_r_with_A, 1, 0, {&registers.L}, {NULL}}, //0xA5
	{0xA6, "AND (HL)", 1, and_HL_with_A, 0, 0, {NULL}, {NULL}}, //0xA6
	{0xA7, "AND A", 1, and_r_with_A, 1, 0, {&registers.A}, {NULL}}, //0xA7
	{0xA8, "XOR B", 1, exclusive_or_A_to_r, 1, 0, {&registers.B}, {NULL}}, //0xA8
	{0xA9, "XOR C", 1, exclusive_or_A_to_r, 1, 0, {&registers.C}, {NULL}}, //0xA9
	{0xAA, "XOR D", 1, exclusive_or_A_to_r, 1, 0, {&registers.D}, {NULL}}, //0xAA
	{0xAB, "XOR E", 1, exclusive_or_A_to_r, 1, 0, {&registers.E}, {NULL}}, //0xAB
	{0xAC, "XOR H", 1, exclusive_or_A_to_r, 1, 0, {&registers.H}, {NULL}}, //0xAC
	{0xAD, "XOR L", 1, exclusive_or_A_to_r, 1, 0, {&registers.L}, {NULL}}, //0xAD
	{0xAE, "XOR (HL)", 1, exclusive_or_HL_with_A, 0, 0, {NULL}, {NULL}}, //0xAE
	{0xAF, "XOR A", 1, exclusive_or_A_to_r, 1, 0, {&registers.A}, {NULL}}, //0xAF
	{0xB0, "OR B", 1, or_r_with_A, 1, 0, {&registers.B}, {NULL}}, //0xB0
	{0xB1, "OR C", 1, or_r_with_A, 1, 0, {&registers.C}, {NULL}}, //0xB1
	{0xB2, "OR D", 1, or_r_with_A, 1, 0, {&registers.D}, {NULL}}, //0xB2
	{0xB3, "OR E", 1, or_r_with_A, 1, 0, {&registers.E}, {NULL}}, //0xB3
	{0xB4, "OR H", 1, or_r_with_A, 1, 0, {&registers.H}, {NULL}}, //0xB4
	{0xB5, "OR L", 1, or_r_with_A, 1, 0, {&registers.L}, {NULL}}, //0xB5
	{0xB6, "OR (HL)", 1, or_HL_with_A, 0, 0, {NULL}, {NULL}}, //0xB6
	{0xB7, "OR A", 1, or_r_with_A, 1, 0, {&registers.A}, {NULL}}, //0xB7
	{0xB8, "CP B", 1, compare_r_with_A, 1, 0, {&registers.B}, {NULL}}, //0xB8
	{0xB9, "CP C", 1, compare_r_with_A, 1, 0, {&registers.C}, {NULL}}, //0xB9
	{0xBA, "CP D", 1, compare_r_with_A, 1, 0, {&registers.D}, {NULL}}, //0xBA
	{0xBB, "CP E", 1, compare_r_with_A, 1, 0, {&registers.E}, {NULL}}, //0xBB
	{0xBC, "CP H", 1, compare_r_with_A, 1, 0, {&registers.H}, {NULL}}, //0xBC
	{0xBD, "CP L", 1, compare_r_with_A, 1, 0, {&registers.L}, {NULL}}, //0xBD
	{0xBE, "CP (HL)", 1, compare_HL_with_A, 0, 0, {NULL}, {NULL}}, //0xBE
	{0xBF, "CP A", 1, compare_r_with_A, 1, 0, {&registers.A}, {NULL}}, //0xBF
	{0xC0, "RET NZ", 1, NZ_return_from_function, 0, 0, {NULL}, {NULL}}, //0xC0
	{0xC1, "POP BC", 1, pop_rr_from_stack, 0, 1, {NULL}, {&registers.BC}}, //0xC1
	{0xC2, "JP NZ,nn", 3, NZ_conditional_jump, 0, 0, {NULL}, {NULL}}, //0xC2
	{0xC3, "JP nn", 3, unconditional_jump, 0, 0, {NULL}, {NULL}}, //0xC3
	{0xC4, "CALL NZ,nn", 3, NZ_call_function_nn, 0, 0, {NULL}, {NULL}}, //0xC4
	{0xC5, "PUSH BC", 1, push_rr_to_stack, 0, 1, {NULL}, {&registers.BC}}, //0xC5
	{0xC6, "ADD n", 2, add_n_to_A, 0, 0, {NULL}, {NULL}}, //0xC6
	{0xC7, "RST 0x00", 1, restart_from_00, 0, 0, {NULL}, {NULL}}, //0xC7
	{0xC8, "RET Z", 1, Z_return_from_function, 0, 0, {NULL}, {NULL}}, //0xC8
	{0xC9, "RET", 1, unconditional_return_from_function, 0, 0, {NULL}, {NULL}}, //0xC9
	{0xCA, "JP Z,nn", 3, Z_conditional_jump, 0, 0, {NULL}, {NULL}}, //0xCA
	{0xCB, "CB op", 1, cb_operation, 0, 0, {NULL}, {NULL}}, //0xCB
	{0xCC, "CALL Z,nn", 3, Z_call_function_nn, 0, 0, {NULL}, {NULL}}, //0xCC
	{0xCD, "CALL nn", 3, call_function_nn, 0, 0, {NULL}, {NULL}}, //0xCD
	{0xCE, "ADC n", 2, add_n_to_A_with_carry, 0, 0, {NULL}, {NULL}}, //0xCE
	{0xCF, "RST 0x08", 1, restart_from_08, 0, 0, {NULL}, {NULL}}, //0xCF
	{0xD0, "RET NC", 1, NC_return_from_function, 0, 0, {NULL}, {NULL}}, //0xD0
	{0xD1, "POP DE", 1, pop_rr_from_stack, 0, 1, {NULL}, {&registers.DE}}, //0xD1
	{0xD2, "JP NC,nn", 3, NC_conditional_jump, 0, 0, {NULL}, {NULL}}, //0xD2
	{0xD3, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xD3
	{0xD4, "CALL NC,nn", 3, NC_call_function_nn, 0, 0, {NULL}, {NULL}}, //0xD4
	{0xD5, "PUSH DE", 1, push_rr_to_stack, 0, 1, {NULL}, {&registers.DE}}, //0xD5
	{0xD6, "SUB n", 2, sub_n_from_A, 0, 0, {NULL}, {NULL}}, //0xD6
	{0xD7, "RST 0x10", 1, restart_from_10, 0, 0, {NULL}, {NULL}}, //0xD7
	{0xD8, "RET C", 1, C_return_from_function, 0, 0, {NULL}, {NULL}}, //0xD8
	{0xD9, "RETI", 1, unconditional_return_from_interrupt, 0, 0, {NULL}, {NULL}}, //0xD9
	{0xDA, "JP C,nn", 3, C_conditional_jump, 0, 0, {NULL}, {NULL}}, //0xDA
	{0xDB, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xDB
	{0xDC, "CALL C,nn", 3, C_call_function_nn, 0, 0, {NULL}, {NULL}}, //0xDC
	{0xDD, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xDD
	{0xDE, "SBC n", 2, sub_n_from_A_with_carry, 0, 0, {NULL}, {NULL}}, //0xDE
	{0xDF, "RST 0x18", 1, restart_from_18, 0, 0, {NULL}, {NULL}}, //0xDF
	{0xE0, "LDH (n),A", 2, load_from_A_to_FF_n, 0, 0, {NULL}, {NULL}}, //0xE0
	{0xE1, "POP HL", 1, pop_rr_from_stack, 0, 1, {NULL}, {&registers.HL}}, //0xE1
	{0xE2, "LDH (C),A", 1, load_from_A_to_FF_C, 0, 0, {NULL}, {NULL}}, //0xE2
	{0xE3, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xE3
	{0xE4, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xE4
	{0xE5, "PUSH HL", 1, push_rr_to_stack, 0, 1, {NULL}, {&registers.HL}}, //0xE5
	{0xE6, "AND n", 2, and_n_with_A, 0, 0, {NULL}, {NULL}}, //0xE6
	{0xE7, "RST 0x20", 1, restart_from_20, 0, 0, {NULL}, {NULL}}, //0xE7
	{0xE8, "ADD SP,e", 2, add_e_to_SP, 0, 0, {NULL}, {NULL}}, //0xE8
	{0xE9, "JP HL", 1, unconditional_jump_to_HL, 0, 0, {NULL}, {NULL}}, //0xE9
	{0xEA, "LD (nn),A", 3, load_nn_from_A, 0, 0, {NULL}, {NULL}}, //0xEA
	{0xEB, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xEB
	{0xEC, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xEC
	{0xED, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xED
	{0xEE, "XOR  n", 2, exclusive_or_A_to_n, 0, 0, {NULL}, {NULL}}, //0xEE
	{0xEF, "RST 0x28", 1, restart_from_28, 0, 0, {NULL}, {NULL}}, //0xEF
	{0xF0, "LDH A,(n)", 2, load_to_A_from_FF_n, 0, 0, {NULL}, {NULL}}, //0xF0
	{0xF1, "POP AF", 1, pop_rr_from_stack, 0, 1, {NULL}, {&registers.AF}}, //0xF1
	{0xF2, "LDH A,(C)", 1, load_to_A_from_FF_C, 0, 0, {NULL}, {NULL}}, //0xF2
	{0xF3, "DI", 1, disable_interrupts, 0, 0, {NULL}, {NULL}}, //0xF3
	{0xF4, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xF4
	{0xF5, "PUSH AF", 1, push_rr_to_stack, 0, 1, {NULL}, {&registers.AF}}, //0xF5
	{0xF6, "OR n", 2, or_n_with_A, 0, 0, {NULL}, {NULL}}, //0xF6
	{0xF7, "RST 0x30", 1, restart_from_30, 0, 0, {NULL}, {NULL}}, //0xF7
	{0xF8, "LD HL,SP+e", 2, load_SP_plus_e_to_HL, 0, 0, {NULL}, {NULL}}, //0xF8
	{0xF9, "LD SP,HL", 1, load_rr_from_rr_prime, 0, 2, {NULL}, {&registers.SP, &registers.HL}}, //0xF9
	{0xFA, "LD A,(nn)", 3, load_to_A_from_nn, 0, 0, {NULL}, {NULL}}, //0xFA
	{0xFB, "EI", 1, enable_interrupts, 0, 0, {NULL}, {NULL}}, //0xFB
	{0xFC, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xFC
	{0xFD, "UNDEF", 0, NULL, 0, 0, {NULL}, {NULL}}, //0xFD
	{0xFE, "CP n", 2, compare_n_with_A, 0, 0, {NULL}, {NULL}}, //0xFE
	{0xFF, "RST 0x38", 1, restart_from_38, 0, 0, {NULL}, {NULL}} //0xFF
};

const sm83_instruction cb_instruction_set[256] = {
	/*
		{Opcode, "Opcode name", length of instruction, function pointer, no. 8-bit args, no. 16-bit args, {8-bit args refs.}, {16-bit args refs.}}
	*/
	{0x00, "RLC B", 1, rotate_left_circular_r, 1, 0, {&registers.B}, {NULL}}, //0x00
	{0x01, "RLC C", 1, rotate_left_circular_r, 1, 0, {&registers.C}, {NULL}}, //0x01
	{0x02, "RLC D", 1, rotate_left_circular_r, 1, 0, {&registers.D}, {NULL}}, //0x02
	{0x03, "RLC E", 1, rotate_left_circular_r, 1, 0, {&registers.E}, {NULL}}, //0x03
	{0x04, "RLC H", 1, rotate_left_circular_r, 1, 0, {&registers.H}, {NULL}}, //0x04
	{0x05, "RLC L", 1, rotate_left_circular_r, 1, 0, {&registers.L}, {NULL}}, //0x05
	{0x06, "RLC (HL)", 1, rotate_left_circular_rr, 0, 1, {NULL}, {&registers.HL}}, //0x06
	{0x07, "RLC A", 1, rotate_left_circular_r, 1, 0, {&registers.A}, {NULL}}, //0x07
	{0x08, "RRC B", 1, rotate_right_circular_r, 1, 0, {&registers.B}, {NULL}}, //0x08
	{0x09, "RRC C", 1, rotate_right_circular_r, 1, 0, {&registers.C}, {NULL}}, //0x09
	{0x0A, "RRC D", 1, rotate_right_circular_r, 1, 0, {&registers.D}, {NULL}}, //0x0A
	{0x0B, "RRC E", 1, rotate_right_circular_r, 1, 0, {&registers.E}, {NULL}}, //0x0B
	{0x0C, "RRC H", 1, rotate_right_circular_r, 1, 0, {&registers.H}, {NULL}}, //0x0C
	{0x0D, "RRC L", 1, rotate_right_circular_r, 1, 0, {&registers.L}, {NULL}}, //0x0D
	{0x0E, "RRC (HL)", 1, rotate_right_circular_rr, 0, 1, {NULL}, {&registers.HL}}, //0x0E
	{0x0F, "RRC A", 1, rotate_right_circular_r, 1, 0, {&registers.A}, {NULL}}, //0x0F
	{0x10, "RL B", 1, rotate_left_r, 1, 0, {&registers.B}, {NULL}}, //0x10
	{0x11, "RL C", 1, rotate_left_r, 1, 0, {&registers.C}, {NULL}}, //0x11
	{0x12, "RL D", 1, rotate_left_r, 1, 0, {&registers.D}, {NULL}}, //0x12
	{0x13, "RL E", 1, rotate_left_r, 1, 0, {&registers.E}, {NULL}}, //0x13
	{0x14, "RL H", 1, rotate_left_r, 1, 0, {&registers.H}, {NULL}}, //0x14
	{0x15, "RL L", 1, rotate_left_r, 1, 0, {&registers.L}, {NULL}}, //0x15
	{0x16, "RL (HL)", 1, rotate_left_rr, 0, 1, {NULL}, {&registers.HL}}, //0x16
	{0x17, "RL A", 1, rotate_left_r, 1, 0, {&registers.A}, {NULL}}, //0x17
	{0x18, "RR B", 1, rotate_right_r, 1, 0, {&registers.B}, {NULL}}, //0x18
	{0x19, "RR C", 1, rotate_right_r, 1, 0, {&registers.C}, {NULL}}, //0x19
	{0x1A, "RR D", 1, rotate_right_r, 1, 0, {&registers.D}, {NULL}}, //0x1A
	{0x1B, "RR E", 1, rotate_right_r, 1, 0, {&registers.E}, {NULL}}, //0x1B
	{0x1C, "RR H", 1, rotate_right_r, 1, 0, {&registers.H}, {NULL}}, //0x1C
	{0x1D, "RR L", 1, rotate_right_r, 1, 0, {&registers.L}, {NULL}}, //0x1D
	{0x1E, "RR (HL)", 1, rotate_right_rr, 0, 1, {NULL}, {&registers.HL}}, //0x1E
	{0x1F, "RR A", 1, rotate_right_r, 1, 0, {&registers.A}, {NULL}}, //0x1F
	{0x20, "SLA B", 1, shift_left_arithmetic_r, 1, 0, {&registers.B}, {NULL}}, //0x20
	{0x21, "SLA C", 1, shift_left_arithmetic_r, 1, 0, {&registers.C}, {NULL}}, //0x21
	{0x22, "SLA D", 1, shift_left_arithmetic_r, 1, 0, {&registers.D}, {NULL}}, //0x22
	{0x23, "SLA E", 1, shift_left_arithmetic_r, 1, 0, {&registers.E}, {NULL}}, //0x23
	{0x24, "SLA H", 1, shift_left_arithmetic_r, 1, 0, {&registers.H}, {NULL}}, //0x24
	{0x25, "SLA L", 1, shift_left_arithmetic_r, 1, 0, {&registers.L}, {NULL}}, //0x25
	{0x26, "SLA (HL)", 1, shift_left_arithmetic_rr, 0, 1, {NULL}, {&registers.HL}}, //0x26
	{0x27, "SLA A", 1, shift_left_arithmetic_r, 1, 0, {&registers.A}, {NULL}}, //0x27
	{0x28, "SRA B", 1, shift_right_arithmetic_r, 1, 0, {&registers.B}, {NULL}}, //0x28
	{0x29, "SRA C", 1, shift_right_arithmetic_r, 1, 0, {&registers.C}, {NULL}}, //0x29
	{0x2A, "SRA D", 1, shift_right_arithmetic_r, 1, 0, {&registers.D}, {NULL}}, //0x2A
	{0x2B, "SRA E", 1, shift_right_arithmetic_r, 1, 0, {&registers.E}, {NULL}}, //0x2B
	{0x2C, "SRA H", 1, shift_right_arithmetic_r, 1, 0, {&registers.H}, {NULL}}, //0x2C
	{0x2D, "SRA L", 1, shift_right_arithmetic_r, 1, 0, {&registers.L}, {NULL}}, //0x2D
	{0x2E, "SRA (HL)", 1, shift_right_arithmetic_rr, 0, 1, {NULL}, {&registers.HL}}, //0x2E
	{0x2F, "SRA A", 1, shift_right_arithmetic_r, 1, 0, {&registers.A}, {NULL}}, //0x2F
	{0x30, "SWAP B", 1, swap_bits_r, 1, 0, {&registers.B}, {NULL}}, //0x30
	{0x31, "SWAP C", 1, swap_bits_r, 1, 0, {&registers.C}, {NULL}}, //0x31
	{0x32, "SWAP D", 1, swap_bits_r, 1, 0, {&registers.D}, {NULL}}, //0x32
	{0x33, "SWAP E", 1, swap_bits_r, 1, 0, {&registers.E}, {NULL}}, //0x33
	{0x34, "SWAP H", 1, swap_bits_r, 1, 0, {&registers.H}, {NULL}}, //0x34
	{0x35, "SWAP L", 1, swap_bits_r, 1, 0, {&registers.L}, {NULL}}, //0x35
	{0x36, "SWAP (HL)", 1, swap_bits_rr, 0, 1, {NULL}, {&registers.HL}}, //0x36
	{0x37, "SWAP A", 1, swap_bits_r, 1, 0, {&registers.A}, {NULL}}, //0x37
	{0x38, "SRL B", 1, shift_right_logical_r, 1, 0, {&registers.B}, {NULL}}, //0x38
	{0x39, "SRL C", 1, shift_right_logical_r, 1, 0, {&registers.C}, {NULL}}, //0x39
	{0x3A, "SRL D", 1, shift_right_logical_r, 1, 0, {&registers.D}, {NULL}}, //0x3A
	{0x3B, "SRL E", 1, shift_right_logical_r, 1, 0, {&registers.E}, {NULL}}, //0x3B
	{0x3C, "SRL H", 1, shift_right_logical_r, 1, 0, {&registers.H}, {NULL}}, //0x3C
	{0x3D, "SRL L", 1, shift_right_logical_r, 1, 0, {&registers.L}, {NULL}}, //0x3D
	{0x3E, "SRL (HL)", 1, shift_right_logical_rr, 0, 1, {NULL}, {&registers.HL}}, //0x3E
	{0x3F, "SRL A", 1, shift_right_logical_r, 1, 0, {&registers.A}, {NULL}}, //0x3F
	{0x40, "BIT 0, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_0}, {NULL}}, //0x40
	{0x41, "BIT 0, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_0}, {NULL}}, //0x41
	{0x42, "BIT 0, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_0}, {NULL}}, //0x42
	{0x43, "BIT 0, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_0}, {NULL}}, //0x43
	{0x44, "BIT 0, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_0}, {NULL}}, //0x44
	{0x45, "BIT 0, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_0}, {NULL}}, //0x45
	{0x46, "BIT 0, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_0}, {&registers.HL}}, //0x46
	{0x47, "BIT 0, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_0}, {NULL}}, //0x47
	{0x48, "BIT 1, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_1}, {NULL}}, //0x48
	{0x49, "BIT 1, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_1}, {NULL}}, //0x49
	{0x4A, "BIT 1, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_1}, {NULL}}, //0x4A
	{0x4B, "BIT 1, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_1}, {NULL}}, //0x4B
	{0x4C, "BIT 1, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_1}, {NULL}}, //0x4C
	{0x4D, "BIT 1, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_1}, {NULL}}, //0x4D
	{0x4E, "BIT 1, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_1}, {&registers.HL}}, //0x4E
	{0x4F, "BIT 1, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_1}, {NULL}}, //0x4F
	{0x50, "BIT 2, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_2}, {NULL}}, //0x50
	{0x51, "BIT 2, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_2}, {NULL}}, //0x51
	{0x52, "BIT 2, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_2}, {NULL}}, //0x52
	{0x53, "BIT 2, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_2}, {NULL}}, //0x53
	{0x54, "BIT 2, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_2}, {NULL}}, //0x54
	{0x55, "BIT 2, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_2}, {NULL}}, //0x55
	{0x56, "BIT 2, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_2}, {&registers.HL}}, //0x56
	{0x57, "BIT 2, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_2}, {NULL}}, //0x57
	{0x58, "BIT 3, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_3}, {NULL}}, //0x58
	{0x59, "BIT 3, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_3}, {NULL}}, //0x59
	{0x5A, "BIT 3, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_3}, {NULL}}, //0x5A
	{0x5B, "BIT 3, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_3}, {NULL}}, //0x5B
	{0x5C, "BIT 3, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_3}, {NULL}}, //0x5C
	{0x5D, "BIT 3, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_3}, {NULL}}, //0x5D
	{0x5E, "BIT 3, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_3}, {&registers.HL}}, //0x5E
	{0x5F, "BIT 3, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_3}, {NULL}}, //0x5F
	{0x60, "BIT 4, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_4}, {NULL}}, //0x60
	{0x61, "BIT 4, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_4}, {NULL}}, //0x61
	{0x62, "BIT 4, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_4}, {NULL}}, //0x62
	{0x63, "BIT 4, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_4}, {NULL}}, //0x63
	{0x64, "BIT 4, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_4}, {NULL}}, //0x64
	{0x65, "BIT 4, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_4}, {NULL}}, //0x65
	{0x66, "BIT 4, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_4}, {&registers.HL}}, //0x66
	{0x67, "BIT 4, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_4}, {NULL}}, //0x67
	{0x68, "BIT 5, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_5}, {NULL}}, //0x68
	{0x69, "BIT 5, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_5}, {NULL}}, //0x69
	{0x6A, "BIT 5, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_5}, {NULL}}, //0x6A
	{0x6B, "BIT 5, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_5}, {NULL}}, //0x6B
	{0x6C, "BIT 5, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_5}, {NULL}}, //0x6C
	{0x6D, "BIT 5, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_5}, {NULL}}, //0x6D
	{0x6E, "BIT 5, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_5}, {&registers.HL}}, //0x6E
	{0x6F, "BIT 5, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_5}, {NULL}}, //0x6F
	{0x70, "BIT 6, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_6}, {NULL}}, //0x70
	{0x71, "BIT 6, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_6}, {NULL}}, //0x71
	{0x72, "BIT 6, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_6}, {NULL}}, //0x72
	{0x73, "BIT 6, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_6}, {NULL}}, //0x73
	{0x74, "BIT 6, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_6}, {NULL}}, //0x74
	{0x75, "BIT 6, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_6}, {NULL}}, //0x75
	{0x76, "BIT 6, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_6}, {&registers.HL}}, //0x76
	{0x77, "BIT 6, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_6}, {NULL}}, //0x77
	{0x78, "BIT 7, B", 1, test_bit_n_r, 2, 0, {&registers.B, &bit_position_7}, {NULL}}, //0x78
	{0x79, "BIT 7, C", 1, test_bit_n_r, 2, 0, {&registers.C, &bit_position_7}, {NULL}}, //0x79
	{0x7A, "BIT 7, D", 1, test_bit_n_r, 2, 0, {&registers.D, &bit_position_7}, {NULL}}, //0x7A
	{0x7B, "BIT 7, E", 1, test_bit_n_r, 2, 0, {&registers.E, &bit_position_7}, {NULL}}, //0x7B
	{0x7C, "BIT 7, H", 1, test_bit_n_r, 2, 0, {&registers.H, &bit_position_7}, {NULL}}, //0x7C
	{0x7D, "BIT 7, L", 1, test_bit_n_r, 2, 0, {&registers.L, &bit_position_7}, {NULL}}, //0x7D
	{0x7E, "BIT 7, (HL)", 1, test_bit_n_rr, 1, 1, {&bit_position_7}, {&registers.HL}}, //0x7E
	{0x7F, "BIT 7, A", 1, test_bit_n_r, 2, 0, {&registers.A, &bit_position_7}, {NULL}}, //0x7F
	{0x80, "RES 0, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_0}, {NULL}}, //0x80
	{0x81, "RES 0, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_0}, {NULL}}, //0x81
	{0x82, "RES 0, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_0}, {NULL}}, //0x82
	{0x83, "RES 0, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_0}, {NULL}}, //0x83
	{0x84, "RES 0, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_0}, {NULL}}, //0x84
	{0x85, "RES 0, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_0}, {NULL}}, //0x85
	{0x86, "RES 0, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_0}, {&registers.HL}}, //0x86
	{0x87, "RES 0, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_0}, {NULL}}, //0x87
	{0x88, "RES 1, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_1}, {NULL}}, //0x88
	{0x89, "RES 1, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_1}, {NULL}}, //0x89
	{0x8A, "RES 1, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_1}, {NULL}}, //0x8A
	{0x8B, "RES 1, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_1}, {NULL}}, //0x8B
	{0x8C, "RES 1, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_1}, {NULL}}, //0x8C
	{0x8D, "RES 1, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_1}, {NULL}}, //0x8D
	{0x8E, "RES 1, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_1}, {&registers.HL}}, //0x8E
	{0x8F, "RES 1, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_1}, {NULL}}, //0x8F
	{0x90, "RES 2, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_2}, {NULL}}, //0x90
	{0x91, "RES 2, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_2}, {NULL}}, //0x91
	{0x92, "RES 2, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_2}, {NULL}}, //0x92
	{0x93, "RES 2, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_2}, {NULL}}, //0x93
	{0x94, "RES 2, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_2}, {NULL}}, //0x94
	{0x95, "RES 2, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_2}, {NULL}}, //0x95
	{0x96, "RES 2, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_2}, {&registers.HL}}, //0x96
	{0x97, "RES 2, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_2}, {NULL}}, //0x97
	{0x98, "RES 3, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_3}, {NULL}}, //0x98
	{0x99, "RES 3, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_3}, {NULL}}, //0x99
	{0x9A, "RES 3, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_3}, {NULL}}, //0x9A
	{0x9B, "RES 3, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_3}, {NULL}}, //0x9B
	{0x9C, "RES 3, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_3}, {NULL}}, //0x9C
	{0x9D, "RES 3, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_3}, {NULL}}, //0x9D
	{0x9E, "RES 3, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_3}, {&registers.HL}}, //0x9E
	{0x9F, "RES 3, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_3}, {NULL}}, //0x9F
	{0xA0, "RES 4, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_4}, {NULL}}, //0xA0
	{0xA1, "RES 4, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_4}, {NULL}}, //0xA1
	{0xA2, "RES 4, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_4}, {NULL}}, //0xA2
	{0xA3, "RES 4, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_4}, {NULL}}, //0xA3
	{0xA4, "RES 4, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_4}, {NULL}}, //0xA4
	{0xA5, "RES 4, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_4}, {NULL}}, //0xA5
	{0xA6, "RES 4, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_4}, {&registers.HL}}, //0xA6
	{0xA7, "RES 4, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_4}, {NULL}}, //0xA7
	{0xA8, "RES 5, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_5}, {NULL}}, //0xA8
	{0xA9, "RES 5, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_5}, {NULL}}, //0xA9
	{0xAA, "RES 5, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_5}, {NULL}}, //0xAA
	{0xAB, "RES 5, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_5}, {NULL}}, //0xAB
	{0xAC, "RES 5, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_5}, {NULL}}, //0xAC
	{0xAD, "RES 5, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_5}, {NULL}}, //0xAD
	{0xAE, "RES 5, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_5}, {&registers.HL}}, //0xAE
	{0xAF, "RES 5, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_5}, {NULL}}, //0xAF
	{0xB0, "RES 6, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_6}, {NULL}}, //0xB0
	{0xB1, "RES 6, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_6}, {NULL}}, //0xB1
	{0xB2, "RES 6, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_6}, {NULL}}, //0xB2
	{0xB3, "RES 6, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_6}, {NULL}}, //0xB3
	{0xB4, "RES 6, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_6}, {NULL}}, //0xB4
	{0xB5, "RES 6, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_6}, {NULL}}, //0xB5
	{0xB6, "RES 6, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_6}, {&registers.HL}}, //0xB6
	{0xB7, "RES 6, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_6}, {NULL}}, //0xB7
	{0xB8, "RES 7, B", 1, reset_bit_n_r, 2, 0, {&registers.B, &bit_position_7}, {NULL}}, //0xB8
	{0xB9, "RES 7, C", 1, reset_bit_n_r, 2, 0, {&registers.C, &bit_position_7}, {NULL}}, //0xB9
	{0xBA, "RES 7, D", 1, reset_bit_n_r, 2, 0, {&registers.D, &bit_position_7}, {NULL}}, //0xBA
	{0xBB, "RES 7, E", 1, reset_bit_n_r, 2, 0, {&registers.E, &bit_position_7}, {NULL}}, //0xBB
	{0xBC, "RES 7, H", 1, reset_bit_n_r, 2, 0, {&registers.H, &bit_position_7}, {NULL}}, //0xBC
	{0xBD, "RES 7, L", 1, reset_bit_n_r, 2, 0, {&registers.L, &bit_position_7}, {NULL}}, //0xBD
	{0xBE, "RES 7, (HL)", 1, reset_bit_n_rr, 1, 1, {&bit_position_7}, {&registers.HL}}, //0xBE
	{0xBF, "RES 7, A", 1, reset_bit_n_r, 2, 0, {&registers.A, &bit_position_7}, {NULL}}, //0xBF
	{0xC0, "SET 0, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_0}, {NULL}}, //0xC0
	{0xC1, "SET 0, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_0}, {NULL}}, //0xC1
	{0xC2, "SET 0, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_0}, {NULL}}, //0xC2
	{0xC3, "SET 0, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_0}, {NULL}}, //0xC3
	{0xC4, "SET 0, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_0}, {NULL}}, //0xC4
	{0xC5, "SET 0, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_0}, {NULL}}, //0xC5
	{0xC6, "SET 0, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_0}, {&registers.HL}}, //0xC6
	{0xC7, "SET 0, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_0}, {NULL}}, //0xC7
	{0xC8, "SET 1, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_1}, {NULL}}, //0xC8
	{0xC9, "SET 1, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_1}, {NULL}}, //0xC9
	{0xCA, "SET 1, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_1}, {NULL}}, //0xCA
	{0xCB, "SET 1, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_1}, {NULL}}, //0xCB
	{0xCC, "SET 1, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_1}, {NULL}}, //0xCC
	{0xCD, "SET 1, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_1}, {NULL}}, //0xCD
	{0xCE, "SET 1, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_1}, {&registers.HL}}, //0xCE
	{0xCF, "SET 1, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_1}, {NULL}}, //0xCF
	{0xD0, "SET 2, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_2}, {NULL}}, //0xD0
	{0xD1, "SET 2, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_2}, {NULL}}, //0xD1
	{0xD2, "SET 2, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_2}, {NULL}}, //0xD2
	{0xD3, "SET 2, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_2}, {NULL}}, //0xD3
	{0xD4, "SET 2, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_2}, {NULL}}, //0xD4
	{0xD5, "SET 2, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_2}, {NULL}}, //0xD5
	{0xD6, "SET 2, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_2}, {&registers.HL}}, //0xD6
	{0xD7, "SET 2, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_2}, {NULL}}, //0xD7
	{0xD8, "SET 3, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_3}, {NULL}}, //0xD8
	{0xD9, "SET 3, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_3}, {NULL}}, //0xD9
	{0xDA, "SET 3, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_3}, {NULL}}, //0xDA
	{0xDB, "SET 3, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_3}, {NULL}}, //0xDB
	{0xDC, "SET 3, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_3}, {NULL}}, //0xDC
	{0xDD, "SET 3, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_3}, {NULL}}, //0xDD
	{0xDE, "SET 3, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_3}, {&registers.HL}}, //0xDE
	{0xDF, "SET 3, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_3}, {NULL}}, //0xDF
	{0xE0, "SET 4, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_4}, {NULL}}, //0xE0
	{0xE1, "SET 4, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_4}, {NULL}}, //0xE1
	{0xE2, "SET 4, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_4}, {NULL}}, //0xE2
	{0xE3, "SET 4, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_4}, {NULL}}, //0xE3
	{0xE4, "SET 4, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_4}, {NULL}}, //0xE4
	{0xE5, "SET 4, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_4}, {NULL}}, //0xE5
	{0xE6, "SET 4, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_4}, {&registers.HL}}, //0xE6
	{0xE7, "SET 4, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_4}, {NULL}}, //0xE7
	{0xE8, "SET 5, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_5}, {NULL}}, //0xE8
	{0xE9, "SET 5, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_5}, {NULL}}, //0xE9
	{0xEA, "SET 5, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_5}, {NULL}}, //0xEA
	{0xEB, "SET 5, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_5}, {NULL}}, //0xEB
	{0xEC, "SET 5, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_5}, {NULL}}, //0xEC
	{0xED, "SET 5, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_5}, {NULL}}, //0xED
	{0xEE, "SET 5, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_5}, {&registers.HL}}, //0xEE
	{0xEF, "SET 5, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_5}, {NULL}}, //0xEF
	{0xF0, "SET 6, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_6}, {NULL}}, //0xF0
	{0xF1, "SET 6, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_6}, {NULL}}, //0xF1
	{0xF2, "SET 6, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_6}, {NULL}}, //0xF2
	{0xF3, "SET 6, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_6}, {NULL}}, //0xF3
	{0xF4, "SET 6, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_6}, {NULL}}, //0xF4
	{0xF5, "SET 6, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_6}, {NULL}}, //0xF5
	{0xF6, "SET 6, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_6}, {&registers.HL}}, //0xF6
	{0xF7, "SET 6, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_6}, {NULL}}, //0xF7
	{0xF8, "SET 7, B", 1, set_bit_n_r, 2, 0, {&registers.B, &bit_position_7}, {NULL}}, //0xF8
	{0xF9, "SET 7, C", 1, set_bit_n_r, 2, 0, {&registers.C, &bit_position_7}, {NULL}}, //0xF9
	{0xFA, "SET 7, D", 1, set_bit_n_r, 2, 0, {&registers.D, &bit_position_7}, {NULL}}, //0xFA
	{0xFB, "SET 7, E", 1, set_bit_n_r, 2, 0, {&registers.E, &bit_position_7}, {NULL}}, //0xFB
	{0xFC, "SET 7, H", 1, set_bit_n_r, 2, 0, {&registers.H, &bit_position_7}, {NULL}}, //0xFC
	{0xFD, "SET 7, L", 1, set_bit_n_r, 2, 0, {&registers.L, &bit_position_7}, {NULL}}, //0xFD
	{0xFE, "SET 7, (HL)", 1, set_bit_n_rr, 1, 1, {&bit_position_7}, {&registers.HL}}, //0xFE
	{0xFF, "SET 7, A", 1, set_bit_n_r, 2, 0, {&registers.A, &bit_position_7}, {NULL}} //0xFF
};