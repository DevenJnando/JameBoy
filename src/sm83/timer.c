#include <stdio.h>
#include <stdlib.h>
#include "../utils/common.h"
#include "../ppu/ppu_core/dma_module.h"
#include "../ppu/ppu_core/ppu.h"
#include "../logger/logger.h"
#include "timer.h"
#include "interrupts.h"
#include "address_bus.h"

uint16_t sm83_system_clock = 0x0000;
bool tima_overflow = false;
bool tma_overwrote_tima = false;
bool ime_request = false;

uint8_t* timer_div = &memory_map[DIV_ADDRESS];
uint8_t* timer_tima = &memory_map[TIMA_ADDRESS];
uint8_t* timer_tma = &memory_map[TMA_ADDRESS];
uint8_t* timer_tac = &memory_map[TAC_ADDRESS];

void init_timer() {
	sm83_system_clock = 0xABCC;
	*timer_div = 0xAB;
	*timer_tima = 0x00;
	*timer_tma = 0x00;
	*timer_tac = 0x00;
}

uint16_t get_clock_value() {
	return sm83_system_clock;
}

void advance_clock_timer(const uint8_t cycles) {
	//TODO: Implement halt behaviour.
	const uint16_t old_clock_value = sm83_system_clock;
	for(uint8_t i = 0; i < cycles; i++) {
		sm83_system_clock+=1;
		execute_one_full_ppu_cycle();
	}
	*timer_div = sm83_system_clock >> 8;
	if(tma_overwrote_tima) {
		//printf("Overwrote TIMA with TMA on this cycle \n");
		tma_overwrote_tima = false;
	}
	if(tima_overflow) {
		//printf("Timer overflowed on this cycle \n");
		*timer_tima = *timer_tma;
		set_timer_flag();
		tima_overflow = false;
		tma_overwrote_tima = true;
	}
	if(!tima_overflow) {
		if(check_for_tima_increment(old_clock_value, false)) {
			increment_tima();
		}
	}
}

void reset_timer() {
	const uint16_t old_clock_value = sm83_system_clock;
	sm83_system_clock = 0x0000;
	if(check_for_tima_increment(old_clock_value, false)) {
		increment_tima();
	}
	*timer_div = sm83_system_clock >> 8;
}

bool check_for_falling_edge(const uint16_t old_value, const uint16_t new_value, const uint8_t selected_bit) {
	bool selected_bit_was_set = IS_BIT_SET(old_value, selected_bit);
	bool selected_bit_is_set = IS_BIT_SET(new_value, selected_bit);
	if(selected_bit_was_set && !selected_bit_is_set) {
		return true;
	} else {
		return false;
	}
}

uint8_t get_selected_bit() {
	uint8_t selected_bit;
	uint8_t selected_clock = *timer_tac & 0x03;
	switch(selected_clock) {
		case 0:
			selected_bit = 9;
			break;
		case 1:
			selected_bit = 3;
			break;
		case 2:
			selected_bit = 5;
			break;
		case 3:
			selected_bit = 7;
			break;
		default:
			write_to_logger("Invalid tac bit (%d) provided. Available bits are 0-3. \n", 1, selected_clock);
			exit(1);
	}
	return selected_bit;
}

bool check_for_tima_increment(const uint16_t old_clock_value, bool disabled_this_cycle) {
	bool tac_enabled = IS_BIT_SET(*timer_tac, 2);
	if(disabled_this_cycle) {
		uint8_t selected_bit = get_selected_bit();
		if(IS_BIT_SET(sm83_system_clock, selected_bit)) {
			return true;
		} 
		return false;
	}
	if(tac_enabled) {
		uint8_t selected_bit = get_selected_bit();
		if(check_for_falling_edge(old_clock_value, sm83_system_clock, selected_bit)) {
			return true;
		}
		return false;
	}
	return false;
}

void increment_tima() {
	if(*timer_tima == 0xFF) {
		tima_overflow = true;
		*timer_tima+=1;
	} else {
		*timer_tima+=1;
	}
}

void increment_clock_one_tick() {
	// A functional T cycle is 1MHz whereas the operating frequency is 4MHz, therefore one M tick is 4 clock cycles.

	advance_clock_timer(4);
	if(dma_transfer_in_progress) {
		single_byte_dma_copy();
	}
	if(ime_request) {
		toggle_master_interrupt(true);
		ime_request = false;
	}
}

void request_ime() {
	ime_request = true;
}