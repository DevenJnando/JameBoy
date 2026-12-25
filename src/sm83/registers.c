#include "../utils/common.h"
#include "registers.h"

void increment_pc() {
	registers.PC+=1;
}

void decrement_pc() {
	registers.PC-=1;
}

void increment_sp() {
	registers.SP+=1;
}

void decrement_sp() {
	registers.SP-=1;
}

bool get_zero_flag() {
	if(IS_BIT_SET(registers.F, ZERO_FLAG)) {
		return true;
	} else {
		return false;
	}
}

void set_zero_flag(bool value) {
	if(value) {
		registers.F = SET_BIT(registers.F, 1, ZERO_FLAG); // sets zero flag to true
	} else {
		registers.F = SET_BIT(registers.F, 0, ZERO_FLAG); // sets zero flag to false
	}
}

bool get_sub_flag() {
	if(IS_BIT_SET(registers.F, SUB_FLAG)) {
		return true;
	} else {
		return false;
	}
}

void set_sub_flag(bool value) {
	if(value) {
		registers.F = SET_BIT(registers.F, 1, SUB_FLAG); // sets zero flag to true
	} else {
		registers.F = SET_BIT(registers.F, 0, SUB_FLAG); // sets zero flag to false
	}
}

bool get_half_carry_flag() {
	if(IS_BIT_SET(registers.F, HALF_CARRY_FLAG)) {
		return true;
	} else {
		return false;
	}
}

void set_half_carry_flag(bool value) {
	if(value) {
		registers.F = SET_BIT(registers.F, 1, HALF_CARRY_FLAG); // sets zero flag to true
	} else {
		registers.F = SET_BIT(registers.F, 0, HALF_CARRY_FLAG); // sets zero flag to false
	}
}

bool get_carry_flag() {
	if(IS_BIT_SET(registers.F, CARRY_FLAG)) {
		return true;
	} else {
		return false;
	}
}

void set_carry_flag(bool value) {
	if(value) {
		registers.F = SET_BIT(registers.F, 1, CARRY_FLAG); // sets zero flag to true
	} else {
		registers.F = SET_BIT(registers.F, 0, CARRY_FLAG); // sets zero flag to false
	}
}
