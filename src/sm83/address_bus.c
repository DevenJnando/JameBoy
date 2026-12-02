#include "address_bus.h"
#include "../cartridge/cartridge.h"

uint8_t memory_map[MEMORY_SIZE];

uint8_t address_bus_read(uint16_t address) {
	// TODO: Need to incorporate bank switching/loading from rom to address bus. 
	// Don't want to keep reading directly from the ROM - clunky, inelegant.
	return cartridge_rom_data[address];
}

void address_bus_write(uint16_t address, uint8_t value) {
	memory_map[address] = value;
}
