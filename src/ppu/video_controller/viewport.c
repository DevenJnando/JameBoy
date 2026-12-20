#include <stdio.h>
#include "viewport.h"
#include "../../utils/common.h"
#include "../../logger/logger.h"
#include "../../sm83/address_bus.h"
#include "../../sm83/interrupts.h"

viewport_registers* viewport_registers_ptr;
viewport_registers vp_registers = {NULL};
bool reset_scanlines = false;
bool ppu_mode_changed = false;

uint8_t current_background_palette[4] = {0, 1, 2, 3};
uint8_t current_obj_0_palette[4] = {0, 1, 2, 3};
uint8_t current_obj_1_palette[4] = {0, 1, 2, 3};

const SDL_Color green_blank_screen = {215, 255, 60, 255};
const SDL_Color green_colour_palette[4] = { // R, G, B, A
	{190, 210, 70, 255}, // WHITE
	{125, 140, 45, 255}, // LIGHT GRAY
	{78, 85, 29, 255}, // DARK GRAY
	{50, 55, 20, 255}, // BLACK
};


bool init_viewport_registers() {
	viewport_registers_ptr = &vp_registers;
	if(!viewport_registers_ptr) {
		write_to_logger("Viewport struct points to a null pointer. \n", 0);
		return false;
	}

	viewport_registers_ptr->window_y = (uint8_t*)&memory_map[WINDOW_Y_ADDRESS];
	viewport_registers_ptr->window_x = (uint8_t*)&memory_map[WINDOW_X_ADDRESS];
	viewport_registers_ptr->lcd_control = (uint8_t*)&memory_map[LCD_CONTROL_ADDRESS];
	viewport_registers_ptr->ly_coord = (uint8_t*)&memory_map[LY_COORDINATE_ADDRESS];
	viewport_registers_ptr->ly_compare = (uint8_t*)&memory_map[LY_COORDINATE_COMPARE_ADDRESS];
	viewport_registers_ptr->lcd_status = (uint8_t*)&memory_map[LCD_STATUS_ADDRESS];
	viewport_registers_ptr->background_y = (uint8_t*)&memory_map[BACKGROUND_Y_ADDRESS];
	viewport_registers_ptr->background_x = (uint8_t*)&memory_map[BACKGROUND_X_ADDRESS];
	viewport_registers_ptr->background_palette = (uint8_t*)&memory_map[BACKGROUND_PALETTE_ADDRESS];
	viewport_registers_ptr->object_palette_0 = (uint8_t*)&memory_map[OBJECT_PALETTE_0_ADDRESS];
	viewport_registers_ptr->object_palette_1 = (uint8_t*)&memory_map[OBJECT_PALETTE_1_ADDRESS];
	viewport_registers_ptr->dma_transfer = (uint8_t*)&memory_map[DMA_TRANSFER_ADDRESS];

	*(viewport_registers_ptr->window_y) = 0x00;
	*(viewport_registers_ptr->window_x) = 0x00;
	*(viewport_registers_ptr->lcd_control) = 0x91;
	*(viewport_registers_ptr->ly_coord) = 0x00;
	*(viewport_registers_ptr->ly_compare) = 0x00;
	*(viewport_registers_ptr->lcd_status) = 0x85;
	*(viewport_registers_ptr->background_y) = 0x00;
	*(viewport_registers_ptr->background_x) = 0x00;
	*(viewport_registers_ptr->background_palette) = 0xFC;
	*(viewport_registers_ptr->object_palette_0) = 0xFF;
	*(viewport_registers_ptr->object_palette_1) = 0xFF;
	*(viewport_registers_ptr->dma_transfer) = 0xFF;

	return true;
}

void update_lcd_control_register(uint8_t value) {
	bool ppu_enabled_old = ppu_enabled();
	enable_ppu(IS_BIT_SET(value, CTRL_LCD_PPU_ENABLE_POS));
	set_second_bg_win_map(IS_BIT_SET(value, CTRL_WIN_TILEMAP_POS));
	enable_window(IS_BIT_SET(value, CTRL_WIN_ENABLE_POS));
	set_bg_win_addr_mode(IS_BIT_SET(value, CTRL_BG_WIN_ADDR_MODE_POS));
	set_second_bg_map(IS_BIT_SET(value, CTRL_BG_TILEMAP_AREA_POS));
	set_8_16_obj_size(IS_BIT_SET(value, CTRL_OBJ_SIZE_POS));
	enable_objects(IS_BIT_SET(value, CTRL_OBJ_ENABLE_POS));
	set_bg_win_priority(IS_BIT_SET(value, CTRL_BG_WIN_PRIO_POS));

	bool ppu_enabled_current = ppu_enabled();
	if(ppu_enabled_old != ppu_enabled_current) {
		reset_scanlines = true; // Very important check if the LCD was disabled and is now enabled, the scanlines must subsequently update from the top of the screen.
	}
}

bool ppu_enabled() {
	bool is_enabled = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_LCD_PPU_ENABLE_POS);
	return is_enabled;
}

bool use_second_bg_win_map() {
	bool use_second_map = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_WIN_TILEMAP_POS);
	return use_second_map;
}

bool window_enabled() {
	bool is_enabled = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_WIN_ENABLE_POS);
	return is_enabled;
}

bool bg_win_unsigned_addr_mode() {
	bool use_unsigned_mode = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_BG_WIN_ADDR_MODE_POS);
	return use_unsigned_mode;
}

bool use_second_bg_map() {
	bool use_second_map = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_BG_TILEMAP_AREA_POS);
	return use_second_map;
}

bool use_8_16_obj_size() {
	bool use_16_size = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_OBJ_SIZE_POS);
	return use_16_size;
}

bool objects_enabled() {
	bool is_enabled = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_OBJ_ENABLE_POS);IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_OBJ_ENABLE_POS);
	return is_enabled;
}

bool bg_win_priority() {
	bool has_priority = IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_BG_WIN_PRIO_POS);
	return has_priority;
}

void enable_ppu(bool enable) {
	if(enable) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_LCD_PPU_ENABLE_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_LCD_PPU_ENABLE_MASK);
	}
}

void set_second_bg_win_map(bool second_map) {
	if(second_map) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_WIN_TILEMAP_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_WIN_TILEMAP_MASK);
	}
}

void enable_window(bool enable) {
	if(enable) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_WIN_ENABLE_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_WIN_ENABLE_MASK);
	}
}

void set_bg_win_addr_mode(bool unsigned_addr_mode) {
	if(unsigned_addr_mode) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_BG_WIN_ADDR_MODE_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_BG_WIN_ADDR_MODE_MASK);
	}
}

void set_second_bg_map(bool second_map) {
	if(second_map) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_BG_TILEMAP_AREA_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_BG_TILEMAP_AREA_MASK);
	}
}

void set_8_16_obj_size(bool obj_8_16) {
	if(obj_8_16) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_OBJ_SIZE_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_OBJ_SIZE_MASK);
	}
}

void enable_objects(bool enable) {
	if(enable) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_OBJ_ENABLE_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_OBJ_ENABLE_MASK);
	}
}

void set_bg_win_priority(bool priority) {
	if(priority) {
		*(viewport_registers_ptr->lcd_control) = SET_BIT(*(viewport_registers_ptr->lcd_control), SET_CTRL_BG_WIN_PRIO_MASK);
	} else {
		*(viewport_registers_ptr->lcd_control) = UNSET_BIT(*(viewport_registers_ptr->lcd_control), UNSET_CTRL_BG_WIN_PRIO_MASK);
	}
}

void compare_lyc_to_ly() {
	uint8_t ly_value = *(viewport_registers_ptr->ly_coord);
	uint8_t lyc_value = *(viewport_registers_ptr->ly_compare);
	if(ly_value == lyc_value) {
		*(viewport_registers_ptr->lcd_status) = SET_BIT(*(viewport_registers_ptr->lcd_status), SET_STAT_LYC_LY_EQ_MASK);
	} else {
		*(viewport_registers_ptr->lcd_status) = SET_BIT(*(viewport_registers_ptr->lcd_status), UNSET_STAT_LYC_LY_EQ_MASK);
	}
	if(ppu_enabled() && lyc_eq_ly_select() && lyc_eq_ly()) {
		set_stat_flag();
	}
}

void update_lcd_status_register(uint8_t value) {
	select_lyc_eq_ly(IS_BIT_SET(value, STAT_LYC_LY_SEL_POS));
	select_mode_2(IS_BIT_SET(value, STAT_MODE_2_SEL_POS));
	select_mode_1(IS_BIT_SET(value, STAT_MODE_1_SEL_POS));
	select_mode_0(IS_BIT_SET(value, STAT_MODE_0_SEL_POS));
}

bool lyc_eq_ly_select() {
	bool use_lyc_eq_ly = IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_LYC_LY_SEL_POS);
	return use_lyc_eq_ly;
}

bool mode_2_select() {
	bool mode_2 = IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_MODE_2_SEL_POS);
	return mode_2;
}

bool mode_1_select() {
	bool mode_1 = IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_MODE_1_SEL_POS);
	return mode_1;
}

bool mode_0_select() {
	bool mode_0 = IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_MODE_0_SEL_POS);
	return mode_0;
}

bool lyc_eq_ly() {
	bool eq_ly = IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_LYC_LY_EQ_POS);
	return eq_ly;
}

uint8_t get_ppu_mode() {
	return (*(viewport_registers_ptr->lcd_status) & STAT_PPU_MODE_MASK);
}

void set_ppu_mode(uint8_t mode) {
	if(mode >= 0 || mode <= 3) {
		uint8_t old_mode = get_ppu_mode();
		*(viewport_registers_ptr->lcd_status) = (*(viewport_registers_ptr->lcd_status) & ~0x03) | (mode & 0x03);
		uint8_t new_mode = get_ppu_mode();
		if(new_mode != old_mode) {
			ppu_mode_changed = true;
		}
	}
}

void select_lyc_eq_ly(bool sel) {
	if(sel) {
		*(viewport_registers_ptr->lcd_status) = SET_BIT(*(viewport_registers_ptr->lcd_status), SET_STAT_LYC_LY_SEL_MASK);
	} else {
		*(viewport_registers_ptr->lcd_status) = UNSET_BIT(*(viewport_registers_ptr->lcd_status), UNSET_STAT_LYC_LY_SEL_MASK);
	}
}

void select_mode_2(bool sel) {
	if(sel) {
		*(viewport_registers_ptr->lcd_status) = SET_BIT(*(viewport_registers_ptr->lcd_status), SET_STAT_MODE_2_SEL_MASK);
	} else {
		*(viewport_registers_ptr->lcd_status) = UNSET_BIT(*(viewport_registers_ptr->lcd_status), UNSET_STAT_MODE_2_SEL_MASK);
	}
}

void select_mode_1(bool sel) {
	if(sel) {
		*(viewport_registers_ptr->lcd_status) = SET_BIT(*(viewport_registers_ptr->lcd_status), SET_STAT_MODE_1_SEL_MASK);
	} else {
		*(viewport_registers_ptr->lcd_status) = UNSET_BIT(*(viewport_registers_ptr->lcd_status), UNSET_STAT_MODE_1_SEL_MASK);
	}
}

void select_mode_0(bool sel) {
	if(sel) {
		*(viewport_registers_ptr->lcd_status) = SET_BIT(*(viewport_registers_ptr->lcd_status), SET_STAT_MODE_0_SEL_MASK);
	} else {
		*(viewport_registers_ptr->lcd_status) = UNSET_BIT(*(viewport_registers_ptr->lcd_status), UNSET_STAT_MODE_0_SEL_MASK);
	}
}

void write_to_palette_register(uint16_t address) {
	uint8_t palette_value = address_bus_read(address);
	switch(address) {
		case BACKGROUND_PALETTE_ADDRESS:
			set_palette(palette_value, current_background_palette);
			break;
		case OBJECT_PALETTE_0_ADDRESS:
			set_palette(palette_value, current_obj_0_palette);
			break;
		case OBJECT_PALETTE_1_ADDRESS:
			set_palette(palette_value, current_obj_1_palette);
			break;
	}
}

void set_palette(uint8_t value, uint8_t* palette) {
	palette[0] = (value & 0b00000011);
	palette[1] = (value & 0b00001100) >> 2;
	palette[2] = (value & 0b00110000) >> 4;
	palette[3] = (value & 0b11000000) >> 6;
}
