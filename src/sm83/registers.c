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
		registers.F = SET_BIT(registers.F, SET_ZERO_FLAG_MASK); // sets zero flag to true
	} else {
		registers.F = UNSET_BIT(registers.F, UNSET_ZERO_FLAG_MASK); // sets zero flag to false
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
		registers.F = SET_BIT(registers.F, SET_SUB_FLAG_MASK); // sets zero flag to true
	} else {
		registers.F = UNSET_BIT(registers.F, UNSET_SUB_FLAG_MASK); // sets zero flag to false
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
		registers.F = SET_BIT(registers.F, SET_HALF_CARRY_FLAG_MASK); // sets zero flag to true
	} else {
		registers.F = UNSET_BIT(registers.F, UNSET_HALF_CARRY_FLAG_MASK); // sets zero flag to false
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
		registers.F = SET_BIT(registers.F, SET_CARRY_FLAG_MASK); // sets zero flag to true
	} else {
		registers.F = UNSET_BIT(registers.F, UNSET_CARRY_FLAG_MASK); // sets zero flag to false
	}
}
