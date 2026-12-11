#include "mbc.h"
#include "../utils/common.h"
#include "../cartridge/cartridge.h"
#include "../logger/logger.h"

bool ram_enabled = false;
bool ram_bank_mode = false;
uint16_t current_rom_bank_number = 0;
uint16_t current_ram_bank_number = 0;

uint8_t memory_bank_read_behaviour(void* data_bus_ptr, uint16_t address) {
	switch(hardware_details.type) {
		case 0:
			return rom_only_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 1:
			return mb1_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 2:
			return mb2_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 3:
			return mb3_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 4:
			return mb5_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 5:
			return mb6_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 6:
			return mb7_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 7:
			return mmm01_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 8:
			return pocket_camera_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 9:
			return bandai_tama5_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 10:
			return huc1_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 11:
			return huc3_reads((uint8_t *)data_bus_ptr, address);
			break;
		case 12:
			return unused_reads((uint8_t *)data_bus_ptr, address);
			break;
	}
}

void memory_bank_write_behaviour(void* data_bus_ptr, uint16_t address, uint8_t value) {
	switch(hardware_details.type) {
		case 0:
			rom_only_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 1:
			mb1_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 2:
			mb2_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 3:
			mb3_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 4:
			mb5_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 5:
			mb6_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 6:
			mb7_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 7:
			mmm01_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 8:
			pocket_camera_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 9:
			bandai_tama5_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 10:
			huc1_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 11:
			huc3_writes((uint8_t *)data_bus_ptr, address, value);
			break;
		case 12:
			unused_writes((uint8_t *)data_bus_ptr, address, value);
			break;
	}
}

uint8_t rom_only_reads(uint8_t data_bus[], uint16_t address) {
	if(address >= 0x4000 && address <= 0x7FFF) {
		return data_bus[address];
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		if(ram_enabled && hardware_details.ram) {
			return data_bus[address];
		} else {
			write_to_logger("Attempted to read from external RAM (%.4X) when RAM is disabled \n", 1, address);
		}
	}
}

uint8_t mb1_reads(uint8_t data_bus[], uint16_t address) {
	if(address >= 0x4000 && address <= 0x7FFF) {
		current_rom_bank_number = current_rom_bank_number > 0 ? current_rom_bank_number : 1;
		const uint32_t memory_offset = ROM_BANK_CAPACITY * (current_rom_bank_number - 1);
		return data_bus[address + memory_offset];
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		if(ram_enabled && hardware_details.ram) {
			const uint32_t ram_bank_offset = current_ram_bank_number * RAM_BANK_CAPACITY;
			address = (address - RAM_ADDRESS_DEFAULT_OFFSET) + ram_bank_offset;
			return data_bus[address];
		} else {
			write_to_logger("Attempted to read from external RAM (%.4X) when RAM is disabled \n", 1, address);
		}
	}
}

uint8_t mb2_reads(uint8_t data_bus[], uint16_t address) {
	if(address >= 0x4000 && address <= 0x7FFF) {
		current_rom_bank_number = current_rom_bank_number > 0 ? current_rom_bank_number : 1;
		const uint32_t memory_offset = ROM_BANK_CAPACITY * (current_rom_bank_number - 1);
		return data_bus[address + memory_offset];
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		if(ram_enabled && hardware_details.ram) {
			address = address - RAM_ADDRESS_DEFAULT_OFFSET;
			return data_bus[address];
		} else {
			write_to_logger("Attempted to read from external RAM (%.4X) when RAM is disabled \n", 1, address);
		}
	}
}

uint8_t mb3_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t mb5_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t mb6_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t mb7_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t mmm01_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t pocket_camera_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t bandai_tama5_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t huc1_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t huc3_reads(uint8_t data_bus[], uint16_t address) {
	// TODO
}

uint8_t unused_reads(uint8_t data_bus[], uint16_t address) {
	
}


void rom_only_writes(uint8_t data_bus[], uint16_t address, uint8_t value) {
	if(address >= 0x0000 && address <= 0x7FFF) {
		data_bus[address] = value;
		if(address >= 0x0000 && address <= 0x1FFF) {
			ram_enabled = ((value & 0x0F) == RAM_ENABLE_VALUE);
		}
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		if(ram_enabled && hardware_details.ram) {
			const uint32_t ram_bank_offset = current_ram_bank_number * RAM_BANK_CAPACITY;
			address = (address - RAM_ADDRESS_DEFAULT_OFFSET) + ram_bank_offset;
			data_bus[address] = value;
		} else {
			write_to_logger("Attempted to write to external RAM address (%.4X) value %.2X when RAM is disabled \n", 2, address, value);
		}
	}

}

void mb1_writes(uint8_t data_bus[], uint16_t address, uint8_t value) {
	if(address >= 0x0000 && address <= 0x1FFF) {
		ram_enabled = ((value & 0x0F) == RAM_ENABLE_VALUE);
	}
	if(address >= 0x2000 && address <= 0x3FFF) {
		uint16_t rom_bank_number = value & MBC1_ROM_BANK_RANGE;
		uint32_t rom_size = ROM_KiB_CHUNKS * (1 << cart_header->rom_size); // Standard way of calculating ROM size as per docs
		uint16_t no_of_banks = rom_size / ROM_BANK_KiB_CHUNKS; // memory is banked into 16KiB chunks on gameboy cartridges
		current_rom_bank_number = rom_bank_number % no_of_banks;
	}
	if(address >= 0x4000 && address <= 0x5FFF) {
		if(ram_bank_mode) {
			current_ram_bank_number = value & MBC1_RAM_BANK_REGISTER_MASK;
		} else {
			current_rom_bank_number = (value & MBC1_ROM_BANK_RANGE) | ((value & MBC1_RAM_BANK_REGISTER_MASK) << 5);
		}

	}
	if(address >= 0x6000 && address <= 0x7FFF) {
		ram_bank_mode = value & MBC1_RAM_BANK_TOGGLE_MASK;
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		if(ram_enabled && hardware_details.ram) {
			const uint32_t ram_bank_offset = current_ram_bank_number * RAM_BANK_CAPACITY;
			address = (address - RAM_ADDRESS_DEFAULT_OFFSET) + ram_bank_offset;
			data_bus[address] = value;
		} else {
			write_to_logger("Attempted to write to external RAM address (%.4X) value %.2X when RAM is disabled \n", 2, address, value);
		}
	}
	
}

void mb2_writes(uint8_t data_bus[], uint16_t address, uint8_t value) {
	if(address >= 0x0000 && address <= 0x3FFF) {
		/* 
			This address range controls both RAM enable and ROM banking in MBC2 cartridges.
			The ram_enable_flag controls whether the specified address is modifying the state of ram_enable or 
			which ROM bank should be read from.
		*/
		bool ram_enable_flag = !IS_BIT_SET(address, MBC2_RAM_ENABLE_BIT_POSITION); 
		if(ram_enable_flag) {
			ram_enabled = ((value & 0x0F) == RAM_ENABLE_VALUE);
		} else {
			uint8_t rom_bank_number = value & MBC2_ROM_BANK_RANGE;
			uint32_t rom_size = ROM_KiB_CHUNKS * (1 << cart_header->rom_size); // Standard way of calculating ROM size as per docs
			uint16_t no_of_banks = rom_size / ROM_BANK_KiB_CHUNKS; // memory is banked into 16KiB chunks on gameboy cartridges
			current_rom_bank_number = rom_bank_number % no_of_banks;
		}
	}
	if(address >= 0xA000 && address <= 0xBFFF) {
		if(ram_enabled && hardware_details.ram) {
			if(address >= 0xA000 && address <= 0xA1FF) {
				uint16_t rel_address = address - RAM_ADDRESS_DEFAULT_OFFSET;
				uint8_t lower_byte = (value & 0x0F);
				data_bus[rel_address] = lower_byte;
			}
			if(address >= 0xA200 && address <= 0xBFFF) {
				while(address > 0xA1FF) {
					address-=0x0200;
				}
				uint16_t rel_address = address - RAM_ADDRESS_DEFAULT_OFFSET;
				uint8_t lower_byte = (value & 0x0F);
				data_bus[rel_address] = lower_byte;
			}
		} else {
			write_to_logger("Attempted to read from external RAM (%.4X) when RAM is disabled \n", 1, address);
		}
	}
}

void mb3_writes(uint8_t data_bus[], uint16_t address, uint8_t value) {
	// TODO
}

void mb5_writes(uint8_t data_bus[], uint16_t address, uint8_t value)  {
	// TODO
}

void mb6_writes(uint8_t data_bus[], uint16_t address, uint8_t value)  {
	// TODO
}

void mb7_writes(uint8_t data_bus[], uint16_t address, uint8_t value)  {
	// TODO
}

void mmm01_writes(uint8_t data_bus[], uint16_t address, uint8_t value)  {
	// TODO
}

void pocket_camera_writes(uint8_t data_bus[], uint16_t address, uint8_t value)  {
	// TODO
}

void bandai_tama5_writes(uint8_t data_bus[], uint16_t address, uint8_t value)  {
	// TODO
}

void huc1_writes(uint8_t data_bus[], uint16_t address, uint8_t value)  {
	// TODO
}

void huc3_writes(uint8_t data_bus[], uint16_t address, uint8_t value) {
	// TODO
}

void unused_writes(uint8_t data_bus[], uint16_t address, uint8_t value) {
	// TODO
}