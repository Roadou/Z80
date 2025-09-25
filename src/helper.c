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

static inline uint8_t alu_inc(Z80_State* cpu, uint8_t value)
{
    uint8_t result = value + 1;
    cpu->F.S = (result & 0x80) != 0;
    cpu->F.Z = (result == 0);
    cpu->F.H = ((value & 0x0F) + 1) > 0x0F;
    cpu->F.PV = (value == 0x7F);
    cpu->F.N = 0;
}

static inline uint8_t alu_dec(Z80_State* cpu, uint8_t value)
{
    uint8_t result = value - 1;
    cpu->F.S = (result & 0x80) != 0;
    cpu->F.Z = (result == 0);
    cpu->F.H = (value & 0x0F) == 0;
    cpu->F.PV = (value == 0x7F);
    cpu->F.N = 1;
}

