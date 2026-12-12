#include <stdint.h>

typedef enum {
	HBLANK,
	VBLANK,
	OAM_SCAN,
	PIXEL_TRANSFER
} ppu_mode;
