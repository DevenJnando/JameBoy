#include <string.h>
#include "ppu.h"
#include "../video_controller/viewport.h"
#include "../../sm83/interrupts.h"
#include "../../sm83/address_bus.h"
#include "../../logger/logger.h"

fifo_queue background_fifo;
fifo_queue object_fifo;
fifo_queue* background_fifo_ptr = &background_fifo;
fifo_queue* object_fifo_ptr = &object_fifo;

oam_struct obj_buffer[MAX_OBJS_PER_SCANLINE];
uint16_t oam_index = OAM_START_ADDRESS;
uint8_t obj_buffer_count = 0;

uint8_t pixels_on_screen[LCD_SCREEN_HEIGHT][LCD_SCREEN_WIDTH];
uint16_t scanline_dot_counter = 0;
uint32_t ppu_clock_cycle_counter = 0;

void init_ppu() {
	if(!init_viewport_registers()) {
		write_to_logger("Failed to initialise PPU. Could not allocate register addresses/values. \n", 0);
		exit(1);
	} else {
		write_to_logger("Initialised PPU register with the following addresses + values: \n", 0);
		write_to_logger("WY address: %.4X WY value: %.2X \n WX address: %.4X WY value: %.2X \n LCDC address: %.4X WY value: %.2X \n LY address: %.4X WY value: %.2X \n LYC address: %.4X WY value: %.2X \n STAT address: %.4X WY value: %.2X \n SCY address: %.4X WY value: %.2X \n SCX address: %.4X WY value: %.2X \n BGP address: %.4X WY value: %.2X \n OBP0 address: %.4X WY value: %.2X \n OBP1 address: %.4X WY value: %.2X \n DMA address: %.4X WY value: %.2X \n",
			24,
			viewport_registers_ptr->window_y, *(viewport_registers_ptr->window_y),
			viewport_registers_ptr->window_x, *(viewport_registers_ptr->window_x),
			viewport_registers_ptr->lcd_control, *(viewport_registers_ptr->lcd_control),
			viewport_registers_ptr->ly_coord, *(viewport_registers_ptr->ly_coord),
			viewport_registers_ptr->ly_compare, *(viewport_registers_ptr->ly_compare),
			viewport_registers_ptr->lcd_status, *(viewport_registers_ptr->lcd_status),
			viewport_registers_ptr->background_y, *(viewport_registers_ptr->background_y),
			viewport_registers_ptr->background_x, *(viewport_registers_ptr->background_x),
			viewport_registers_ptr->background_palette, *(viewport_registers_ptr->background_palette),
			viewport_registers_ptr->object_palette_0, *(viewport_registers_ptr->object_palette_0),
			viewport_registers_ptr->object_palette_1, *(viewport_registers_ptr->object_palette_1),
			viewport_registers_ptr->dma_transfer, *(viewport_registers_ptr->dma_transfer));
	}
	memset(pixels_on_screen, 0, sizeof(pixels_on_screen));
}

void reset_ppu() {
	scanline_dot_counter = 0;
	ppu_clock_cycle_counter = 0;
	*(viewport_registers_ptr->ly_coord) = 0;
	set_ppu_mode(OAM_SCAN);
	reset_scanlines = false;
}

void execute_one_full_ppu_cycle() {
	if(ppu_enabled()) {
		if(reset_scanlines) {
			// Only triggers upon the LCD re-enabling. Resets the PPU to draw from the top of the screen from cycle 0.
			reset_ppu();
		}
		if(get_ppu_mode() == OAM_SCAN) {
			// Search for objects to be drawn on screen
			oam_mode_behaviour();
			if(scanline_dot_counter == END_OF_OAM_SEARCH) {
				set_ppu_mode(PIXEL_TRANSFER);
			}
		}
		if(get_ppu_mode() == PIXEL_TRANSFER) {
			// Sending individual pixels to screen for rendering
			pixel_transfer_mode_behaviour();
		}
		if(get_ppu_mode() == HBLANK) {
			// Waiting for the end of the current scanline
			hblank_mode_behaviour();
		}
		if(get_ppu_mode() == VBLANK) {
			// Waiting for the end of the current frame
			vblank_mode_behaviour();
		}
		scanline_dot_counter+=1;
		ppu_clock_cycle_counter+=1;
	}
}

void oam_mode_behaviour() {
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		ppu_mode_changed = false;
	}
	if(scanline_dot_counter % 2 != 0 && 
	   obj_buffer_count != MAX_OBJS_PER_SCANLINE) {
		uint8_t current_y_pos = *(viewport_registers_ptr->ly_coord) + OBJ_Y_OFFSET;
		uint8_t sprite_height = use_8_16_obj_size() ? OBJ_16_HEIGHT : OBJ_8_HEIGHT;
		oam_struct sprite_data = oam_builder(&oam_index, memory_map);
		if(current_y_pos >= sprite_data.object_y && 
		   current_y_pos < (sprite_data.object_y + sprite_height)) {
			obj_buffer[obj_buffer_count] = sprite_data;
			obj_buffer_count+=1;
		}
	}
}

void pixel_transfer_mode_behaviour() {
	// TODO
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		ppu_mode_changed = false;
	}
}

void hblank_mode_behaviour() {
	// TODO
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		ppu_mode_changed = false;
	}
}

void vblank_mode_behaviour() {
	// TODO
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		ppu_mode_changed = false;
	}
}

void conditional_stat_interrupt() {
	if(lyc_eq_ly() && lyc_eq_ly_select()
		|| get_ppu_mode() == OAM_SCAN && mode_2_select()
		|| get_ppu_mode() == VBLANK && mode_1_select()
		|| get_ppu_mode() == HBLANK && mode_0_select()) {
		set_stat_flag();
	}
}

