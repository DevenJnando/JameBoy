#include <stdint.h>
#include <stdbool.h>
#include <SDL3/SDL.h>

// Addresses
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

// LCD Control Bit Positions
#ifndef CTRL_LCD_PPU_ENABLE_POS
#define CTRL_LCD_PPU_ENABLE_POS 7
#endif
#ifndef CTRL_WIN_TILEMAP_POS
#define CTRL_WIN_TILEMAP_POS 6
#endif
#ifndef CTRL_WIN_ENABLE_POS
#define CTRL_WIN_ENABLE_POS 5
#endif
#ifndef CTRL_BG_WIN_ADDR_MODE_POS
#define CTRL_BG_WIN_ADDR_MODE_POS 4
#endif
#ifndef CTRL_BG_TILEMAP_AREA_POS
#define CTRL_BG_TILEMAP_AREA_POS 3
#endif
#ifndef CTRL_OBJ_SIZE_POS
#define CTRL_OBJ_SIZE_POS 2
#endif
#ifndef CTRL_OBJ_ENABLE_POS
#define CTRL_OBJ_ENABLE_POS 1
#endif
#ifndef CTRL_BG_WIN_PRIO_POS
#define CTRL_BG_WIN_PRIO_POS 0
#endif

// LCD Status Bit Positions
#ifndef STAT_LYC_LY_SEL_POS
#define STAT_LYC_LY_SEL_POS 6
#endif
#ifndef STAT_MODE_2_SEL_POS
#define STAT_MODE_2_SEL_POS 5
#endif
#ifndef STAT_MODE_1_SEL_POS
#define STAT_MODE_1_SEL_POS 4
#endif
#ifndef STAT_MODE_0_SEL_POS
#define STAT_MODE_0_SEL_POS 3
#endif
#ifndef STAT_LYC_LY_EQ_POS
#define STAT_LYC_LY_EQ_POS 2
#endif

// PPU Status Mask
#ifndef STAT_PPU_MODE_MASK
#define STAT_PPU_MODE_MASK 0b00000011
#endif

// LCD Control Masks
#ifndef SET_CTRL_LCD_PPU_ENABLE_MASK
#define SET_CTRL_LCD_PPU_ENABLE_MASK (1 << CTRL_LCD_PPU_ENABLE_POS)
#endif
#ifndef SET_CTRL_WIN_TILEMAP_MASK
#define SET_CTRL_WIN_TILEMAP_MASK (1 << CTRL_WIN_TILEMAP_POS)
#endif
#ifndef SET_CTRL_WIN_ENABLE_MASK
#define SET_CTRL_WIN_ENABLE_MASK (1 << CTRL_WIN_ENABLE_POS)
#endif
#ifndef SET_CTRL_BG_WIN_ADDR_MODE_MASK
#define SET_CTRL_BG_WIN_ADDR_MODE_MASK (1 << CTRL_BG_WIN_ADDR_MODE_POS)
#endif
#ifndef SET_CTRL_BG_TILEMAP_AREA_MASK
#define SET_CTRL_BG_TILEMAP_AREA_MASK (1 << CTRL_BG_TILEMAP_AREA_POS)
#endif
#ifndef SET_CTRL_OBJ_SIZE_MASK
#define SET_CTRL_OBJ_SIZE_MASK (1 << CTRL_OBJ_SIZE_POS)
#endif
#ifndef SET_CTRL_OBJ_ENABLE_MASK
#define SET_CTRL_OBJ_ENABLE_MASK (1 << CTRL_OBJ_ENABLE_POS)
#endif
#ifndef SET_CTRL_BG_WIN_PRIO_MASK
#define SET_CTRL_BG_WIN_PRIO_MASK (1 << CTRL_BG_WIN_PRIO_POS)
#endif
#ifndef UNSET_CTRL_LCD_PPU_ENABLE_MASK
#define UNSET_CTRL_LCD_PPU_ENABLE_MASK (0 << CTRL_LCD_PPU_ENABLE_POS)
#endif
#ifndef UNSET_CTRL_WIN_TILEMAP_MASK
#define UNSET_CTRL_WIN_TILEMAP_MASK (0 << CTRL_WIN_TILEMAP_POS)
#endif
#ifndef UNSET_CTRL_WIN_ENABLE_MASK
#define UNSET_CTRL_WIN_ENABLE_MASK (0 << CTRL_WIN_ENABLE_POS)
#endif
#ifndef UNSET_CTRL_BG_WIN_ADDR_MODE_MASK
#define UNSET_CTRL_BG_WIN_ADDR_MODE_MASK (0 << CTRL_BG_WIN_ADDR_MODE_POS)
#endif
#ifndef UNSET_CTRL_BG_TILEMAP_AREA_MASK
#define UNSET_CTRL_BG_TILEMAP_AREA_MASK (0 << CTRL_BG_TILEMAP_AREA_POS)
#endif
#ifndef UNSET_CTRL_OBJ_SIZE_MASK
#define UNSET_CTRL_OBJ_SIZE_MASK (0 << CTRL_OBJ_SIZE_POS)
#endif
#ifndef UNSET_CTRL_OBJ_ENABLE_MASK
#define UNSET_CTRL_OBJ_ENABLE_MASK (0 << CTRL_OBJ_ENABLE_POS)
#endif
#ifndef UNSET_CTRL_BG_WIN_PRIO_MASK
#define UNSET_CTRL_BG_WIN_PRIO_MASK (0 << CTRL_BG_WIN_PRIO_POS)
#endif

// LCD Status Masks
#ifndef SET_STAT_LYC_LY_SEL_MASK
#define SET_STAT_LYC_LY_SEL_MASK (1 << STAT_LYC_LY_SEL_POS)
#endif
#ifndef SET_STAT_MODE_2_SEL_MASK
#define SET_STAT_MODE_2_SEL_MASK (1 << STAT_MODE_2_SEL_POS)
#endif
#ifndef SET_STAT_MODE_1_SEL_MASK
#define SET_STAT_MODE_1_SEL_MASK (1 << STAT_MODE_1_SEL_POS)
#endif
#ifndef SET_STAT_MODE_0_SEL_MASK
#define SET_STAT_MODE_0_SEL_MASK (1 << STAT_MODE_0_SEL_POS)
#endif
#ifndef SET_STAT_LYC_LY_EQ_MASK
#define SET_STAT_LYC_LY_EQ_MASK (1 << STAT_LYC_LY_EQ_POS)
#endif
#ifndef UNSET_STAT_LYC_LY_SEL_MASK
#define UNSET_STAT_LYC_LY_SEL_MASK (0 << STAT_LYC_LY_SEL_POS)
#endif
#ifndef UNSET_STAT_MODE_2_SEL_MASK
#define UNSET_STAT_MODE_2_SEL_MASK (0 << STAT_MODE_2_SEL_POS)
#endif
#ifndef UNSET_STAT_MODE_1_SEL_MASK
#define UNSET_STAT_MODE_1_SEL_MASK (0 << STAT_MODE_1_SEL_POS)
#endif
#ifndef UNSET_STAT_MODE_0_SEL_MASK
#define UNSET_STAT_MODE_0_SEL_MASK (0 << STAT_MODE_0_SEL_POS)
#endif
#ifndef UNSET_STAT_LYC_LY_EQ_MASK
#define UNSET_STAT_LYC_LY_EQ_MASK (0 << STAT_LYC_LY_EQ_POS)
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

extern viewport_registers* viewport_registers_ptr;
extern bool reset_scanlines;
extern bool ppu_mode_changed;

extern uint8_t current_background_palette[4];
extern uint8_t current_obj_0_palette[4];
extern uint8_t current_obj_1_palette[4];

extern const SDL_Color green_blank_screen;
extern const SDL_Color green_colour_palette[4];

// Register init
bool init_viewport_registers();

// LCD control functions

//Master LCD control write function
void update_lcd_control_register(uint8_t value);

bool ppu_enabled();
bool use_second_bg_win_map();
bool window_enabled();
bool bg_win_unsigned_addr_mode();
bool use_second_bg_map();
bool use_8_16_obj_size();
bool objects_enabled();
bool bg_win_priority();

void enable_ppu(bool enable);
void set_second_bg_win_map(bool second_map);
void enable_window(bool enable);
void set_bg_win_addr_mode(bool unsigned_addr_mode);
void set_second_bg_map(bool second_map);
void set_8_16_obj_size(bool obj_8_16);
void enable_objects(bool enable);
void set_bg_win_priority(bool priority); // This one enables/disables bg + win in DMG mode and sets priority in CGB mode

// LY/LYC functions
void compare_lyc_to_ly();

// LCD status functions
void update_lcd_status_register(uint8_t value);

bool lyc_eq_ly_select();
bool mode_2_select();
bool mode_1_select();
bool mode_0_select();
bool lyc_eq_ly();
uint8_t get_ppu_mode(); // Uses bits 0 and 1 of the status register to get mode 0, 1, 2 or 3 (00, 01, 10, 11)
void set_ppu_mode(uint8_t mode); // Uses bits 0 and 1 of the status register to set mode 0, 1, 2 or 3 (00, 01, 10, 11)

void select_lyc_eq_ly(bool sel);
void select_mode_2(bool sel);
void select_mode_1(bool sel);
void select_mode_0(bool sel);

// Palette functions
void write_to_palette_register(uint16_t address);
void set_palette(uint8_t value, uint8_t* palette);