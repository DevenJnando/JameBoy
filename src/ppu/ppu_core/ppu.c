#include <string.h>
#include "ppu.h"
#include "dma_module.h"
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
uint8_t oam_index = 0;
uint8_t obj_buffer_count = 0;

uint8_t pixels_on_screen[LCD_SCREEN_HEIGHT][LCD_SCREEN_WIDTH + 8];
uint8_t scroll_x_discard_pixels = 0;
uint8_t screen_x_index = 0;
uint8_t screen_y_index = 0;
uint16_t scanline_dot_counter = 0;
uint32_t ppu_clock_cycle_counter = 0;

int16_t obj_x_index = 0;
priority_struct obj_priority_buffer[LCD_SCREEN_WIDTH];

uint8_t fetch_x_index = 0;
uint8_t window_x_index = 0;
uint8_t window_y_index = -1; // This looks hacky, but the active window Y coordinate is technically offscreen until the conditions to begin window drawing begin.
uint16_t fetch_counter = 0;

uint8_t current_obj_index = 0;
obj_index_closure obj_idx_closure;
obj_fetch_penalty_closure penalty_closure;

uint16_t obj_fetch_counter = 0;
fetcher_closure fetch_closure;
fetcher_closure obj_closure;

bool prefetch_delay;
bool first_fetch;
bool fetching_object;
bool pushing_object;
bool drawing_window;

uint16_t mode_3_cycles = 0;

#ifdef DEBUG_PPU
uint8_t debug_pixel_buffer[8] = {0, 0, 0, 0, 0, 0, 0, 0};
#endif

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
	memset(obj_priority_buffer, -1, sizeof(obj_priority_buffer));
	prefetch_delay = true;
	fetching_object = false;
	pushing_object = false;
	drawing_window = false;
}

void reset_ppu() {
	scanline_dot_counter = 0;
	ppu_clock_cycle_counter = 0;
	*(viewport_registers_ptr->ly_coord) = 0;
	prefetch_delay = true;
	first_fetch = true;
	reset_scanlines = false;
	fetching_object = false;
	pushing_object = false;
	drawing_window = false;
	fetch_counter = 0;
	obj_fetch_counter = 0;
	fetch_x_index = 0;
	screen_x_index = 0;
	screen_y_index = 0;
	window_x_index = 0;
	window_y_index = -1;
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
				oam_index = 0;
				//printf("Found %d objects \n", obj_buffer_count);
				set_ppu_mode(PIXEL_TRANSFER);
			}
		}
		if(get_ppu_mode() == PIXEL_TRANSFER) {

			// Sending individual pixels to screen for rendering

			pixel_transfer_mode_behaviour();
			if(screen_x_index >= LCD_SCREEN_WIDTH) {
				//printf("Finished drawing in %d cycles LY position %d \n", mode_3_cycles, *(viewport_registers_ptr->ly_coord));
				mode_3_cycles = 0;
				fetch_counter = 0;
				screen_x_index = 0;
				fetch_x_index = 0;
				window_x_index = 0;
				set_ppu_mode(HBLANK);
			} else {
				mode_3_cycles+=1;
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
	   obj_buffer_count < MAX_OBJS_PER_SCANLINE) {
		uint8_t current_y_pos = *(viewport_registers_ptr->ly_coord) + OBJ_Y_OFFSET;
		uint8_t sprite_height = use_8_16_obj_size() ? OBJ_16_HEIGHT : OBJ_8_HEIGHT;
		oam_struct obj_data = oam_builder(&oam_index, memory_map);
		if(current_y_pos >= obj_data.object_y && 
		   current_y_pos < (obj_data.object_y + sprite_height)) {
			obj_buffer[obj_buffer_count] = obj_data;
			obj_buffer_count+=1;
		}
	}
	
}

void pixel_transfer_mode_behaviour() {

	// TODO: Handle sprite logic.

	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		clear_fifo_queue(background_fifo_ptr);
		clear_fifo_queue(object_fifo_ptr);
		set_extra_dots(&fifo_flush, 8); // The first 8 pixels are always discarded - real hardware needs 8 cycles to flush the background FIFO
		penalty_triggered(&penalty_closure, false);
		penalty_completed(&penalty_closure, false);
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
	if(!fetching_object) {
		ppu_fetch();
		fetch_counter+=1;
	} else {
		obj_fetch();
		obj_fetch_counter+=1;
	}

	render_pixel();
}

void hblank_mode_behaviour() {
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		memset(obj_buffer, 0, sizeof(obj_buffer));
		memset(obj_priority_buffer, -1, sizeof(obj_priority_buffer));
		obj_buffer_count = 0;
		oam_index = 0;
		drawing_window = false;
		ppu_mode_changed = false;
	}
	if(first_frame_post_reset && *(viewport_registers_ptr->ly_coord) == 0) {

		// Consider this the "degenerate" HBLANK case. It occurs when the screen is re-enabled after being disabled.

		if(scanline_dot_counter == END_OF_OAM_SEARCH) {
			set_ppu_mode(PIXEL_TRANSFER);
		} else if(scanline_dot_counter == EARLY_END_OF_SCANLINE) {
			scanline_dot_counter = 0;
			*(viewport_registers_ptr->ly_coord)+=1;
			screen_y_index = *(viewport_registers_ptr->ly_coord);
			compare_lyc_to_ly();
			if(screen_y_index >= LCD_SCREEN_HEIGHT) {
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
		if(screen_y_index >= LCD_SCREEN_HEIGHT) {
			set_ppu_mode(VBLANK);
		} else {
			set_ppu_mode(OAM_SCAN);
		}
	}
}

void vblank_mode_behaviour() {
	if(ppu_mode_changed) {
		conditional_stat_interrupt();
		set_vblank_flag();
		ppu_mode_changed = false;
	}
	bool ly_reset = false;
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
			window_y_index = -1;
			compare_lyc_to_ly();
			screen_y_index = *(viewport_registers_ptr->ly_coord);
			render_frame();
#ifdef DEBUG_PPU
			render_debug();
#endif
			first_frame_post_reset = false;
			set_ppu_mode(OAM_SCAN);
			ppu_clock_cycle_counter = 0;
		}
	}
}

int get_obj_index() {
	if(obj_buffer_count != 0) {
		for(int i = 0; i < obj_buffer_count; i++) {
			oam_struct obj_data = obj_buffer[i];
			if(!obj_data.rendered) {
				const uint8_t minimum_offset = ((fetch_x_index << 3) + OBJ_X_OFFSET);
				if(obj_data.object_x <= minimum_offset + OBJ_X_OFFSET && obj_data.object_x > minimum_offset) {
					return i;
				}
			}
		}
	}
	return -1;
}

void obj_fetch() {
	//printf("Object fetch step: %d \n", obj_fetch_counter);
	//printf("Found object at index %d \n", current_obj_index);
	oam_struct obj_data = obj_buffer[current_obj_index];

	//printf("Sprite X position: %d \n", obj_data.object_x);
	//printf("Sprite Y position: %d \n", obj_data.object_y);
	if(objects_enabled()) {
		if(obj_fetch_counter == 1 && !penalty_closure.has_completed) {
			if(obj_data.object_x != 0) {
				uint8_t intersecting_tile = ((obj_data.object_x - OBJ_X_OFFSET) / 8);
				uint8_t tile_bit_position = ((obj_data.object_x - OBJ_X_OFFSET) % 8);
				uint8_t scroll_x_offset = ((*viewport_registers_ptr->background_x) % 8);
				uint8_t tile_bit_offset = (tile_bit_position + scroll_x_offset) % 8;
				uint8_t bits_ahead = (OBJ_X_OFFSET - tile_bit_offset) - 1;
				uint8_t final_penalty = bits_ahead <= 2 ? 0 : bits_ahead - 2;
				set_penalty(&penalty_closure, final_penalty);
				penalty_triggered(&penalty_closure, true);
			} else {
				set_penalty(&penalty_closure, 5);
				penalty_triggered(&penalty_closure, true);
			}
		}
		if(obj_fetch_counter == 2) {

			// Step one: get the sprite index

			uint8_t obj_index = obj_data.tile_index;
			set_tile_index(&obj_closure, obj_index);
		}
		if(obj_fetch_counter == 4) {

			// Step two and three: get the sprite's least and most significant bytes

			bool is_flipped_y = IS_BIT_SET(obj_data.object_attributes, 6);
			uint8_t flip_offset = (use_8_16_obj_size() ? 15 : 7) << 1; // Offset is the maximum single-bit representation of the sprite scaled up - so 15 if an 8x16 tile and 7 if an 8x8 tile.
			uint8_t* sprite_data = memory_map + DEFAULT_TILEMAP_ADDRESS;
			uint16_t tile_index = obj_closure.tile_index;
			uint16_t tile_index_16 = (tile_index & (use_8_16_obj_size() ? 0xFE : 0xFF)) << 4;
			uint16_t y_offset = (*(viewport_registers_ptr->ly_coord) - (obj_data.object_y - OBJ_16_HEIGHT)) << 1;
			uint16_t tile_offset = is_flipped_y ? flip_offset - y_offset : y_offset;
			uint16_t tile_address = tile_index_16 + tile_offset;
			uint8_t tile_low_byte = sprite_data[tile_address];
			uint8_t tile_high_byte = sprite_data[tile_address + 1];
			set_tile_low_byte(&obj_closure, tile_low_byte);
			set_tile_high_byte(&obj_closure, tile_high_byte);
		}
		if(obj_fetch_counter == 6) {

			// Step four: Push to the object FIFO

			// This is necessary for a degree of cycle accuracy - penalty terms are applied to object fetches based on subtle conditions
			if(penalty_closure.has_triggered && !penalty_closure.has_completed) {
				obj_fetch_counter-=1;
				obj_fetch_counter = obj_fetch_counter - penalty_closure.penalty_term;
				penalty_completed(&penalty_closure, true);
				if(obj_fetch_counter != 6) {
					return;
				}
			}

			if(object_fifo_ptr->count == 0) {
				bool using_obj_palette_1 = IS_BIT_SET(obj_data.object_attributes, 4);
				bool is_flipped_x = IS_BIT_SET(obj_data.object_attributes, 5);
				bool is_hidden = IS_BIT_SET(obj_data.object_attributes, 7);
				for(int i = 0; i < 8; i++) {
					fifo_pixel obj_pixel;
					bool high_pixel = is_flipped_x ? (uint8_t)IS_BIT_SET(obj_closure.high_byte, i) : (uint8_t)IS_BIT_SET(obj_closure.high_byte, (7 - i));
					bool low_pixel = is_flipped_x ? (uint8_t)IS_BIT_SET(obj_closure.low_byte, i) : (uint8_t)IS_BIT_SET(obj_closure.low_byte, (7 - i));
					uint8_t pixel_colour = ((high_pixel << 1) | low_pixel) & 0x03;
					switch(pixel_colour) {
						case 0:
							obj_pixel.colour = WHITE;
							break;
						case 1:
							obj_pixel.colour = LIGHT_GRAY;
							break;
						case 2:
							obj_pixel.colour = DARK_GRAY;
							break;
						case 3:
							obj_pixel.colour = BLACK;
							break;
						default:
							write_to_logger("Obtained pixel colour not within bounds of 0-3... \n", 0);
							break;
					}
					obj_pixel.using_alt_palette = using_obj_palette_1;
					obj_pixel.is_hidden = is_hidden;
					fifo_pixel pixel_in_queue = object_fifo_ptr->pixel_queue[object_fifo_ptr->tail];
					if(pixel_in_queue.colour == 0) {
						fifo_enqueue(object_fifo_ptr, obj_pixel);
					} else {
						fifo_enqueue(object_fifo_ptr, pixel_in_queue);
					}
				}
				obj_x_index = obj_data.object_x - 8;
				obj_fetch_counter = 0;
				obj_data.rendered = true;
				obj_buffer[current_obj_index] = obj_data;
				fetching_object = false;
				pushing_object = true;
				penalty_triggered(&penalty_closure, false);
				penalty_completed(&penalty_closure, false);
			}
		}
	} else {
		obj_fetch_counter = 0;
		fetching_object = false;
		pushing_object = false;
		penalty_triggered(&penalty_closure, false);
		penalty_completed(&penalty_closure, false);
	}
}

void ppu_fetch() {

	// TODO: For all steps, object pixels need their behaviour implemented properly
	if(objects_enabled()) {
		int obj_index = get_obj_index();
		set_obj_index(&obj_idx_closure, obj_index);
	} else {
		set_obj_index(&obj_idx_closure, -1);
	}

	if(fetch_counter == 2) {

		// Step one: get the tile's index

		uint8_t* tile_map_data;
		uint16_t tile_x_coord;
		uint16_t tile_y_coord;
		if(window_enabled()
		  && screen_x_index >= (*(viewport_registers_ptr->window_x) - 7)
		  && *(viewport_registers_ptr->ly_coord) >= *(viewport_registers_ptr->window_y)
		  && drawing_window) {
			tile_map_data = memory_map + (use_second_bg_win_map() ? ALT_TILE_INDEX_ADDRESS : DEFAULT_TILE_INDEX_ADDRESS);
			tile_x_coord = window_x_index;
			tile_y_coord = window_y_index;
			tile_y_coord = (tile_y_coord >> 3) << 5;
			uint16_t test = (use_second_bg_win_map() ? ALT_TILE_INDEX_ADDRESS : DEFAULT_TILE_INDEX_ADDRESS);
			window_x_index+=1;
		} else {
			tile_map_data = memory_map + (use_second_bg_map() ? ALT_TILE_INDEX_ADDRESS : DEFAULT_TILE_INDEX_ADDRESS);
			tile_x_coord = ((*(viewport_registers_ptr->background_x) >> 3) + fetch_x_index) & 0x1F; // Divides the background x coord by 8 (8 pixels per tile) and adds the internal fetcher x coord.
			tile_y_coord = (*(viewport_registers_ptr->ly_coord) + *(viewport_registers_ptr->background_y)) & 0xFF;
			tile_y_coord = (tile_y_coord >> 3) << 5; // In order to get the proper offset, the y coord needs divided by 8 and then the result needs multiplied by 32 (32 x 8 = 256 - the total length of ly memory).
		}
		uint16_t tile_address = (tile_x_coord + tile_y_coord) & 0x3FF;
		uint8_t tile_index = tile_map_data[tile_address];
		set_tile_index(&fetch_closure, tile_index);
	}
	if(fetch_counter == 4) {

		// Step two and three: get the tile's least and most significant bytes

		uint8_t* background_data = memory_map + (bg_win_unsigned_addr_mode() ? DEFAULT_TILEMAP_ADDRESS : ALT_TILEMAP_ADDRESS);
		uint16_t tile_index_offset = bg_win_unsigned_addr_mode() ? fetch_closure.tile_index : ((fetch_closure.tile_index + UNSIGNED_CONVERSION)) & 0xFF;
		uint16_t tile_index_16 = tile_index_offset << 4;
		uint16_t y_offset;
		if(window_enabled()
		  && screen_x_index >= (*(viewport_registers_ptr->window_x) - 7)
		  && *(viewport_registers_ptr->ly_coord) >= *(viewport_registers_ptr->window_y)
		  && drawing_window) {
			y_offset = *(viewport_registers_ptr->ly_coord) % 8;
		} else {
			y_offset = (*(viewport_registers_ptr->ly_coord) + *(viewport_registers_ptr->background_y)) % 8; // This is necessary for when a pixel fetch happens during a background scroll.
		}
		y_offset = y_offset << 1;
		uint16_t tilemap_address = tile_index_16 + y_offset;
		uint8_t tile_low_byte = background_data[tilemap_address];
		uint8_t tile_high_byte = background_data[tilemap_address + 1];
		set_tile_low_byte(&fetch_closure, tile_low_byte);
		set_tile_high_byte(&fetch_closure, tile_high_byte);
	}
	if(fetch_counter == 6) {

		// Step four: Pause between fetches

		if(prefetch_delay) {
			fetch_counter = 0; // Dummy fetch which discards the initial 8 pixels
			prefetch_delay = false;
			return;
		}
		if(obj_idx_closure.obj_index != -1) {
			current_obj_index = (uint8_t)obj_idx_closure.obj_index;
			fetching_object = true;
			fetch_counter = 5;
		} else {
			fetching_object = false;
		}
		return;
	}
	if(fetch_counter >= 8) {

		// Step five: Push the row of pixels to the appropriate FIFO queue

		if(background_fifo_ptr->count == 0) {
			for(int i = 0; i < 8; i++) {

				// The pixels are always added to the FIFO queue most-significant byte first for background tiles

				fifo_pixel bg_pixel;
				bool high_pixel = (uint8_t)IS_BIT_SET(fetch_closure.high_byte, (7 - i));
				bool low_pixel = (uint8_t)IS_BIT_SET(fetch_closure.low_byte, (7 - i));
				uint8_t pixel_colour = ((high_pixel << 1) | low_pixel) & 0x03;
				//printf("high pixel full value: %.2X \n", fetch_closure.high_byte);
				//printf("low pixel full value: %.2X \n", fetch_closure.low_byte);
				//printf("high pixel is set: %d \n", high_pixel);
				//printf("low pixel is set: %d \n", low_pixel);
				//printf("pixel colour: %d \n", pixel_colour);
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
			fetch_counter = 0; // Resets on successful push to FIFO
			fetch_x_index+=1;
			return;
		}
	}
}

void write_bg_pixel_to_screen(fifo_queue* fifo_ptr) {
	fifo_pixel next_pixel = *fifo_dequeue(fifo_ptr);
	const uint8_t pixel_value = next_pixel.colour;

	// When Background/Window priority is lost, in DMG mode blank pixels are pushed. This is different in CGB mode, will deal with that later.
	const uint8_t palette_pixel_value = bg_win_priority() ? current_background_palette[pixel_value] : 0;

	screen_y_index = *(viewport_registers_ptr->ly_coord);
	if(obj_priority_buffer[screen_x_index].oam_initial_index == -1) {
		pixels_on_screen[screen_y_index][screen_x_index] = palette_pixel_value;
	} else if(obj_priority_buffer[screen_x_index].object_is_hidden && pixel_value != 0) {
		pixels_on_screen[screen_y_index][screen_x_index] = palette_pixel_value;
	}
	screen_x_index+=1;
}

void write_obj_pixel_to_screen(fifo_queue* obj_fifo_ptr) {
	if(obj_buffer_count != 0) {
		oam_struct obj_data = obj_buffer[current_obj_index];
		if(obj_data.rendered && !obj_data.drawn) {
			fifo_pixel next_obj_pixel = *fifo_dequeue(obj_fifo_ptr);
			const uint8_t obj_pixel_value = next_obj_pixel.colour;
			const uint8_t obj_palette_pixel_value = next_obj_pixel.using_alt_palette ? current_obj_1_palette[obj_pixel_value] : current_obj_0_palette[obj_pixel_value];
			screen_y_index = *(viewport_registers_ptr->ly_coord);
			if(obj_pixel_value > 0 && obj_x_index >= 0 && obj_x_index < 160) {
				if(obj_priority_buffer[obj_x_index].oam_initial_index == -1 || 
					((obj_priority_buffer[obj_x_index].oam_initial_index >= 0) 
						&& ((obj_priority_buffer[obj_x_index].x_coord > obj_data.object_x) || (obj_priority_buffer[obj_x_index].oam_initial_index > obj_data.initial_index)))) {
					pixels_on_screen[screen_y_index][obj_x_index] = obj_palette_pixel_value;
					obj_priority_buffer[obj_x_index].oam_initial_index = obj_data.initial_index;
					obj_priority_buffer[obj_x_index].x_coord = obj_data.object_x;
					obj_priority_buffer[obj_x_index].object_is_hidden = next_obj_pixel.is_hidden;
				}
			}
			obj_x_index+=1;
			if(obj_x_index >= obj_data.object_x) {
				obj_data.drawn = true;
				pushing_object = false;
			}
			return;
		}
		pushing_object = false;
	} else {
		pushing_object = false;
	}
}

void write_pixel_to_screen(pixel_type type) {
	if(window_enabled() 
		  && screen_x_index == (*(viewport_registers_ptr->window_x) - 7)
		  && *(viewport_registers_ptr->ly_coord) >= *(viewport_registers_ptr->window_y)
		  && !drawing_window) {
		clear_fifo_queue(background_fifo_ptr);
		fetch_counter = 2;
		window_x_index = 0;
		window_y_index+=1;
		drawing_window = true;
	} else {
		switch(type) {
			case BACKGROUND:
				// Background
				write_bg_pixel_to_screen(background_fifo_ptr);
				break;
			case SPRITE:
				// Sprite
				write_obj_pixel_to_screen(object_fifo_ptr);
				break;
		}
	}
}

void render_pixel() {

	// TODO: Window and Object FIFOs to take care of
	if(first_fetch && background_fifo_ptr->count > 0) {
		if(scroll_x_discard_pixels > 0) {
			fifo_pixel wrap_pixel = *fifo_dequeue(background_fifo_ptr);
			scroll_x_discard_pixels-=1;
			fetch_counter = 0;
		} else if(scroll_x_discard_pixels == 0) {
			first_fetch = false;
		}
	} else if(!first_fetch) {
		if(pushing_object && object_fifo_ptr->count > 0) {
			
			while(object_fifo_ptr->count > 0) {
				write_pixel_to_screen(SPRITE);
			}
			clear_fifo_queue(object_fifo_ptr);
			
			//fifo_dequeue(object_fifo_ptr);
		} if(background_fifo_ptr->count > 0) {
			while(background_fifo_ptr->count > 0) {
				write_pixel_to_screen(BACKGROUND);
				//fifo_dequeue(background_fifo_ptr);
			}
		}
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
	if (!ppu_enabled() || first_frame_post_reset) {
		SDL_RenderPresent(context->gcRenderer);
		return;
	}

	for (uint16_t y = 0; y < LCD_SCREEN_HEIGHT; y++) {
		for (uint16_t x = 0; x < LCD_SCREEN_WIDTH; x++) {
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
	SDL_FRect src_rect = {0, 0, LCD_SCREEN_WIDTH, LCD_SCREEN_HEIGHT};
	result = SDL_RenderTexture(context->gcRenderer, context->gcTexture, &src_rect, NULL);
	SDL_RenderPresent(context->gcRenderer);

	memset(pixels_on_screen, 0, sizeof(pixels_on_screen));

}

#ifdef DEBUG_PPU

void render_debug() {
	void* pixels = NULL;
	int pitch = 0;

	int result = SDL_LockTexture(debug_context->gcTexture, NULL, &pixels, &pitch);
	result = SDL_RenderClear(debug_context->gcRenderer);

	render_debug_vram_access(pixels, pitch);
	render_debug_sprites(pixels, pitch);

	SDL_UnlockTexture(debug_context->gcTexture);
	SDL_FRect rect = { 0, 0, 512, 512};
	SDL_RenderTexture(debug_context->gcRenderer, debug_context->gcTexture, &rect, &rect);

	SDL_RenderPresent(debug_context->gcRenderer);
}

void render_debug_vram_access(void* pixels, int pitch) {
	const uint8_t* tileset_data = bg_win_unsigned_addr_mode() ? memory_map + DEFAULT_TILEMAP_ADDRESS : memory_map + ALT_TILEMAP_ADDRESS;
	for(int id = 0; id < DEFAULT_TILEMAP_RANGE; id++) {
		const uint16_t tile_x_coord = id % 16;
		const uint16_t tile_y_coord = id >> 4;
		const uint16_t tile_offset = id << 4;
		for(uint8_t row = 0; row < 8; row++) {
			const uint32_t screen_y_index = (tile_y_coord * 8) + row;
			const uint16_t pixel_address = (row * 2) + tile_offset;
			const uint8_t* pixel_data = tileset_data + pixel_address;
			debug_pixel_buffer[0] = ((pixel_data[0] & 0b10000000) >> 7) | ((pixel_data[1] & 0b10000000) >> 6);
			debug_pixel_buffer[1] = ((pixel_data[0] & 0b01000000) >> 6) | ((pixel_data[1] & 0b01000000) >> 5);
			debug_pixel_buffer[2] = ((pixel_data[0] & 0b00100000) >> 5) | ((pixel_data[1] & 0b00100000) >> 4);
			debug_pixel_buffer[3] = ((pixel_data[0] & 0b00010000) >> 4) | ((pixel_data[1] & 0b00010000) >> 3);
			debug_pixel_buffer[4] = ((pixel_data[0] & 0b00001000) >> 3) | ((pixel_data[1] & 0b00001000) >> 2);
			debug_pixel_buffer[5] = ((pixel_data[0] & 0b00000100) >> 2) | ((pixel_data[1] & 0b00000100) >> 1);
			debug_pixel_buffer[6] = ((pixel_data[0] & 0b00000010) >> 1) |  (pixel_data[1] & 0b000000010);
			debug_pixel_buffer[7] =  (pixel_data[0] & 0b00000001)		  | ((pixel_data[1] & 0b000000001) << 1);

			for(uint8_t column = 0; column < 8; column++) {
				uint32_t screen_x_index = (tile_x_coord * 8) + column + 256;
				const SDL_Color colour = gray_colour_palette[debug_pixel_buffer[column]];
				const uint32_t pixel_address = (4 * ((screen_y_index * 512) + screen_x_index));
				uint8_t* base = ((uint8_t*)pixels) + pixel_address;
				base[0] = colour.a;
				base[1] = colour.b;
				base[2] = colour.g;
				base[3] = colour.r;
			}
		}
	}
}

void render_debug_sprites(void* pixels, int pitch)
{
	const uint8_t* tile_data = memory_map + DEFAULT_TILEMAP_ADDRESS;
	const uint8_t sprite_height = use_8_16_obj_size() ? OBJ_16_HEIGHT : OBJ_8_HEIGHT;
	for (uint8_t index = 0; index < 40; index++)
	{
		uint8_t byte_index = index << 2;
		oam_struct sprite = oam_builder(&byte_index, memory_map);
		const bool off_screen = (sprite.object_y < 8 || sprite.object_y >= 160 || sprite.object_x == 0 || sprite.object_x >= 168);
		if (off_screen)
		{
			continue;
		}
		const bool sprite_flip_x = IS_BIT_SET(sprite.object_attributes, 5);
		const bool sprite_flip_y = IS_BIT_SET(sprite.object_attributes, 6);
		const uint16_t tile_data_offset = ((uint16_t)sprite.tile_index << 4);
		const uint8_t pos_y = *(viewport_registers_ptr->background_y) + sprite.object_y - 16;
		const uint8_t pos_x = *(viewport_registers_ptr->background_x) + sprite.object_x - 8;
		for (uint8_t column = 0; column < sprite_height; column++)
		{
			const uint16_t pixel_data_address = sprite_flip_y ? ((7 - column) << 1) + tile_data_offset : (column << 1) + tile_data_offset;
			const uint8_t pixel_data[2] = { tile_data[pixel_data_address], tile_data[pixel_data_address + 1] };
			debug_pixel_buffer[0] = ((pixel_data[0] & 0b10000000) >> 7) | ((pixel_data[1] & 0b10000000) >> 6);
			debug_pixel_buffer[1] = ((pixel_data[0] & 0b01000000) >> 6) | ((pixel_data[1] & 0b01000000) >> 5);
			debug_pixel_buffer[2] = ((pixel_data[0] & 0b00100000) >> 5) | ((pixel_data[1] & 0b00100000) >> 4);
			debug_pixel_buffer[3] = ((pixel_data[0] & 0b00010000) >> 4) | ((pixel_data[1] & 0b00010000) >> 3);
			debug_pixel_buffer[4] = ((pixel_data[0] & 0b00001000) >> 3) | ((pixel_data[1] & 0b00001000) >> 2);
			debug_pixel_buffer[5] = ((pixel_data[0] & 0b00000100) >> 2) | ((pixel_data[1] & 0b00000100) >> 1);
			debug_pixel_buffer[6] = ((pixel_data[0] & 0b00000010) >> 1) | (pixel_data[1] & 0b000000010);
			debug_pixel_buffer[7] = (pixel_data[0] & 0b00000001) | ((pixel_data[1] & 0b000000001) << 1);
			const int32_t screen_y = pos_y + column;
			for (uint8_t row = 0; row < 8; row++)
			{
				const int32_t screen_x = pos_x + row;
				if (screen_x < 0 || screen_y < 0)
				{
					continue;
				}
				const SDL_Color color = gray_colour_palette[debug_pixel_buffer[sprite_flip_x ? 7 - row : row]];
				uint8_t* base = ((uint8_t*)pixels) + (4 * ((screen_y * 512) + screen_x));
				base[0] = color.a;
				base[1] = color.b;
				base[2] = color.g;
				base[3] = color.r;
			}
		}
	}
}
#endif

void conditional_stat_interrupt() {
	//printf("Value of STAT register: %.2X \n", *(viewport_registers_ptr->lcd_status));
	//printf("Value of LY: %d Value of LYC: %d\n", *(viewport_registers_ptr->ly_coord), *(viewport_registers_ptr->ly_compare));
	//printf("LYC == LY condition status: %d \n", lyc_eq_ly_select());
	//printf("Current PPU mode: %d Mode 2: %d Mode 1: %d Mode 0: %d \n", get_ppu_mode(), mode_2_select(), mode_1_select(), mode_0_select());
	if((get_ppu_mode() == OAM_SCAN && mode_2_select())
		|| (get_ppu_mode() == VBLANK && mode_1_select())
		|| (get_ppu_mode() == HBLANK && mode_0_select())) {
		set_stat_flag();
	}
}

