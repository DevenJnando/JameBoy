#include <stdint.h>
#include <stdbool.h>
#ifndef MBC1_ROM_BANK_RANGE
#define MBC1_ROM_BANK_RANGE 0b00011111
#endif
#ifndef MBC1_RAM_BANK_TOGGLE_MASK
#define MBC1_RAM_BANK_TOGGLE_MASK 0b00000001
#endif
#ifndef MBC1_RAM_BANK_REGISTER_MASK
#define MBC1_RAM_BANK_REGISTER_MASK 0b00000011
#endif
#ifndef MBC2_RAM_ENABLE_BIT_POSITION
#define MBC2_RAM_ENABLE_BIT_POSITION 8
#endif
#ifndef MBC2_ROM_BANK_RANGE
#define MBC2_ROM_BANK_RANGE 0b00001111
#endif
#ifndef RAM_ENABLE_VALUE
#define RAM_ENABLE_VALUE 0x0A
#endif
#ifndef ROM_KiB_CHUNKS
#define ROM_KiB_CHUNKS 32
#endif
#ifndef ROM_BANK_KiB_CHUNKS
#define ROM_BANK_KiB_CHUNKS 16
#endif
#ifndef ROM_BANK_CAPACITY
#define ROM_BANK_CAPACITY 0x4000
#endif
#ifndef RAM_BANK_CAPACITY
#define RAM_BANK_CAPACITY 0x2000
#endif
#ifndef RAM_ADDRESS_DEFAULT_OFFSET
#define RAM_ADDRESS_DEFAULT_OFFSET 0xA000
#endif

extern bool ram_enabled;

// Read/Write Controllers
uint8_t memory_bank_read_behaviour(void* data_bus_ptr, uint16_t address);
void memory_bank_write_behaviour(void* data_bus_ptr, uint16_t address, uint8_t value);

// Bank read operations
uint8_t rom_only_reads(uint8_t data_bus[], uint16_t address);
uint8_t mb1_reads(uint8_t data_bus[], uint16_t address);
uint8_t mb2_reads(uint8_t data_bus[], uint16_t address);
uint8_t mb3_reads(uint8_t data_bus[], uint16_t address);
uint8_t mb5_reads(uint8_t data_bus[], uint16_t address);
uint8_t mb6_reads(uint8_t data_bus[], uint16_t address);
uint8_t mb7_reads(uint8_t data_bus[], uint16_t address);
uint8_t mmm01_reads(uint8_t data_bus[], uint16_t address);
uint8_t pocket_camera_reads(uint8_t data_bus[], uint16_t address);
uint8_t bandai_tama5_reads(uint8_t data_bus[], uint16_t address);
uint8_t huc1_reads(uint8_t data_bus[], uint16_t address);
uint8_t huc3_reads(uint8_t data_bus[], uint16_t address);
uint8_t unused_reads(uint8_t data_bus[], uint16_t address);

// Bank write operations
void rom_only_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void mb1_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void mb2_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void mb3_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void mb5_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void mb6_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void mb7_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void mmm01_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void pocket_camera_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void bandai_tama5_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void huc1_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void huc3_writes(uint8_t data_bus[], uint16_t address, uint8_t value);
void unused_writes(uint8_t data_bus[], uint16_t address, uint8_t value);