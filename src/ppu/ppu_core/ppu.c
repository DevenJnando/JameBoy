#include <string.h>
#include "ppu.h"
#include "../video_controller/viewport.h"
#include "../../utils/common.h"
#include "../../sm83/interrupts.h"
#include "../../sm83/address_bus.h"
#include "../../sm83/control.h"
#include "../../logger/logger.h"

fifo_queue background_fifo;
fifo_queue object_fifo;
fifo_queue* background_fifo_ptr = &background_fifo;
fifo_queue* object_fifo_ptr = &object_fifo;

extra_dot_closure fifo_flush;
extra_dot_closure x_offset;

oam_struct obj_buffer[MAX_OBJS_PER_SCANLINE];
uint16_t oam_index = OAM_START_ADDRESS;
uint8_t obj_buffer_count = 0;

uint8_t pixels_on_screen[LCD_SCREEN_HEIGHT][LCD_SCREEN_WIDTH];
uint8_t scroll_x_discard_pixels = 0;
uint8_t screen_x_index = 0;
uint8_t screen_y_index = 0;
uint16_t scanline_dot_counter = 0;
uint32_t ppu_clock_cycle_counter = 0;

uint8_t fetch_x_index = 0;
uint16_t fetch_counter = 0;
fetcher_closure fetch_closure;
bool prefetch_delay;
bool first_fetch;
bool ly_reset = false;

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
	prefetch_delay = true;
}

void reset_ppu() {
	scanline_dot_counter = 0;
	ppu_clock_cycle_counter = 0;
	*(viewport_registers_ptr->ly_coord) = 0;
	set_ppu_mode(HBLANK);
	prefetch_delay = true;
	first_fetch = true;
	reset_scanlines = false;
	fetch_counter = 0;
	fetch_x_index = 0;
	screen_x_index = 0;
	screen_y_index = 0;
}

void execute_one_full_ppu_cycle() {
	if(ppu_enabled()) {
		if(reset_scanlines) {

			// Only triggers upon the LCD re-enabling. Resets the PPU to draw from the top of the screen from cycle 0.
			
			reset_ppu();
		}
		if(get_ppu_mode() == OAM_SCAN) {

			// Search for objects to be drawn on screen

			if(scanline_dot_counter == END_OF_OAM_SEARCH) {
				set_ppu_mode(PIXEL_TRANSFER);
			}
			oam_mode_behaviour();
		}
		if(get_ppu_mode() == PIXEL_TRANSFER) {

			// Sending individual pixels to screen for rendering

			pixel_transfer_mode_behaviour();
			if(screen_x_index == LCD_SCREEN_WIDTH) {
				fetch_counter = 0;
				screen_x_index = 0;
				fetch_x_index = 0;
				set_ppu_mode(HBLANK);
			}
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

	// TODO: Pop from the FIFO and render to the screen.

	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		clear_fifo_queue(background_fifo_ptr);
		clear_fifo_queue(object_fifo_ptr);
		set_extra_dots(&fifo_flush, 8); // The first 8 pixels are always discarded - real hardware needs 8 cycles to flush the background FIFO
		ppu_mode_changed = false;
		prefetch_delay = true;
		first_fetch = true;
		scroll_x_discard_pixels = (*viewport_registers_ptr->background_x) % 8;
		screen_y_index = *(viewport_registers_ptr->ly_coord);
	}
	if(fifo_flush.extra_dots != 0) {
		fifo_dequeue(background_fifo_ptr);
		extra_dot_countdown(&fifo_flush);
		return;
	}
	ppu_fetch();
	fetch_counter+=1;

	render_pixel();
}

void hblank_mode_behaviour() {
	// TODO
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		ppu_mode_changed = false;
	}
	if(prefetch_delay && *(viewport_registers_ptr->ly_coord) == 0) {

		/* 
			In an ideal world, this block REALLY shouldn't trigger. 
			On real hardware, disabling and re-enabling the screen mid-frame can permanently damge the screen
			(if done during VBLANK) and can cause weird graphical glitches for a few frames after the fact.

			That being said, it technically can be done, therefore the appropriate behaviour should be emulated.
			When the PPU is re-enabled mid-frame, the HBLANK period shortens by 1 full machine cycle.

			If a re-enable occurs during OAM sprite searching, the remainder of sprite searches are cancelled and
			the PPU begins drawing the first scanline on the 80th cycle. 
		*/

		if(scanline_dot_counter == END_OF_OAM_SEARCH) {
			set_ppu_mode(PIXEL_TRANSFER);
		} else if(scanline_dot_counter == EARLY_END_OF_SCANLINE) {
			scanline_dot_counter = 0;
			*(viewport_registers_ptr->ly_coord)+=1;
			screen_y_index = *(viewport_registers_ptr->ly_coord);
			compare_lyc_to_ly();
			if(screen_y_index == LCD_SCREEN_HEIGHT) {
				set_ppu_mode(VBLANK);
			} else {
				set_ppu_mode(OAM_SCAN);
			}
		}
	}

	// This is normal HBLANK behaviour
	
	if(scanline_dot_counter >= END_OF_SCANLINE) {
		scanline_dot_counter = 0;
		*(viewport_registers_ptr->ly_coord)+=1;
		screen_y_index = *(viewport_registers_ptr->ly_coord);
		compare_lyc_to_ly();
		if(screen_y_index == LCD_SCREEN_HEIGHT) {
			set_ppu_mode(VBLANK);
		} else {
			set_ppu_mode(OAM_SCAN);
		}
	}
}

void vblank_mode_behaviour() {
	// TODO
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		ppu_mode_changed = false;
	}
	if(*(viewport_registers_ptr->ly_coord) == RESET_LY_LINE) {
		ly_reset = true;
	}
	if(scanline_dot_counter >= END_OF_SCANLINE) {
		scanline_dot_counter = 0;
		if(!ly_reset) {
			*(viewport_registers_ptr->ly_coord)+=1;
			compare_lyc_to_ly();
		} else {
			*(viewport_registers_ptr->ly_coord) = 0;
			compare_lyc_to_ly();
			screen_y_index = *(viewport_registers_ptr->ly_coord);
			render_frame();
			set_ppu_mode(OAM_SCAN);
		}
	}
}

void ppu_fetch() {

	// TODO: For all steps, object pixels need their behaviour implemented properly

	if(fetch_counter == 2) {
		// Step one: get the tile's index

		if(window_enabled()) {

			// TODO: Define window tile fetch logic
			printf("Window in step 1\n");

		} else {
			uint16_t base_address = use_second_bg_map() ? ALT_TILE_INDEX_ADDRESS : DEFAULT_TILE_INDEX_ADDRESS;
			uint8_t tile_x_coord = ((*(viewport_registers_ptr->background_x) >> 3) + fetch_x_index) & 0x1F; // Multiplies SCX by 8 (8 pixels per tile) + current fetch X coord.
			uint8_t tile_y_coord = (*(viewport_registers_ptr->ly_coord) + *(viewport_registers_ptr->background_y)) & 0xFF;
			tile_y_coord = (tile_y_coord >> 3) << 5; // In order to get the proper offset, the y coord needs divided by 8 and then the result needs multiplied by 32 (32 x 8 = 256 - the total length of ly memory).
			uint16_t tile_address = (tile_x_coord + tile_y_coord) & 0x3FF;
			uint16_t complete_tile_address = base_address + tile_address;
			uint8_t tile_index = address_bus_read(complete_tile_address);
			set_tile_index(&fetch_closure, tile_index);
		}
	}
	if(fetch_counter == 4) {
		// Step two and three: get the tile's least and most significant bytes

		uint16_t tilemap_base_address = bg_win_unsigned_addr_mode() ? DEFAULT_TILEMAP_ADDRESS : ALT_TILEMAP_ADDRESS;
		int32_t offset_tile_index = bg_win_unsigned_addr_mode() ? fetch_closure.tile_index : (int8_t)fetch_closure.tile_index;
		int32_t tile_index_16 = offset_tile_index << 4;
		if(window_enabled()) {

			// TODO: Define window tile data logic
			printf("Window in step 2 and 3\n");

		} else {
			uint16_t scroll_y_offset = (*(viewport_registers_ptr->ly_coord) + *(viewport_registers_ptr->background_y) << 1) % 8; // This is necessary for when a pixel fetch happens during a background scroll.
			scroll_y_offset = scroll_y_offset << 1;
			uint16_t tilemap_address = tilemap_base_address + tile_index_16 + scroll_y_offset;
			uint8_t tile_low_byte = address_bus_read(tilemap_address);
			uint8_t tile_high_byte = address_bus_read(tilemap_address + 1);
			set_tile_low_byte(&fetch_closure, tile_low_byte);
			set_tile_high_byte(&fetch_closure, tile_high_byte);
		}
	}
	if(fetch_counter >= 6 && fetch_counter < 8) {
		// Step four: Pause between fetches

		if(prefetch_delay) {
			fetch_counter = 0; // Dummy fetch which discards the initial 8 pixels
			prefetch_delay = false;
		}
		return;
	}
	if(fetch_counter >= 8) {
		// Step five: Push the row of pixels to the appropriate FIFO queue

		if(background_fifo_ptr->count == 0) {
			for(int i = 0; i < 8; i++) {

				// The pixels are always added to the FIFO queue most-significant byte first for background tiles

				fifo_pixel bg_pixel;
				uint8_t high_pixel = (uint8_t)IS_BIT_SET(fetch_closure.high_byte, (7 - i));
				uint8_t low_pixel = (uint8_t)IS_BIT_SET(fetch_closure.low_byte, (7 - i));
				uint8_t pixel_colour = ((low_pixel << 1) | high_pixel) & 0x03;
				switch(pixel_colour) {
					case 0:
						bg_pixel.colour = WHITE;
						break;
					case 1:
						bg_pixel.colour = LIGHT_GRAY;
						break;
					case 2:
						bg_pixel.colour = DARK_GRAY;
						break;
					case 3:
						bg_pixel.colour = BLACK;
						break;
					default:
						write_to_logger("Obtained pixel colour not within bounds of 0-3... \n", 0);
						break;
				}
				fifo_enqueue(background_fifo_ptr, bg_pixel);
			}
			/*
			write_to_logger("Pushed to background FIFO successfully! \n", 0);
			write_to_logger("Current state of background FIFO: \n", 0);
			for(int i = 0; i < background_fifo_ptr->count; i++) {
				fifo_pixel cur_pixel = background_fifo_ptr->pixel_queue[i];
				write_to_logger("Colour at position %d: %d \n", 2, i, cur_pixel.colour);
			}
			*/
			fetch_counter = 0; // Resets on successful push to FIFO
			fetch_x_index+=1;
			return;
		}
	}
}

void render_pixel() {

	// TODO: Currently, this doesn't actually render anything, it just dequeues the background FIFO and increments the pixel count.
	if(background_fifo_ptr->count > 0) {
		if(first_fetch) {
			if(scroll_x_discard_pixels > 0 && !window_enabled()) {
				fifo_dequeue(background_fifo_ptr);
				scroll_x_discard_pixels-=1;
			} else if(scroll_x_discard_pixels == 0) {
				first_fetch = false;
			}
		}

		// TODO: I'm pretty sure I'm missing a step here - I need to cross reference the pixel value with what is contained in the palette register.

		fifo_pixel next_bg_pixel = *fifo_dequeue(background_fifo_ptr);
		const uint8_t pixel_value = next_bg_pixel.colour;
		const uint8_t palette_pixel_value = current_background_palette[pixel_value];
		screen_y_index = *(viewport_registers_ptr->ly_coord);
		pixels_on_screen[screen_y_index][screen_x_index] = palette_pixel_value;
		screen_x_index+=1;
	}
}

void render_frame() {

	// TODO: This is the function which will render the entire frame into the SDL context.

	void* pixels = NULL;
	uint8_t* base = NULL;
	int pitch = 0;
	int result = SDL_LockTexture(context->gcTexture, NULL, &pixels, &pitch);
	SDL_SetRenderDrawColor(context->gcRenderer, green_blank_screen.r, green_blank_screen.g, green_blank_screen.b, green_blank_screen.a);
	result = SDL_RenderClear(context->gcRenderer);
	if (!ppu_enabled() || prefetch_delay)
	{
		SDL_RenderPresent(context->gcRenderer);
		return;
	}

	for (uint16_t y = 0; y < LCD_SCREEN_HEIGHT; y++)
	{
		for (uint16_t x = 0; x < LCD_SCREEN_WIDTH; x++)
		{
			const uint8_t colour_index = pixels_on_screen[y][x];
			const SDL_Color colour = green_colour_palette[colour_index];
			base = ((uint8_t*)pixels) + (4 * ((y * LCD_SCREEN_WIDTH * SCALING_FACTOR) + x));
			base[0] = colour.a;
			base[1] = colour.b;
			base[2] = colour.g;
			base[3] = colour.r;
		}
	}

	SDL_UnlockTexture(context->gcTexture);
	SDL_FRect src_rect = { 0, 0, LCD_SCREEN_WIDTH, LCD_SCREEN_HEIGHT };
	result = SDL_RenderTexture(context->gcRenderer, context->gcTexture, &src_rect, NULL);
	SDL_RenderPresent(context->gcRenderer);

	memset(pixels_on_screen, 0, sizeof(pixels_on_screen));

}

void conditional_stat_interrupt() {
	if(lyc_eq_ly() && lyc_eq_ly_select()
		|| get_ppu_mode() == OAM_SCAN && mode_2_select()
		|| get_ppu_mode() == VBLANK && mode_1_select()
		|| get_ppu_mode() == HBLANK && mode_0_select()) {
		set_stat_flag();
	}
}

