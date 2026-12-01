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
	uint8_t address_chunk_1 = address_bus_read(registers.PC);
	increment_clock_one_tick();
	increment_pc();
	uint8_t address_chunk_2 = address_bus_read(registers.PC);
	increment_clock_one_tick();
	uint16_t new_address = ((uint16_t)address_chunk_2 << 8) | address_chunk_1;
	return new_address;
}

int16_t get_int16_from_pc() {
	int8_t address_chunk_1 = address_bus_read(registers.PC);
	increment_clock_one_tick();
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
	registers.PC = new_address;
	increment_clock_one_tick();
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

void load_uint16_to_r(uint16_t* r) {
	increment_clock_one_tick();
	increment_pc();
	uint16_t address_to_load = get_uint16_from_pc();
	*r = address_to_load;
	increment_pc();
}

void load_uint8_to_r(uint8_t* r) {
	increment_clock_one_tick();
	increment_pc();
	uint8_t address_to_load = get_uint8_from_pc();
	*r = address_to_load;
	increment_pc();
}

void load_from_A_dec_HL() {
	increment_clock_one_tick();
	address_bus_write(registers.HL, registers.A);
	registers.HL = registers.HL-=1;
	increment_clock_one_tick();
	increment_pc();
}

void load_r_from_r_prime(uint8_t* r, uint8_t* r_prime) {
	increment_clock_one_tick();
	increment_pc();
	*r = *r_prime;
	increment_pc();
}

void dec_uint8_from_r(uint8_t* r) {
	increment_clock_one_tick();
	increment_pc();
	set_sub_flag(true);
	set_half_carry_flag(*r < 0x01);
	*r = *r-=1;
	set_zero_flag((*r == 0));
}

void inc_uint8_from_r(uint8_t* r) {
	increment_clock_one_tick();
	increment_pc();
	set_sub_flag(false);
	set_half_carry_flag(*r > 0x0E);
	*r = *r+=1;
	set_zero_flag((*r == 0));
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

void add_r_to_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A + *r;
	registers.A = result;
	set_half_carry_flag(result > 0x0F);
	set_carry_flag(result > 0xFF);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_r_to_A_with_carry(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A + *r + get_carry_flag();
	registers.A = result;
	set_half_carry_flag(result > 0x0F);
	set_carry_flag(result > 0xFF);
	set_zero_flag((result == 0));
	set_sub_flag(false);

	increment_pc();
}

void sub_r_from_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A - *r;
	registers.A = result;
	set_half_carry_flag(result < 0x00);
	set_carry_flag(result < 0x00);
	set_zero_flag((result == 0));
	set_sub_flag(true);

	increment_pc();
}

void sub_r_from_A_with_carry(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A - *r - get_carry_flag();
	registers.A = result;
	set_half_carry_flag(result < 0x00);
	set_carry_flag(result < 0x00);
	set_zero_flag((result == 0));
	set_sub_flag(true);

	increment_pc();
}

void disable_interrupts() {
	increment_clock_one_tick();

	toggle_master_interrupt(false);

	increment_pc();
}