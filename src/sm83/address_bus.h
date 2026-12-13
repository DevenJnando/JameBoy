#include <stdint.h>
#ifndef IE_ADDRESS
#define IE_ADDRESS 0xFFFF // Interrupt enable register
#endif
#ifndef IF_ADDRESS
#define IF_ADDRESS 0xFF0F // Interrupt flag register
#endif
#ifndef DIV_ADDRESS
#define DIV_ADDRESS 0xFF04 // Divider register
#endif
#ifndef TIMA_ADDRESS
#define TIMA_ADDRESS 0xFF05 // Timer counter
#endif
#ifndef TMA_ADDRESS
#define TMA_ADDRESS 0xFF06 // Timer modulo
#endif
#ifndef TAC_ADDRESS
#define TAC_ADDRESS 0xFF07 // Timer control
#endif
#ifndef MEMORY_SIZE
#define MEMORY_SIZE 64 * 1024 // 64KB address size since address bus is 16-bits in length
#endif
#ifndef EXTERNAL_RAM_SIZE
#define EXTERNAL_RAM_SIZE 8 * 4 * 1024
#endif

extern uint8_t memory_map[MEMORY_SIZE];
extern uint8_t external_ram[EXTERNAL_RAM_SIZE];

uint8_t address_bus_read(uint16_t address);
void address_bus_write(uint16_t address, uint8_t value);
void direct_copy(uint16_t old_address, uint16_t new_address);
