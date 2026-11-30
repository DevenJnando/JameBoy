#include "address_bus.h"
#include "../cartridge/cartridge.h"

uint8_t memory_map[MEMORY_SIZE];

uint8_t address_bus_read(uint16_t address) {
	return cartridge_rom_data[address];
}

void address_bus_write(uint16_t address, uint8_t value) {
	// TODO: make it work real good.
	memory_map[address] = value;
}
