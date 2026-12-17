#include "structs.h"
#ifndef FULL_FRAME
#define FULL_FRAME 70224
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

// Fetcher-specific functions
void ppu_fetch();
fifo_pixel extract_pixel_from_tile(bool type, uint8_t position);
