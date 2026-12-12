#include <stdint.h>
#include <stdbool.h>

#ifndef WINDOW_Y_ADDRESS
#define WINDOW_Y_ADDRESS 0xFF4A
#endif
#ifndef WINDOW_X_ADDRESS
#define WINDOW_X_ADDRESS 0xFF4B
#endif
#ifndef LCD_CONTROL_ADDRESS
#define LCD_CONTROL_ADDRESS 0xFF40
#endif
#ifndef LY_COORDINATE_ADDRESS
#define LY_COORDINATE_ADDRESS 0xFF44
#endif
#ifndef LY_COORDINATE_COMPARE_ADDRESS
#define LY_COORDINATE_COMPARE_ADDRESS 0xFF45
#endif
#ifndef LCD_STATUS_ADDRESS
#define LCD_STATUS_ADDRESS 0xFF41
#endif
#ifndef BACKGROUND_Y_ADDRESS
#define BACKGROUND_Y_ADDRESS 0xFF42
#endif
#ifndef BACKGROUND_X_ADDRESS
#define BACKGROUND_X_ADDRESS 0xFF43
#endif
#ifndef BACKGROUND_PALETTE_ADDRESS
#define BACKGROUND_PALETTE_ADDRESS 0xFF47
#endif
#ifndef OBJECT_PALETTE_0_ADDRESS
#define OBJECT_PALETTE_0_ADDRESS 0xFF48
#endif
#ifndef OBJECT_PALETTE_1_ADDRESS
#define OBJECT_PALETTE_1_ADDRESS 0xFF49
#endif
#ifndef DMA_TRANSFER_ADDRESS
#define DMA_TRANSFER_ADDRESS 0xFF46
#endif

typedef struct {
	uint8_t* window_y;
	uint8_t* window_x;
	uint8_t* lcd_control;
	uint8_t* ly_coord;
	uint8_t* ly_compare;
	uint8_t* lcd_status;
	uint8_t* background_y;
	uint8_t* background_x;
	uint8_t* background_palette;
	uint8_t* object_palette_0;
	uint8_t* object_palette_1;
	uint8_t* dma_transfer; // While not technically part of the viewport registers, this is a flag for whether a DMA transfer from OAM is taking place

	//uint8_t background_palette_index; // Only used in CGB mode - omitted for now
	//uint8_t background_palette_data; // Only used in CGB mode - omitted for now
	//uint8_t object_palette_index; // Only used in CGB mode - omitted for now
	//uint8_t object_palette_data; // Only used in CGB mode - omitted for now
} viewport_registers;

typedef struct {
	uint8_t object_y;
	uint8_t object_x;
	uint8_t tile_index;
	uint8_t object_attributes;
} oam_struct;

extern viewport_registers* viewport_registers_ptr;

bool init_viewport_registers();
oam_struct oam_builder(uint8_t object_y, uint8_t object_x, uint8_t tile_index, uint8_t object_attributes);


