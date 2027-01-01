#include "../utils/common.h"
#include "../logger/logger.h"
#include "cpu.h"
#include "control.h"
#include "registers.h"
#include "address_bus.h"
#include "timer.h"
#include "interrupts.h"

void no_operation() {
	increment_clock_one_tick();
	increment_pc();
}

void halt() {
	increment_clock_one_tick();
	bool interrupt_pending = ((*interrupt_enable_register & *interrupt_flag_register) & 0x1F) != 0;
	if(!master_interrupt && interrupt_pending) {
		halt_bug_active = true;
		return;
	} else {
		set_cpu_halt_flag(true);
		increment_pc();
	}
}

void stop() {
	increment_clock_one_tick();
	increment_pc();
	if(address_bus_read(registers.PC) != 0) {
		write_to_logger("Corrupted STOP operation at %.4X: program counter value should have opcode 0x00 has value: %.2X \n", 2, registers.PC, address_bus_read(registers.PC));
	}
	reset_timer();
	set_cpu_halt_flag(true);
	increment_clock_one_tick();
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
	int16_t new_address = ((int16_t)address_chunk_2 << 8) | address_chunk_1;
	return new_address;
}

uint8_t get_uint8_from_pc() {
	uint8_t address = address_bus_read(registers.PC);
	return address;
}

int8_t get_int8_from_pc() {
	int8_t address = (int8_t)address_bus_read(registers.PC);
	return address;
}

void unconditional_jump() {
	increment_clock_one_tick();
	increment_pc();
	uint16_t new_address = get_uint16_from_pc();
	increment_pc();

	increment_clock_one_tick();
	registers.PC = new_address;
}

void unconditional_jump_to_HL() {
	increment_clock_one_tick();
	registers.PC = registers.HL;
}

void unconditional_relative_jump() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	increment_pc();
	int8_t relative_address = get_int8_from_pc();

	increment_clock_one_tick();
	registers.PC = registers.PC + relative_address;
	increment_pc();
}

void unconditional_return_from_function() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t pc_lo = address_bus_read(registers.SP);
	increment_sp();

	increment_clock_one_tick();
	uint8_t pc_hi = address_bus_read(registers.SP);
	increment_sp();

	increment_clock_one_tick();
	uint16_t pc_address = ((uint16_t)pc_hi << 8) | pc_lo;
	registers.PC = pc_address;

	increment_clock_one_tick();
}

void unconditional_return_from_interrupt() {
	unconditional_return_from_function();
	toggle_master_interrupt(true);
	if(return_to_cb_instr) {
		set_cb_prefix(true);
		return_to_cb_instr = false;
	}
}

void c_conditional_jump(bool condition) {
	increment_clock_one_tick();

	increment_pc();
	uint16_t pc_address = get_uint16_from_pc();
	increment_pc();
	if(condition) {
		increment_clock_one_tick();
		registers.PC = pc_address;
	}
}

void NZ_conditional_jump() {
	c_conditional_jump(get_zero_flag() == false);
}

void Z_conditional_jump() {
	c_conditional_jump(get_zero_flag() == true);
}

void NC_conditional_jump() {
	c_conditional_jump(get_carry_flag() == false);
}

void C_conditional_jump() {
	c_conditional_jump(get_carry_flag() == true);
}

void c_relative_jump_to_e(bool condition) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	increment_pc();
	int8_t relative_address = get_int8_from_pc();

	if(condition) {
		increment_clock_one_tick();
		registers.PC = (registers.PC + relative_address) & 0xFFFF;
		increment_pc();
	} else {
		increment_pc();
	}
}

void NZ_relative_jump_to_e() {
	c_relative_jump_to_e(get_zero_flag() == false);
}

void Z_relative_jump_to_e() {
	c_relative_jump_to_e(get_zero_flag() == true);
}

void NC_relative_jump_to_e() {
	c_relative_jump_to_e(get_carry_flag() == false);
}

void C_relative_jump_to_e() {
	c_relative_jump_to_e(get_carry_flag() == true);
}

void c_return_from_function(bool condition) {
	increment_clock_one_tick();
	if(condition) {
		unconditional_return_from_function();
	} else{
		increment_clock_one_tick();
		increment_pc();
	}
}

void NZ_return_from_function() {
	c_return_from_function(get_zero_flag() == false);
}

void Z_return_from_function() {
	c_return_from_function(get_zero_flag() == true);
}

void NC_return_from_function() {
	c_return_from_function(get_carry_flag() == false);
}

void C_return_from_function() {
	c_return_from_function(get_carry_flag() == true);
}

void call_function_nn() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t pc_value_lo = get_uint8_from_pc();

	increment_clock_one_tick();
	increment_pc();
	uint8_t pc_value_hi = get_uint8_from_pc();

	increment_clock_one_tick();
	increment_pc();
	uint8_t pc_hi = registers.PC >> 8;
	uint8_t pc_lo = (uint8_t)registers.PC;

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_hi);

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_lo);


	increment_clock_one_tick();
	uint16_t new_address = ((uint16_t)pc_value_hi << 8) | pc_value_lo;
	registers.PC = new_address;
}

void c_call_function_nn(bool condition) {
	if(condition) {
		call_function_nn();
	} else {
		increment_clock_one_tick();
		increment_pc();
		increment_clock_one_tick();
		increment_pc();
		increment_clock_one_tick();
		increment_pc();
	}
}

void NZ_call_function_nn() {
	c_call_function_nn(get_zero_flag() == false);
}

void Z_call_function_nn() {
	c_call_function_nn(get_zero_flag() == true);
}

void NC_call_function_nn() {
	c_call_function_nn(get_carry_flag() == false);
}

void C_call_function_nn() {
	c_call_function_nn(get_carry_flag() == true);
}

void restart_from_n(uint8_t n) {
	increment_pc();
	uint16_t zero_prefix = 0x0000;

	increment_clock_one_tick();
	uint8_t pc_hi = registers.PC >> 8;
	uint8_t pc_lo = (uint8_t)registers.PC;

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_hi);

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_lo);

	increment_clock_one_tick();

	registers.PC = zero_prefix + n;

}

void restart_from_00() {
	uint8_t address_suffix = 0x00;
	restart_from_n(address_suffix);
}

void restart_from_08() {
	uint8_t address_suffix = 0x08;
	restart_from_n(address_suffix);
}

void restart_from_10() {
	uint8_t address_suffix = 0x10;
	restart_from_n(address_suffix);
}

void restart_from_18() {
	uint8_t address_suffix = 0x18;
	restart_from_n(address_suffix);
}

void restart_from_20() {
	uint8_t address_suffix = 0x20;
	restart_from_n(address_suffix);
}

void restart_from_28() {
	uint8_t address_suffix = 0x28;
	restart_from_n(address_suffix);
}

void restart_from_30() {
	uint8_t address_suffix = 0x30;
	restart_from_n(address_suffix);
}

void restart_from_38() {
	uint8_t address_suffix = 0x38;
	restart_from_n(address_suffix);
}

void pop_rr_from_stack(uint16_t* rr) {
	increment_clock_one_tick();
	uint8_t rr_lo = address_bus_read(registers.SP);
	if(rr == &registers.AF) {
		rr_lo = rr_lo & 0xF0;
	}
	increment_sp();

	increment_clock_one_tick();
	uint8_t rr_hi = address_bus_read(registers.SP);
	increment_sp();

	increment_clock_one_tick();
	uint16_t register_value = ((uint16_t)rr_hi << 8) | rr_lo;
	*rr = register_value;

	increment_pc();
}

void push_rr_to_stack(uint16_t* rr) {
	increment_clock_one_tick();
	decrement_sp();

	increment_clock_one_tick();
	uint8_t rr_hi = *rr >> 8;
	uint8_t rr_lo = *rr;
	address_bus_write(registers.SP, rr_hi);

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, rr_lo);

	increment_clock_one_tick();

	increment_pc();
}

void load_uint8_to_r(uint8_t* r) {
	increment_clock_one_tick();

	increment_pc();
	uint8_t address_to_load = get_uint8_from_pc();

	increment_clock_one_tick();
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
	registers.HL+=1;
}

void load_to_A_dec_HL() {
	load_rr_to_r(&registers.A, &registers.HL);
	registers.HL-=1;
}

void load_to_A_from_FF_C() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;
	uint8_t value_of_C = registers.C;
	uint16_t full_address = FF_prefix + value_of_C;

	increment_clock_one_tick();
	uint8_t value_for_A = address_bus_read(full_address);
	registers.A = value_for_A;

	increment_pc();
}

void load_to_A_from_FF_n() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;

	increment_clock_one_tick();
	increment_pc();
	uint8_t immediate_address = get_uint8_from_pc();

	increment_clock_one_tick();
	uint16_t full_address = FF_prefix + (uint16_t)immediate_address;
	uint8_t value_for_A = address_bus_read(full_address);
	registers.A = value_for_A;

	increment_pc();
}

void load_to_A_from_nn() {
	increment_clock_one_tick();

	increment_pc();
	uint16_t address_to_load = get_uint16_from_pc();
	registers.A = address_bus_read(address_to_load);

	increment_clock_one_tick();

	increment_pc();

}

void load_from_r_to_rr(uint8_t* r, uint16_t* rr) {
	increment_clock_one_tick();

	address_bus_write(*rr, *r);

	increment_clock_one_tick();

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
	registers.HL+=1;
}

void load_from_A_dec_HL() {
	load_from_r_to_rr(&registers.A, &registers.HL);
	registers.HL-=1;
}

void load_from_A_to_FF_C() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;
	uint8_t value_of_C = registers.C;

	increment_clock_one_tick();
	uint16_t full_address = FF_prefix + value_of_C;
	address_bus_write(full_address, registers.A);

	increment_pc();
}

void load_from_A_to_FF_n() {
	increment_clock_one_tick();

	uint16_t FF_prefix = 0xFF00;

	increment_clock_one_tick();
	increment_pc();
	uint8_t immediate_address = get_uint8_from_pc();

	increment_clock_one_tick();
	uint16_t full_address = FF_prefix + immediate_address;
	address_bus_write(full_address, registers.A);

	increment_pc();
}

void load_r_from_r_prime(uint8_t* r, uint8_t* r_prime) {
	increment_clock_one_tick();

	*r = *r_prime;

	increment_pc();
}

void load_nn_from_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	increment_pc();
	uint16_t address_to_write = get_uint16_from_pc();
	address_bus_write(address_to_write, registers.A);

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

	increment_pc();
	uint16_t address_to_write = get_uint16_from_pc();

	uint8_t sp_hi = registers.SP >> 8;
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
	uint16_t result = registers.SP + signed_value; // Documentation states the result is saved to HL as an unsigned integer

	set_sub_flag(false);
	set_half_carry_flag(((registers.SP & 0x000F) + (signed_value & 0x000F)) > 0x000F);
	set_carry_flag(((registers.SP & 0x00FF) + (signed_value & 0x00FF)) > 0x00FF);
	set_zero_flag(false);

	registers.HL = result;

	increment_pc();

}

void inc_uint8_from_r(uint8_t* r) {
	increment_clock_one_tick();

	set_sub_flag(false);
	set_half_carry_flag((*r & 0xF) == 0xF);
	*r+=1;
	set_zero_flag((*r == 0));

	increment_pc();
}

void inc_uint8_at_HL() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	set_half_carry_flag((value & 0xF) == 0xF);

	increment_clock_one_tick();
	uint8_t result = value + 1;
	address_bus_write(registers.HL, result);

	set_sub_flag(false);
	set_zero_flag(result == 0);

	increment_pc();
}

void dec_uint8_at_HL() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	set_half_carry_flag((value & 0xF) == 0x0);

	increment_clock_one_tick();
	uint8_t result = value - 1;
	address_bus_write(registers.HL, result);

	set_sub_flag(true);
	set_zero_flag(result == 0);

	increment_pc();
}

void dec_uint8_from_r(uint8_t* r) {
	increment_clock_one_tick();

	set_sub_flag(true);
	set_half_carry_flag((*r & 0xF) == 0x0);
	*r-=1;
	set_zero_flag(*r == 0);

	increment_pc();
}

void inc_uint16_from_rr(uint16_t* rr) {
	increment_clock_one_tick();

	*rr+=1;
	increment_clock_one_tick();

	increment_pc();
}

void dec_uint16_from_rr(uint16_t* rr) {
	increment_clock_one_tick();

	*rr-=1;
	increment_clock_one_tick();

	increment_pc();
}

void and_r_with_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A & *r;
	set_zero_flag(result == 0);
	set_sub_flag(false);
	set_half_carry_flag(true);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void and_n_with_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);
	uint8_t result = registers.A & n;
	set_zero_flag(result == 0);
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
	set_zero_flag(result == 0);
	set_sub_flag(false);
	set_half_carry_flag(true);
	set_carry_flag(false);
	registers.A = result;

	increment_pc();
}

void or_r_with_A(uint8_t* r) {
	increment_clock_one_tick();

	uint8_t result = registers.A | *r;
	set_zero_flag(result == 0);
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
	set_zero_flag(result == 0);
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
	set_zero_flag(result == 0);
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
	set_zero_flag(result == 0);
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
	set_half_carry_flag(((registers.A & 0xF) + ((uint16_t)*r & 0xF)) > 0xF);
	registers.A = result;
	set_carry_flag(result > registers.A);
	set_zero_flag((registers.A == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_HL_to_A() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint16_t result = registers.A + value;
	set_half_carry_flag(((registers.A & 0xF) + ((uint16_t)value & 0xF)) > 0xF);
	registers.A = result;
	set_carry_flag(result > registers.A);
	set_zero_flag((registers.A == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_r_to_A_with_carry(uint8_t* r) {
	increment_clock_one_tick();

	uint16_t result = registers.A + *r + get_carry_flag();
	set_half_carry_flag((((registers.A & 0xF) + ((uint16_t)*r & 0xF)) + get_carry_flag()) > 0xF);
	registers.A = result;
	set_carry_flag(result > registers.A);
	set_zero_flag((registers.A == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_HL_to_A_with_carry() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint16_t result = registers.A + value + get_carry_flag();
	set_half_carry_flag((((registers.A & 0xF) + ((uint16_t)value & 0xF)) + get_carry_flag()) > 0xF);
	registers.A = result;
	set_carry_flag(result > registers.A);
	set_zero_flag((registers.A == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_n_to_A() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint16_t result = registers.A + n;
	set_half_carry_flag(((registers.A & 0xF) + ((uint16_t)n & 0xF)) > 0xF);
	registers.A = result;
	set_carry_flag(result > registers.A);
	set_zero_flag((registers.A == 0));
	set_sub_flag(false);

	increment_pc();
}

void add_n_to_A_with_carry() {
	increment_clock_one_tick();
	increment_pc();
	uint8_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint16_t result = registers.A + n + get_carry_flag();
	set_half_carry_flag((((registers.A & 0xF) + ((uint16_t)n & 0xF)) + get_carry_flag()) > 0xF);
	registers.A = result;
	set_carry_flag(result > registers.A);
	set_zero_flag((registers.A == 0));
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

	increment_pc();
	int8_t signed_value = get_int8_from_pc();

	increment_clock_one_tick();
	uint16_t result = registers.SP + signed_value; // Documentation states that the result is saved back to SP as an unsigned integer
	set_half_carry_flag(((registers.SP & 0x000F) + (signed_value & 0x000F)) > 0x000F);
	set_carry_flag(((registers.SP & 0x00FF) + (signed_value & 0x00FF)) > 0x00FF);
	set_zero_flag(false);
	set_sub_flag(false);

	registers.SP = result;

	increment_clock_one_tick();

	increment_clock_one_tick();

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
	set_carry_flag((result & ~0xFF) != 0);
	registers.A = result;
	set_zero_flag((result & 0xFF) == 0);
	set_sub_flag(true);

	increment_pc();
}

void sub_HL_from_A_with_carry() {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(registers.HL);
	uint16_t result = registers.A - (value + get_carry_flag());
	set_half_carry_flag(((registers.A ^ value ^ result) & 0x10) != 0);
	set_carry_flag((result & ~0xFF) != 0);
	registers.A = result;
	set_zero_flag((result & 0xFF) == 0);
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
	uint16_t n = address_bus_read(registers.PC);

	increment_clock_one_tick();
	uint16_t result = registers.A - (n + get_carry_flag());
	set_half_carry_flag(((registers.A ^ n ^ result) & 0x10) != 0);
	set_carry_flag((result & ~0xFF) != 0);
	registers.A = result;
	set_zero_flag((result & 0xFF) == 0);
	set_sub_flag(true);

	increment_pc();
}

void complement_A() {
	increment_clock_one_tick();

	registers.A = ~registers.A;
	set_sub_flag(true);
	set_half_carry_flag(true);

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
	uint8_t n = get_uint8_from_pc();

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
	request_ime();
	increment_pc();
}

void disable_interrupts() {
	increment_clock_one_tick();

	toggle_master_interrupt(false);

	increment_pc();
}

void set_carry_flag_operation() {
	increment_clock_one_tick();

	set_carry_flag(true);
	set_sub_flag(false);
	set_half_carry_flag(false);

	increment_pc();
}

void complement_carry_flag() {
	increment_clock_one_tick();

	if(get_carry_flag()) {
		set_carry_flag(false);
	} else {
		set_carry_flag(true);
	}
	set_sub_flag(false);
	set_half_carry_flag(false);

	increment_pc();
}

void decimal_A_adjustment() {
	increment_clock_one_tick();
	if(!get_sub_flag()) {
		if(get_carry_flag() || registers.A > 0x99) {
			registers.A+=0x60;
			set_carry_flag(true);
		}
		if(get_half_carry_flag() || (registers.A & 0x0F) > 0x09) {
			registers.A+=0x6;
		}
	} else {
		if(get_carry_flag()) {
			registers.A-=0x60;
		}
		if(get_half_carry_flag()) {
			registers.A-=0x6;
		}
	}
	set_zero_flag(registers.A == 0);
	set_half_carry_flag(false);
	increment_pc();
}

void cb_operation() {
	increment_clock_one_tick();

	set_cb_prefix(true);
	increment_pc();
}

void left_A_circular_bitshift() {
	increment_clock_one_tick();

	set_half_carry_flag(false);
	set_carry_flag(IS_BIT_SET(registers.A, 7));
	set_zero_flag(false);
	set_sub_flag(false);
	registers.A = (registers.A << 1) | (registers.A >> 7);

	increment_pc();
}

void right_A_circular_bitshift() {
	increment_clock_one_tick();

	set_half_carry_flag(false);
	set_carry_flag(IS_BIT_SET(registers.A, 0));
	set_zero_flag(false);
	set_sub_flag(false);
	registers.A = (registers.A >> 1) | (registers.A << 7);

	increment_pc();
}

void rotate_A_left() {
	increment_clock_one_tick();

	uint8_t old_value = registers.A;
	registers.A = (registers.A << 1);
	if(get_carry_flag()){
		registers.A = SET_BIT(registers.A, 1, 0);
	} else {
		registers.A = SET_BIT(registers.A, 0, 0);
	}

	set_half_carry_flag(false);
	set_carry_flag(IS_BIT_SET(old_value, 7));
	set_zero_flag(false);
	set_sub_flag(false);

	increment_pc();
}

void rotate_A_right() {
	increment_clock_one_tick();

	uint8_t old_value = registers.A;
	registers.A = (registers.A >> 1);
	if(get_carry_flag()){
		registers.A = SET_BIT(registers.A, 1, 7);
	} else {
		registers.A = SET_BIT(registers.A, 0, 7);
	}

	set_half_carry_flag(false);
	set_carry_flag(IS_BIT_SET(old_value, 0));
	set_zero_flag(false);
	set_sub_flag(false);

	increment_pc();
}