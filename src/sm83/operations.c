#include "cpu.h"
#include "control.h"
#include "registers.h"
#include "address_bus.h"
#include "interrupts.h"

void no_operation() {
	increment_clock_one_tick();
	increment_pc();
}

uint16_t get_uint16_from_pc() {
	increment_clock_one_tick();
	uint8_t address_chunk_1 = address_bus_read(registers.PC);
	increment_pc();
	uint8_t address_chunk_2 = address_bus_read(registers.PC);
	increment_clock_one_tick();
	uint16_t new_address = ((uint16_t)address_chunk_2 << 8) | address_chunk_1;
	return new_address;
}

int16_t get_int16_from_pc() {
	increment_clock_one_tick();
	int8_t address_chunk_1 = address_bus_read(registers.PC);
	increment_pc();
	int8_t address_chunk_2 = address_bus_read(registers.PC);
	increment_clock_one_tick();
	int16_t new_address = ((int16_t)address_chunk_2 << 8 | address_chunk_1);
	return new_address;
}

uint8_t get_uint8_from_pc() {
	uint8_t address = address_bus_read(registers.PC);
	return address;
}

int8_t get_int8_from_pc() {
	int8_t address = address_bus_read(registers.PC);
	return address;
}

void unconditional_jump() {
	increment_clock_one_tick();

	increment_pc();
	uint16_t new_address = get_uint16_from_pc();

	increment_clock_one_tick();
	registers.PC = new_address;
}

void unconditional_relative_jump() {
	increment_clock_one_tick();

	increment_pc();
	increment_clock_one_tick();
	int8_t relative_address = get_int8_from_pc();

	increment_clock_one_tick();
	registers.PC = registers.PC + relative_address;
}

void c_relative_jump_to_e(bool condition) {
	increment_clock_one_tick();

	increment_pc();
	int8_t relative_address = get_int8_from_pc();

	increment_clock_one_tick();
	increment_pc();

	if(condition) {
		registers.PC = registers.PC + relative_address;
		increment_clock_one_tick();
	}
}

void NZ_relative_jump_to_e() {
	c_relative_jump_to_e(!get_zero_flag());
}

void Z_relative_jump_to_e() {
	c_relative_jump_to_e(get_zero_flag());
}

void NC_relative_jump_to_e() {
	c_relative_jump_to_e(!get_carry_flag());
}

void C_relative_jump_to_e() {
	c_relative_jump_to_e(get_carry_flag());
}

void load_uint8_to_r(uint8_t* r) {
	increment_clock_one_tick();

	increment_pc();
	uint8_t address_to_load = get_uint8_from_pc();
	*r = address_to_load;

	increment_pc();
}

void load_rr_to_r(uint8_t* r, uint16_t* rr) {
	increment_clock_one_tick();

	uint8_t value = address_bus_read(*rr);
	*r = value;
	increment_clock_one_tick();

	increment_pc();
}

void load_to_A_inc_HL() {
	load_rr_to_r(&registers.A, &registers.HL);
	registers.HL = registers.HL+=1;
}

void load_to_A_dec_HL() {
	load_rr_to_r(&registers.A, &registers.HL);
	registers.HL = registers.HL-=1;
}

void load_to_A_from_FF_C() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;
	uint8_t value_of_C = registers.C;
	uint16_t full_address = FF_prefix + value_of_C;
	uint8_t value_for_A = address_bus_read(full_address);
	registers.A = value_for_A;
	increment_clock_one_tick();

	increment_pc();
}

void load_to_A_from_FF_n() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;

	increment_pc();
	uint8_t immediate_address = get_uint8_from_pc();

	uint16_t full_address = FF_prefix + immediate_address;
	uint8_t value_for_A = address_bus_read(full_address);
	registers.A = value_for_A;
	increment_clock_one_tick();

	increment_pc();
}

void load_from_r_to_rr(uint8_t* r, uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	address_bus_write(*rr, *r);

	increment_pc();
}

void load_n_to_HL() {
	increment_clock_one_tick();

	increment_pc();
	increment_clock_one_tick();
	uint8_t value = get_uint8_from_pc();

	increment_clock_one_tick();
	address_bus_write(registers.HL, value);

	increment_pc();
}

void load_from_A_inc_HL() {
	load_from_r_to_rr(&registers.A, &registers.HL);
	registers.HL = registers.HL+=1;
}

void load_from_A_dec_HL() {
	load_from_r_to_rr(&registers.A, &registers.HL);
	registers.HL = registers.HL-=1;
}

void load_from_A_to_FF_C() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;
	uint8_t value_of_C = registers.C;
	uint16_t full_address = FF_prefix + value_of_C;
	address_bus_write(full_address, registers.A);
	increment_clock_one_tick();

	increment_pc();
}

void load_from_A_to_FF_n() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;

	increment_pc();
	uint8_t immediate_address = get_uint8_from_pc();

	uint16_t full_address = FF_prefix + immediate_address;
	address_bus_write(full_address, registers.A);
	increment_clock_one_tick();

	increment_pc();
}

void load_r_from_r_prime(uint8_t* r, uint8_t* r_prime) {
	increment_clock_one_tick();

	*r = *r_prime;

	increment_pc();
}

void load_uint16_to_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_pc();
	uint16_t address_to_load = get_uint16_from_pc();
	*rr = address_to_load;

	increment_pc();
}

void load_uint_16_from_SP() {
	increment_clock_one_tick();

	uint16_t address_to_write = get_uint16_from_pc();

	uint8_t sp_hi = (uint8_t)(registers.SP >> 8);
	uint8_t sp_lo = (uint8_t)registers.SP;

	increment_clock_one_tick();
	address_bus_write(address_to_write, sp_lo);
	address_to_write+=1;

	increment_clock_one_tick();
	address_bus_write(address_to_write, sp_hi);

	increment_pc();
}

void load_rr_from_rr_prime(uint16_t* rr, uint16_t* rr_prime) {
	increment_clock_one_tick();

	*rr = *rr_prime;
	increment_clock_one_tick();

	increment_pc();
}

void load_SP_plus_e_to_HL() {
	increment_clock_one_tick();

	increment_pc();
	increment_clock_one_tick();
	int8_t signed_value = get_int8_from_pc();

	increment_clock_one_tick();
	int32_t result = (int32_t)registers.SP + signed_value;
	registers.HL = result;

	set_sub_flag(false);
	set_half_carry_flag(((registers.SP & 0x0FFF) + (signed_value & 0x0FFF)) > 0x0FFF);
	set_carry_flag(result > 0xFFFF);
	set_zero_flag(false);

	increment_pc();

}

void inc_uint8_from_r(uint8_t* r) {
	increment_clock_one_tick();

	set_sub_flag(false);
	set_half_carry_flag((*r & 0xF) == 0xF);
	*r = *r+=1;
	set_zero_flag((*r == 0));

	increment_pc();
}

void inc_uint8_at_HL() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	set_half_carry_flag((value & 0xF) == 0xF);

	increment_clock_one_tick();
	uint8_t result = value+=1;
	address_bus_write(registers.HL, result);

	set_sub_flag(false);
	set_zero_flag(result == 0);

	increment_pc();
}

void dec_uint8_at_HL() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	set_half_carry_flag(value < 0x01);

	increment_clock_one_tick();
	uint8_t result = value-=1;
	address_bus_write(registers.HL, result);

	set_sub_flag(true);
	set_zero_flag(result == 0);

	increment_pc();
}

void dec_uint8_from_r(uint8_t* r) {
	increment_clock_one_tick();

	set_sub_flag(true);
	set_half_carry_flag(*r < 0x01);
	*r = *r-=1;
	set_zero_flag((*r == 0));

	increment_pc();
}

void inc_uint16_from_rr(uint16_t* rr) {
	increment_clock_one_tick();

	*rr = *rr+=1;
	increment_clock_one_tick();

	increment_pc();
}

void dec_uint16_from_rr(uint16_t* rr) {
	increment_clock_one_tick();

	*rr = *rr-=1;
	increment_clock_one_tick();

	increment_pc();
}

void and_r_with_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A & *r;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(true);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void and_n_with_A() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint8_t result = registers.A & n;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(true);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void and_HL_with_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint8_t result = registers.A & value;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(true);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void or_r_with_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A | *r;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(false);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void or_n_with_A() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint8_t result = registers.A | n;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(false);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void or_HL_with_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint8_t result = registers.A | value;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(false);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void exclusive_or_A_to_r(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A ^ *r;
	registers.A = result;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(false);
	set_carry_flag(false);

	increment_pc();
}

void exclusive_or_A_to_n() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint8_t result = registers.A ^ n;
	registers.A = result;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(false);
	set_carry_flag(false);

	increment_pc();
}

void exclusive_or_HL_with_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint8_t result = registers.A ^ value;
	registers.A = result;
	set_zero_flag((result == 0));
	set_sub_flag(false);
	set_half_carry_flag(false);
	set_carry_flag(false);

	increment_pc();
}

void add_r_to_A(uint8_t* r) {
	increment_clock_one_tick();

	uint16_t result = registers.A + *r;
	registers.A = result;
	set_half_carry_flag(((registers.A & 0xF) + ((uint16_t)*r & 0xF)) > 0xF);
	set_carry_flag(result > registers.A);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_HL_to_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint16_t result = registers.A + value;
	set_half_carry_flag(((registers.A & 0xF) + ((uint16_t)value & 0xF)) > 0xF);
	set_carry_flag(result > registers.A);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_r_to_A_with_carry(uint8_t* r) {
	increment_clock_one_tick();

	uint16_t result = registers.A + *r + get_carry_flag();
	registers.A = result;
	set_half_carry_flag((((registers.A & 0xF) + ((uint16_t)*r & 0xF)) + get_carry_flag()) > 0xF);
	set_carry_flag(result > registers.A);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_HL_to_A_with_carry() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint16_t result = registers.A + value + get_carry_flag();
	registers.A = result;
	set_half_carry_flag((((registers.A & 0xF) + ((uint16_t)value & 0xF)) + get_carry_flag()) > 0xF);
	set_carry_flag(result > registers.A);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_n_to_A() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint16_t result = registers.A + n;
	registers.A = result;
	set_half_carry_flag(((registers.A & 0xF) + ((uint16_t)n & 0xF)) > 0xF);
	set_carry_flag(result > registers.A);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_n_to_A_with_carry() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint16_t result = registers.A + n + get_carry_flag();
	registers.A = result;
	set_half_carry_flag((((registers.A & 0xF) + ((uint16_t)n & 0xF)) + get_carry_flag()) > 0xF);
	set_carry_flag(result > registers.A);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_rr_to_HL(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint32_t result = registers.HL + *rr;
	set_half_carry_flag(((registers.HL & 0x0FFF) + (*rr & 0x0FFF)) > 0x0FFF);
	set_carry_flag(result > 0xFFFF);
	set_sub_flag(false);

	registers.HL = result;

	increment_pc();
}

void add_e_to_SP() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	increment_pc();
	int8_t signed_value = get_int8_from_pc();

	increment_clock_one_tick();
	uint32_t result = registers.SP + signed_value;

	increment_clock_one_tick();
	set_half_carry_flag((((uint32_t)registers.SP & 0x0FFF) + (signed_value & 0x0FFF)) > 0x0FFF);
	set_carry_flag(result > 0xFFFF);
	set_zero_flag(false);
	set_sub_flag(false);

	registers.SP = result;

	increment_pc();
}

void sub_r_from_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A - *r;
	set_half_carry_flag((registers.A & 0xF) < (*r & 0xF));
	set_carry_flag(registers.A < *r);
	registers.A = result;
	set_zero_flag((result == 0));
	set_sub_flag(true);

	increment_pc();
}

void sub_HL_from_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint8_t result = registers.A - value;
	set_half_carry_flag((registers.A & 0xF) < (value & 0xF));
	set_carry_flag(registers.A < value);
	registers.A = result;
	set_zero_flag((result == 0));
	set_sub_flag(true);


	increment_pc();
}

void sub_r_from_A_with_carry(uint8_t* r) {
	increment_clock_one_tick();

	uint16_t result = registers.A - (*r + get_carry_flag());
	set_half_carry_flag(((registers.A ^ *r ^ result) & 0x10) != 0);
	set_carry_flag((result & ~0xFF) ? true : false);
	registers.A = result;
	set_zero_flag((result & 0xFF) ? false : true);
	set_sub_flag(true);

	increment_pc();
}

void sub_HL_from_A_with_carry() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint16_t result = registers.A - (value + get_carry_flag());
	set_half_carry_flag(((registers.A ^ value ^ result) & 0x10) != 0);
	set_carry_flag((result & ~0xFF) ? true : false);
	registers.A = result;
	set_zero_flag((result & 0xFF) ? false : true);
	set_sub_flag(true);

	increment_pc();
}

void sub_n_from_A() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint8_t result = registers.A - n;
	set_half_carry_flag((registers.A & 0xF) < (n & 0xF));
	set_carry_flag(registers.A < n);
	registers.A = result;
	set_zero_flag((result == 0));
	set_sub_flag(true);

	increment_pc();
}

void sub_n_from_A_with_carry() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint8_t result = registers.A - (n + get_carry_flag());
	set_half_carry_flag(((registers.A ^ n ^ result) & 0x10) != 0);
	set_carry_flag((result & ~0xFF) ? true : false);
	registers.A = result;
	set_zero_flag((result & 0xFF) ? false : true);
	set_sub_flag(true);

	increment_pc();
}

void compare_r_with_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A - *r;
	set_half_carry_flag((registers.A & 0xF) < (*r & 0xF));
	set_carry_flag(registers.A < *r);
	set_zero_flag((result == 0));
	set_sub_flag(true);

	increment_pc();
}

void compare_n_with_A(uint8_t* r) {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint8_t result = registers.A - n;
	set_half_carry_flag((registers.A & 0xF) < (n & 0xF));
	set_carry_flag(registers.A < n);
	set_zero_flag((result == 0));
	set_sub_flag(true);

	increment_pc();
}

void compare_HL_with_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint8_t result = registers.A - value;
	set_half_carry_flag((registers.A & 0xF) < (value & 0xF));
	set_carry_flag(registers.A < value);
	set_zero_flag((result == 0));
	set_sub_flag(true);

	increment_pc();
}

void enable_interrupts() {
	increment_clock_one_tick();

	toggle_master_interrupt(true);

	increment_pc();
}

void disable_interrupts() {
	increment_clock_one_tick();

	toggle_master_interrupt(false);

	increment_pc();
}