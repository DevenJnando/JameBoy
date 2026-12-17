#include "ppu.h"
#include "../video_controller/viewport.h"
#include "../../sm83/interrupts.h"
#include "../../logger/logger.h"

fifo_queue background_fifo;
fifo_queue object_fifo;
fifo_queue* background_fifo_ptr = &background_fifo;
fifo_queue* object_fifo_ptr = &object_fifo;
uint16_t scanline_pixel_counter = 1;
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
}

void reset_ppu() {
	scanline_pixel_counter = 1;
	*(viewport_registers_ptr->ly_coord) = 0;
	set_ppu_mode(HBLANK);
}

void execute_one_full_ppu_cycle() {
	if(ppu_enabled()) {
		if(reset_scanlines) {
			reset_ppu();
		}
		if(get_ppu_mode() == OAM_SCAN) {
			// Search for objects to be drawn on screen
			oam_mode_behaviour();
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
		scanline_pixel_counter+=1;
		ppu_clock_cycle_counter+=1;
	}
}

void oam_mode_behaviour() {
	// TODO
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		ppu_mode_changed = false;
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
	if(reset_scanlines) {
		reset_scanlines = false;
	}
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

