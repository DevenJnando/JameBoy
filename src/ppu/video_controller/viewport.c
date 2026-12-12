#include <stdio.h>
#include "viewport.h"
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
