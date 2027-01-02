#include <stdio.h>
#include "address_bus.h"
#include "mbc.h"
#include "timer.h"
#include "interrupts.h"
#include "../utils/common.h"
#include "../cartridge/cartridge.h"
#include "../ppu/video_controller/viewport.h"
#include "../ppu/ppu_core/dma_module.h"
#include "../ppu/ppu_core/ppu.h"
#include "../logger/logger.h"

uint8_t memory_map[MEMORY_SIZE];
uint8_t external_ram[EXTERNAL_RAM_SIZE];

uint8_t address_bus_read(uint16_t address) {
	// TODO: Need to incorporate bank switching/loading from rom to address bus. 
	// Don't want to keep reading directly from the ROM - clunky, inelegant.
	// Actually, the gameboy address bus DOES read directly from the cartridge, never mind, I'm eating my words...
	if(address >= 0x0000 && address <= 0x3FFF) {
		return cartridge_rom_data[address]; // Fixed cartridge ROM bank
	}
	if(address >= 0x4000 && address <= 0x7FFF) {
		return memory_bank_read_behaviour(&cartridge_rom_data, address); // Switchable cartridge ROM bank
	}
	if(address >= 0x8000 && address <= 0x9FFF) {
		if(get_ppu_mode() == PIXEL_TRANSFER) {
			//printf("Reading during mode 3...\n");
			return 0xFF; // VRAM is inaccessible to reads during mode 3. All reads return 0xFF.
		}
		//printf("Tile map data at address %.4X: %.2X\n", address, memory_map[address]);
		return memory_map[address]; // VRAM (in CGB mode, this is switchable)
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		return memory_bank_read_behaviour(&external_ram, address); // Cartridge RAM
	}
	if(address >= 0xC000 && address <= 0xCFFF) {
		return memory_map[address]; // Work RAM
	}
	if(address >= 0xD000 && address <= 0xDFFF) {
		return memory_map[address]; // More work RAM (in CGB mode, this is also switchable)
	}
	if(address >= 0xE000 && address <= 0xFDFF) {
		return memory_map[address]; // Echo RAM (shouldn't really be accessible, points to 0xC000 - 0xDDFF)
	}
	if(address >= 0xFE00 && address <= 0xFE9F) {
		if(get_ppu_mode() == OAM_SCAN ||
		   get_ppu_mode() == PIXEL_TRANSFER || dma_transfer_in_progress) {
			return 0xFF; // OAM is inaccessible to reads outside of OAM scan and DMA transfer during these modes. All reads return 0xFF.
		}
		return memory_map[address]; // Object Attribute Memory (OAM)
	}
	if(address >= 0xFEA0 && address <= 0xFEFF) {
		write_to_logger("Attempted to read from prohibited address: %.4X \n", 1, address);
	}
	if(address >= 0xFF00 && address <= 0xFF7F) {
		if(address == 0xFF00) {
			return 0xFF; // Joypad register - MUST return 0xFF until logic is implemented. Causes tetris to soft reset forever otherwise.
		}
		if(address == 0xFF0F) {
			return memory_map[address] | 0xE0; // Interrupt flag register (IF)
		}
		if(address == 0xFF4D) {
			return 0xFF; // IMPORTANT! This is an undocumented register for DMG and has to return 0xFF for now. Will update when CGB functionality is implemented.
		}
		return memory_map[address]; // I/O registers
	}
	if(address >= 0xFF80 && address <= 0xFFFE) {
		return memory_map[address]; // High RAM (HRAM)
	}
	if(address == 0xFFFF) {
		return memory_map[address] | 0xE0; // Interrupt enable register (IE)
	}
}

void address_bus_write(uint16_t address, uint8_t value) {
	if(address >= 0x0000 && address <= 0x7FFF) {
		memory_bank_write_behaviour(&memory_map, address, value); // All Cartridge ROM bank ranges
	}
	if(address >= 0x8000 && address <= 0x9FFF) {
		if(get_ppu_mode() == PIXEL_TRANSFER) {
			//printf("Cannot access...\n");
			return; // VRAM is inaccessible to writes during mode 3. All writes result in no action.
		}
		//printf("Writing...\n");
		memory_map[address] = value; // VRAM
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		memory_bank_write_behaviour(&external_ram, address, value); // Cartridge RAM
	}
	if(address >= 0xC000 && address <= 0xCFFF) {
		memory_map[address] = value; // Work RAM
	}
	if(address >= 0xD000 && address <= 0xDFFF) {
		memory_map[address] = value; // More work RAM (in CGB mode, this is also switchable)
	}
	if(address >= 0xE000 && address <= 0xFDFF) {
		memory_map[address] = value;
		memory_map[address - 0x2000] = value; // Mirrors write to work RAM
	}
	if(address >= 0xFE00 && address <= 0xFE9F) {
		if(get_ppu_mode() == OAM_SCAN ||
		   get_ppu_mode() == PIXEL_TRANSFER || dma_transfer_in_progress) {
			return; // OAM is inaccessible to writes outside of OAM scan and DMA transfer during these modes. All writes result in no action.
		}
		memory_map[address] = value;
	}
	if(address >= 0xFEA0 && address <= 0xFEFF) {
		write_to_logger("Attempted to write to prohibited address: %.4X \n", 1, address);
	}
	if(address >= 0xFF00 && address <= 0xFF7F) {
		// TODO: Loads of I/O stuff to implement here -  since no graphics, sound or
		// controls are emulated yet, it makes little sense to bother with this until
		// they're in a more concrete state.
		if(address == 0xFF04) {
			memory_map[address] = value;
			reset_timer(); // Timer divider register
		}
		if(address == 0xFF05) { // Timer TIMA register
			if(tima_overflow) {
				tima_overflow = false;
				memory_map[address] = value;
				return;
			} else if(tma_overwrote_tima) {
				return;
			} else {
				memory_map[address] = value;
			} // This edge case is HORRIBLE! If a write to TIMA occurs during the overflow M cycle, cancel the overflow TMA write and replace with the write specified here.
			// If it occurs during the cycle where TMA overwrites TIMA, ignore the write and return immediately. Otherwise perform normal write behaviour.
		}
		if(address == 0xFF06) { // Timer TMA register
			memory_map[address] = value;
			if(tma_overwrote_tima) {
				*timer_tima = *timer_tma; // For the same reason, if a write occurs to TMA on the same cycle TIMA has been overwritten by it, the overwrite must be repeated to mirror the TMA update.
			}
		}
		if(address == 0xFF07) {
			bool prev_tac_enabled = IS_BIT_SET(*timer_tac, 2);
			bool current_tac_enabled = IS_BIT_SET(value, 2);
			bool disabled_this_cycle = (prev_tac_enabled && !current_tac_enabled) ? true : false;
			memory_map[address] = value & 0b00000111; // TAC register (Timer interface)
			if(check_for_tima_increment(get_clock_value(), disabled_this_cycle)) {
				increment_tima();
			}
		}
		if(address == 0xFF40) {
			update_lcd_control_register(value); // LCD control register
		}
		if(address == 0xFF41) {
			update_lcd_status_register(value); // LCD STAT register
			conditional_stat_interrupt();
		}
		if(address == 0xFF45) {
			memory_map[address] = value;
			compare_lyc_to_ly(); // LYC register (written directly by the program, access on a machine level is read-only)
		}
		if(address == 0xFF46) {
			uint16_t source_address = value << 8;
			start_dma_transfer(source_address); // DMA register
		}
		if(address >= 0xFF47 && address <= 0xFF49) {
			memory_map[address] = value;
			write_to_palette_register(address);
		}
		if(address == 0xFF0F) {
			set_interrupt_flag(value); // Direct call to interrupt flag - not recommended behaviour, but some games do it this way.
		}
		if(address == 0xFF02 && value == 0x81) { // Temporary means of getting output from test ROMs
			char c = memory_map[0xFF01];
			printf("%c", c);
			memory_map[0xFF02] = 0x0;
		}
		else {
			memory_map[address] = value;
		}
	}
	if(address >= 0xFF80 && address <= 0xFFFE) {
		memory_map[address] = value; // High RAM (HRAM)
	}
	if(address == 0xFFFF) {
		set_interrupt_enable(value); // Direct call to interrupt enable - cleaner
	}
}

void direct_copy(uint16_t old_address, uint16_t new_address) {
	if(old_address >= 0x0000 && old_address <= 0x3FFF) {
		memory_map[new_address] = cartridge_rom_data[old_address]; // Copying from fixed ROM bank
	}
	if(old_address >= 0x4000 && old_address <= 0x7FFF) {
		memory_map[new_address] = memory_bank_read_behaviour(&cartridge_rom_data, old_address); // Switchable cartridge ROM bank
	}
	if(old_address >= 0x8000 && old_address <= 0x9FFF) {
		memory_map[new_address] = memory_map[old_address];
	}
	if(old_address >= 0xA000 && old_address <= 0xBFFF) {
		memory_map[new_address] = memory_bank_read_behaviour(&external_ram, old_address); // Cartridge RAM
	}
	if(old_address >= 0xC000 && old_address <= 0xCFFF) {
		memory_map[new_address] = memory_map[old_address]; // Work RAM
	}
	if(old_address >= 0xD000 && old_address <= 0xDFFF) {
		memory_map[new_address] = memory_map[old_address]; // More work RAM (in CGB mode, this is also switchable)
	}
	if(old_address >= 0xE000 && old_address <= 0xFDFF) {
		memory_map[new_address] = memory_map[old_address]; // Echo RAM (shouldn't really be accessible, points to 0xC000 - 0xDDFF)
	}
	if(old_address >= 0xFEA0 && old_address <= 0xFEFF) {
		write_to_logger("Attempted to read from prohibited address: %.4X \n", 1, old_address);
	}
	if(old_address >= 0xFF80 && old_address <= 0xFFFE) {
		memory_map[new_address] = memory_map[old_address]; // High RAM (HRAM)
	}
}
