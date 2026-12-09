#include "../utils/common.h"
#include "operations_cb.h"
#include "registers.h"
#include "address_bus.h"
#include "cpu.h"
#include "control.h"

void rotate_left_circular_r(uint8_t* r) {
	increment_clock_one_tick();

	set_carry_flag(IS_BIT_SET(*r, 7));
	*r = (*r << 1) | (*r >> 7);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void rotate_left_circular_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	increment_clock_one_tick();
	set_carry_flag(IS_BIT_SET(value, 7));
	value = (value << 1) | (value >> 7);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void rotate_right_circular_r(uint8_t* r) {
	increment_clock_one_tick();

	set_carry_flag(IS_BIT_SET(*r, 0));
	*r = (*r >> 1) | (*r << 7);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void rotate_right_circular_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	increment_clock_one_tick();
	set_carry_flag(IS_BIT_SET(value, 0));
	value = (value >> 1) | (value << 7);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void rotate_left_r(uint8_t* r) {
	increment_clock_one_tick();

	bool carry_flag_state = get_carry_flag();
	set_carry_flag(IS_BIT_SET(*r, 7));
	*r = (*r << 1);
	if(carry_flag_state) {
		*r = SET_BIT(*r, SET_BIT_0);
	} else {
		*r = UNSET_BIT(*r, UNSET_BIT_0);
	}
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void rotate_left_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	increment_clock_one_tick();
	bool carry_flag_state = get_carry_flag();
	set_carry_flag(IS_BIT_SET(value, 7));
	value = (value << 1);
	if(carry_flag_state) {
		value = SET_BIT(value, SET_BIT_0);
	} else {
		value = UNSET_BIT(value, UNSET_BIT_0);
	}
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void rotate_right_r(uint8_t* r) {
	increment_clock_one_tick();

	bool carry_flag_state = get_carry_flag();
	set_carry_flag(IS_BIT_SET(*r, 0));
	*r = (*r >> 1);
	if(carry_flag_state) {
		*r = SET_BIT(*r, SET_BIT_7);
	} else {
		*r = UNSET_BIT(*r, UNSET_BIT_7);
	}
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void rotate_right_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	increment_clock_one_tick();
	bool carry_flag_state = get_carry_flag();
	set_carry_flag(IS_BIT_SET(value, 0));
	value = (value >> 1);
	if(carry_flag_state) {
		value = SET_BIT(value, SET_BIT_7);
	} else {
		value = UNSET_BIT(value, UNSET_BIT_7);
	}
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void shift_left_arithmetic_r(uint8_t* r) {
	increment_clock_one_tick();

	set_carry_flag(IS_BIT_SET(*r, 7));
	*r = (*r << 1);
	*r = UNSET_BIT(*r, UNSET_BIT_0);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void shift_left_arithmetic_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	increment_clock_one_tick();
	set_carry_flag(IS_BIT_SET(value, 7));
	value = (value << 1);
	value = UNSET_BIT(value, UNSET_BIT_0);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void shift_right_arithmetic_r(uint8_t* r) {
	increment_clock_one_tick();

	set_carry_flag(IS_BIT_SET(*r, 0));
	bool bit_7_state = IS_BIT_SET(*r, 7);
	*r = (*r >> 1);
	if(bit_7_state) {
		*r = SET_BIT(*r, SET_BIT_7);
	} else {
		*r = UNSET_BIT(*r, UNSET_BIT_7);
	}
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void shift_right_arithmetic_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	increment_clock_one_tick();
	set_carry_flag(IS_BIT_SET(value, 0));
	bool bit_7_state = IS_BIT_SET(value, 7);
	value = (value >> 1);
	if(bit_7_state) {
		value = SET_BIT(value, SET_BIT_7);
	} else {
		value = UNSET_BIT(value, UNSET_BIT_7);
	}
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void shift_right_logical_r(uint8_t* r) {
	increment_clock_one_tick();

	set_carry_flag(IS_BIT_SET(*r, 0));
	*r = (*r >> 1);
	*r = UNSET_BIT(*r, UNSET_BIT_7);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void shift_right_logical_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	increment_clock_one_tick();
	set_carry_flag(IS_BIT_SET(value, 0));
	value = (value >> 1);
	value = UNSET_BIT(value, UNSET_BIT_7);
	set_half_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void swap_bits_r(uint8_t* r) {
	increment_clock_one_tick();

	*r = (*r << 4) | (*r >> 4);
	set_half_carry_flag(false);
	set_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(*r == 0);

	increment_pc();
	set_cb_prefix(false);
}

void swap_bits_rr(uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	value = (value << 4) | (value >> 4);
	set_half_carry_flag(false);
	set_carry_flag(false);
	set_sub_flag(false);
	set_zero_flag(value == 0);

	increment_clock_one_tick();
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void test_bit_n_r(uint8_t* r, uint8_t* n) {
	increment_clock_one_tick();

	set_half_carry_flag(true);
	set_sub_flag(false);
	set_zero_flag(!IS_BIT_SET(*r, *n));

	increment_pc();
	set_cb_prefix(false);
}

void test_bit_n_rr(uint8_t* n, uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	set_half_carry_flag(true);
	set_sub_flag(false);
	set_zero_flag(!IS_BIT_SET(value, *n));

	increment_pc();
	set_cb_prefix(false);
}

void reset_bit_n_r(uint8_t* r, uint8_t* n) {
	increment_clock_one_tick();

	*r = UNSET_BIT(*r, ~(1 << *n));

	increment_pc();
	set_cb_prefix(false);
}

void reset_bit_n_rr(uint8_t* n, uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	value = UNSET_BIT(value, ~(1 << *n));

	increment_clock_one_tick();
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}

void set_bit_n_r(uint8_t* r, uint8_t* n) {
	increment_clock_one_tick();

	*r = SET_BIT(*r, (1 << *n));

	increment_pc();
	set_cb_prefix(false);
}

void set_bit_n_rr(uint8_t* n, uint16_t* rr) {
	increment_clock_one_tick();

	increment_clock_one_tick();
	uint8_t value = address_bus_read(*rr);

	value = SET_BIT(value, (1 << *n));

	increment_clock_one_tick();
	address_bus_write(*rr, value);

	increment_pc();
	set_cb_prefix(false);
}
