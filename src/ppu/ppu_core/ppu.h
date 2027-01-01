#include "structs.h"
#ifndef LCD_SCREEN_WIDTH
#define LCD_SCREEN_WIDTH 160
#endif
#ifndef LCD_SCREEN_HEIGHT
#define LCD_SCREEN_HEIGHT 144
#endif
#ifndef OAM_START_ADDRESS
#define OAM_START_ADDRESS 0xFE00
#endif
#ifndef FULL_FRAME
#define FULL_FRAME 70224
#endif
#ifndef MAX_OBJS_PER_SCANLINE
#define MAX_OBJS_PER_SCANLINE 10
#endif
#ifndef OBJ_X_OFFSET
#define OBJ_X_OFFSET 8
#endif
#ifndef OBJ_Y_OFFSET
#define OBJ_Y_OFFSET 16
#endif
#ifndef OBJ_8_HEIGHT
#define OBJ_8_HEIGHT 8
#endif
#ifndef OBJ_16_HEIGHT
#define OBJ_16_HEIGHT 16
#endif
#ifndef END_OF_OAM_SEARCH
#define END_OF_OAM_SEARCH 79
#endif
#ifndef END_OF_PIXEL_FETCHING
#define END_OF_PIXEL_FETCHING 20
#endif
#ifndef EARLY_END_OF_SCANLINE
#define EARLY_END_OF_SCANLINE 452
#endif
#ifndef END_OF_SCANLINE
#define END_OF_SCANLINE 456
#endif
#ifndef RESET_LY_LINE
#define RESET_LY_LINE 153
#endif
#ifndef END_OF_VBLANK
#define END_OF_VBLANK 154
#endif

#ifndef DEFAULT_TILE_INDEX_ADDRESS
#define DEFAULT_TILE_INDEX_ADDRESS 0x9800
#endif
#ifndef ALT_TILE_INDEX_ADDRESS
#define ALT_TILE_INDEX_ADDRESS 0x9C00
#endif
#ifndef DEFAULT_TILEMAP_ADDRESS
#define DEFAULT_TILEMAP_ADDRESS 0x8000
#endif
#ifndef ALT_TILEMAP_ADDRESS
#define ALT_TILEMAP_ADDRESS 0x8800
#endif
#ifndef UNSIGNED_CONVERSION
#define UNSIGNED_CONVERSION 0x80
#endif
#ifndef DEFAULT_TILEMAP_RANGE
#define DEFAULT_TILEMAP_RANGE 384
#endif

typedef enum {
	HBLANK,
	VBLANK,
	OAM_SCAN,
	PIXEL_TRANSFER
} ppu_mode;

extern fifo_queue* background_fifo_ptr;
extern fifo_queue* object_fifo_ptr;
extern uint32_t ppu_clock_cycle_counter;

// Init/reset functions
void init_ppu();
void reset_ppu();
void reset_ppu_clock();

// Stat register check compared with current mode the PPU is in
void conditional_stat_interrupt();

// Cycle-accurate state machine functions
void execute_one_full_ppu_cycle();
void ppu_mix_bg_and_objs();
void ppu_push_to_fifo();
void ppu_render();

// Mode-specified functions
void oam_mode_behaviour();
void pixel_transfer_mode_behaviour();
void hblank_mode_behaviour();
void vblank_mode_behaviour();

// Fetcher/render functions
int get_obj_index();
void obj_fetch();
void ppu_fetch();
void render_pixel();
fifo_pixel extract_pixel_from_tile(bool type, uint8_t position);
void render_frame();

void render_debug();
void render_debug_vram_access(void* pixels, int pitch);
void render_debug_sprites(void* pixels, int pitch);