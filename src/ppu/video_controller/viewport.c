#include <stdio.h>
#include "viewport.h"
#include "../../utils/common.h"
#include "../../logger/logger.h"
#include "../../sm83/address_bus.h"

viewport_registers* viewport_registers_ptr;
viewport_registers vp_registers = {NULL};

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

	return true;
}

oam_struct oam_builder(uint8_t object_y, uint8_t object_x, uint8_t tile_index, uint8_t object_attributes) {
	oam_struct oam_entry;
	oam_entry.object_y = object_y;
	oam_entry.object_x = object_x;
	oam_entry.tile_index = tile_index;
	oam_entry.object_attributes = object_attributes;
	return oam_entry;
}

void update_lcd_control_register(uint8_t value) {
	enable_ppu(IS_BIT_SET(value, CTRL_LCD_PPU_ENABLE_POS));
	set_second_bg_win_map(IS_BIT_SET(value, CTRL_WIN_TILEMAP_POS));
	enable_window(IS_BIT_SET(value, CTRL_WIN_ENABLE_POS));
	set_bg_win_addr_mode(IS_BIT_SET(value, CTRL_BG_WIN_ADDR_MODE_POS));
	set_second_bg_map(IS_BIT_SET(value, CTRL_BG_TILEMAP_AREA_POS));
	set_8_16_obj_size(IS_BIT_SET(value, CTRL_OBJ_SIZE_POS));
	enable_objects(IS_BIT_SET(value, CTRL_OBJ_ENABLE_POS));
	set_bg_win_priority(IS_BIT_SET(value, CTRL_BG_WIN_PRIO_POS));
}

bool ppu_enabled() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_LCD_PPU_ENABLE_POS);
}

bool use_second_bg_win_map() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_WIN_TILEMAP_POS);
}

bool window_enabled() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_WIN_ENABLE_POS);
}

bool bg_win_unsigned_addr_mode() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_BG_WIN_ADDR_MODE_POS);
}

bool use_second_bg_map() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_BG_TILEMAP_AREA_POS);
}

bool use_8_16_obj_size() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_OBJ_SIZE_POS);
}

bool objects_enabled() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_OBJ_ENABLE_POS);
}

bool bg_win_priority() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_control), CTRL_BG_WIN_PRIO_POS);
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

void update_lcd_status_register(uint8_t value) {
	select_lyc_eq_ly(IS_BIT_SET(value, STAT_LYC_LY_SEL_POS));
	select_mode_2(IS_BIT_SET(value, STAT_MODE_2_SEL_POS));
	select_mode_1(IS_BIT_SET(value, STAT_MODE_1_SEL_POS));
	select_mode_0(IS_BIT_SET(value, STAT_MODE_0_SEL_POS));
}

bool lyc_eq_ly_select() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_LYC_LY_SEL_POS);
}

bool mode_2_select() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_MODE_2_SEL_POS);
}

bool mode_1_select() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_MODE_1_SEL_POS);
}

bool mode_0_select() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_MODE_0_SEL_POS);
}

bool lyc_eq_ly() {
	return IS_BIT_SET(*(viewport_registers_ptr->lcd_status), STAT_LYC_LY_EQ_POS);
}

uint8_t get_ppu_mode() {
	return (*(viewport_registers_ptr->lcd_status) & STAT_PPU_MODE_MASK);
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
