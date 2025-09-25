#include "helper.h"

uint8_t fetch_byte(Z80_State* cpu) 
{
    uint8_t byte = cpu->memory[cpu->PC];
    cpu->PC++;
    return byte;
}

uint16_t fetch_word(Z80_State* cpu)
{
    uint8_t low_byte = fetch_byte(cpu);
    uint8_t high_byte = fetch_byte(cpu);
    return ((uint16_t) high_byte << 8) | low_byte;
}

