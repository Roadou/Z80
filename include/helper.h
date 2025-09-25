#ifndef _H_HELPER
#define _H_HELPER
#include "cpu.h"
#include "log.h"


uint8_t fetch_byte(Z80_State* cpu);
uint16_t fetch_word(Z80_State* cpu);
static inline uint8_t   LOW_Byte(uint16_t value)  { return (uint8_t)(value & 0x00FF);  }
static inline uint8_t   HI_Byte(uint16_t value)   { return (uint8_t)(value >> 8);      }

static inline uint8_t   alu_inc(Z80_State* cpu, uint8_t value);
static inline uint8_t   alu_dec(Z80_State* cpu, uint8_t value);

static inline uint8_t   cpu_read8(Z80_State* cpu, uint8_t addr)     { return cpu->memory[addr];                                 }
static inline uint16_t  cpu_read16(Z80_State* cpu, uint16_t addr)   { return cpu->memory[addr] | (cpu->memory[addr + 1] << 8);  }

static inline void      cpu_write8(Z80_State* cpu, uint16_t addr, uint8_t value)   { cpu->memory[addr] = value; }
static inline void      cpu_write16(Z80_State* cpu, uint16_t addr, uint16_t value)  { 
    cpu->memory[addr]   = value & 0xFF;
    cpu->memory[addr+1] = (value >> 8) & 0xFF;
}


static inline uint8_t alu_inc(Z80_State* cpu, uint8_t value)
{
    uint8_t result = value + 1;
    cpu->F.S = (result & 0x80) != 0;
    cpu->F.Z = (result == 0);
    cpu->F.H = ((value & 0x0F) + 1) > 0x0F;
    cpu->F.PV = (value == 0x7F);
    cpu->F.N = 0;
    return result;
}

static inline uint8_t alu_dec(Z80_State* cpu, uint8_t value)
{
    uint8_t result = value - 1;
    cpu->F.S = (result & 0x80) != 0;
    cpu->F.Z = (result == 0);
    cpu->F.H = (value & 0x0F) == 0;
    cpu->F.PV = (value == 0x7F);
    cpu->F.N = 1;
    return result;
}


#endif

