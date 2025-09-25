#ifndef _H_CPU
#define _H_CPU
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "log.h"


// Define RAM size to 65536 bytes (64Kb)
#define MEM_SIZE 65536

typedef struct {
    uint8_t C   : 1; // Carry Flag
    uint8_t N   : 1; // Add/Substract flag
    uint8_t PV  : 1; // Parity flag
    uint8_t F3  : 1; // Unused
    uint8_t H   : 1; // Half Carry Flag
    uint8_t F5  : 1; // Unused
    uint8_t Z   : 1; // Zero Flag
    uint8_t S   : 1; // Sign Flag
} FlagRegister;

typedef struct z80_registers {
    // Main registers
    uint8_t A;      // Accumulator
    FlagRegister F; // Flag register
    uint16_t BC;    // B-C register
    uint16_t DE;    // D-E Register
    uint16_t HL;    // H-L Register

    // Shadow registers
    uint8_t _A;
    FlagRegister _F;
    uint16_t _BC;
    uint16_t _DE;
    uint16_t _HL;

    // Special registers
    uint8_t I;      // Interrupt Vector
    uint8_t R;      // Memory Refresh
    uint16_t IX;    // Index Register IX
    uint16_t IY;    // Index Register IY
    uint16_t SP;    // Stack Pointer
    uint16_t PC;    // Program Counter

    // Others
    bool halted;
    bool iff1;      // Interrupt flip-flops 1
    bool iff2;      // Interrupt flip-flops 2

    uint8_t memory[MEM_SIZE];
    uint8_t opcode; // Current opcode
} Z80_State;

typedef void (*instruction_handler)(Z80_State*);


//Instructions
extern int nop(Z80_State*);
extern int ld_rr_nn(Z80_State*);
int inc_r16(Z80_State*);
extern int ld_r16_nn(Z80_State*);

extern instruction_handler z80_opcode_table[256];
// Main registers getters/setters

// B-C Registers
static inline uint16_t  get_BC(const Z80_State* cpu)        { return cpu->BC;                                       }
static inline void      set_BC(Z80_State* cpu, uint16_t v)  { cpu->BC = v;                                          }
static inline uint8_t   get_B(const Z80_State* cpu)         { return (uint8_t)(cpu->BC >> 8);                       }
static inline void      set_B(Z80_State* cpu, uint8_t v)    { cpu->BC = (cpu->BC & 0x00FF) | ((uint16_t)v << 8);    }
static inline uint8_t   get_C(const Z80_State* cpu)         { return (uint8_t)(cpu->BC & 0x00FF);                   }
static inline void      set_C(Z80_State* cpu, uint8_t v)    { cpu->BC = (cpu->BC & 0xFF00) | (uint16_t)v;           }  

// D-E Registers
static inline uint16_t  get_DE(const Z80_State* cpu)        { return cpu->DE;                                       }
static inline void      set_DE(Z80_State* cpu, uint16_t v)  { cpu->DE = v;                                          }
static inline uint8_t   get_D(const Z80_State* cpu)         { return (uint8_t)(cpu->DE >> 8);                       }
static inline void      set_D(Z80_State* cpu, uint8_t v)    { cpu->DE = (cpu->DE & 0x00FF) | ((uint16_t)v << 8);    }
static inline uint8_t   get_E(const Z80_State* cpu)         { return (uint8_t)(cpu->DE & 0x00FF);                   }
static inline void      set_E(Z80_State* cpu, uint8_t v)    { cpu->DE = (cpu->DE & 0xFF00) | (uint16_t)v;           }  

// H-L Registers
static inline uint16_t  get_HL(const Z80_State* cpu)        { return cpu->HL;                                       }
static inline void      set_HL(Z80_State* cpu, uint16_t v)  { cpu->HL = v;                                          }
static inline uint8_t   get_H(const Z80_State* cpu)         { return (uint8_t)(cpu->HL >> 8);                       }
static inline void      set_H(Z80_State* cpu, uint8_t v)    { cpu->HL = (cpu->HL & 0x00FF) | ((uint16_t)v << 8);    }
static inline uint8_t   get_L(const Z80_State* cpu)         { return (uint8_t)(cpu->HL & 0x00FF);                   }
static inline void      set_L(Z80_State* cpu, uint8_t v)    { cpu->HL = (cpu->HL & 0xFF00) | (uint16_t)v;           }  
#pragma endregion

// Shadow registers getters/setters
// B-C Shadow Registers
static inline uint16_t  get__BC(const Z80_State* cpu)        { return cpu->_BC;                                     }
static inline void      set__BC(Z80_State* cpu, uint16_t v)  { cpu->_BC = v;                                        }
static inline uint8_t   get__B(const Z80_State* cpu)         { return (uint8_t)(cpu->_BC >> 8);                     }
static inline void      set__B(Z80_State* cpu, uint8_t v)    { cpu->_BC = (cpu->_BC & 0x00FF) | ((uint16_t)v << 8); }
static inline uint8_t   get__C(const Z80_State* cpu)         { return (uint8_t)(cpu->_BC & 0x00FF);                 }
static inline void      set__C(Z80_State* cpu, uint8_t v)    { cpu->_BC = (cpu->_BC & 0xFF00) | (uint16_t)v;        }  

// D-E Shadow Registers
static inline uint16_t  get__DE(const Z80_State* cpu)        { return cpu->_DE;                                     }
static inline void      set__DE(Z80_State* cpu, uint16_t v)  { cpu->_DE = v;                                        }
static inline uint8_t   get__D(const Z80_State* cpu)         { return (uint8_t)(cpu->_DE >> 8);                     }
static inline void      set__D(Z80_State* cpu, uint8_t v)    { cpu->_DE = (cpu->_DE & 0x00FF) | ((uint16_t)v << 8); }
static inline uint8_t   get__E(const Z80_State* cpu)         { return (uint8_t)(cpu->_DE & 0x00FF);                 }
static inline void      set__E(Z80_State* cpu, uint8_t v)    { cpu->_DE = (cpu->_DE & 0xFF00) | (uint16_t)v;        }  

// H-L Shadow Registers
static inline uint16_t  get__HL(const Z80_State* cpu)        { return cpu->_HL;                                     }
static inline void      set__HL(Z80_State* cpu, uint16_t v)  { cpu->_HL = v;                                        }
static inline uint8_t   get__H(const Z80_State* cpu)         { return (uint8_t)(cpu->_HL >> 8);                     }
static inline void      set__H(Z80_State* cpu, uint8_t v)    { cpu->_HL = (cpu->_HL & 0x00FF) | ((uint16_t)v << 8); }
static inline uint8_t   get__L(const Z80_State* cpu)         { return (uint8_t)(cpu->_HL & 0x00FF);                 }
static inline void      set__L(Z80_State* cpu, uint8_t v)    { cpu->_HL = (cpu->_HL & 0xFF00) | (uint16_t)v;        }

// Special Registers
static inline void      set_PC(Z80_State* cpu, uint16_t v)   { cpu->PC = v;     }
static inline uint16_t  get_PC(const Z80_State* cpu)         { return cpu->PC;  }

static inline void      set_SP(Z80_State* cpu, uint16_t v)   { cpu->SP = v;     }
static inline uint16_t  get_SP(const Z80_State* cpu)         { return cpu->SP;  }

static inline uint8_t   get_A(Z80_State* cpu)                { return cpu->A;          }
static inline void      set_A(Z80_State* cpu, uint16_t v)    { cpu->A = v;      }

#endif