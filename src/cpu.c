#include "helper.h"
#include "cpu.h"


instruction_handler z80_opcode_table[256];


int nop(Z80_State* cpu)
{
    printf("NOP\n");
    cpu->PC++;
}


int ld_rr_nn(Z80_State* cpu)
{
    uint16_t nn = fetch_word(cpu);
    uint8_t reg_index = (cpu->opcode >> 4) & 0x3;
    log_trace("LD %d, %d", reg_index, nn);
    switch(reg_index)
    {
        
        case 0: set_BC(cpu, nn);
                break;
        case 1: set_DE(cpu, nn);
                break;
        case 2: set_HL(cpu, nn);
                break;
        case 3: set_SP(cpu, nn);
                break;
    }
    cpu->PC++;
}

/// @brief Adds one to a 16 bits register
int inc_r16(Z80_State* cpu)
{

    uint8_t reg_index = (cpu->opcode >> 4) & 0x03;
    switch(reg_index)
    {
        case 0: 
                set_BC(cpu, get_BC(cpu)+1);
                break;
        case 1:
                set_DE(cpu, get_DE(cpu)+1);
                break;
        case 2: 
                set_HL(cpu, get_HL(cpu)+1);
                break;
        case 3:
                set_SP(cpu, get_SP(cpu)+1);
                break;
    }
    cpu->PC++;
    return 6;
}

/// @brief Adds one to a 8 bits register 
int inc_r8(Z80_State* cpu)
{
    uint8_t index = (cpu->opcode >> 3) & 0x7;
    switch(index)
    {
        case 0: set_B(cpu, alu_inc(cpu, get_B(cpu))); break;
        case 1: set_C(cpu, alu_inc(cpu, get_C(cpu))); break;
        case 2: set_D(cpu, alu_inc(cpu, get_D(cpu))); break;
        case 3: set_E(cpu, alu_inc(cpu, get_E(cpu))); break;
        case 4: set_H(cpu, alu_inc(cpu, get_H(cpu))); break;
        case 5: set_L(cpu, alu_inc(cpu, get_L(cpu))); break;
        case 6: 
        {
            uint16_t addr   = get_HL(cpu);
            uint8_t  val    = cpu_read8(cpu, addr);

        }
        case 7: set_A(cpu, alu_inc(cpu, get_A(cpu))); break;
    }
    
}

/// @brief loads nn into a 16 bits register (BC, DE, HL, SP)
int ld_r16_nn(Z80_State* cpu)
{
    uint8_t index = (cpu->opcode >> 4) & 0x3;
    uint16_t nn = fetch_word(cpu->PC+1);

    switch(index)
    {
        case 0: set_BC(cpu, nn);    break;
        case 1: set_DE(cpu, nn);    break;
        case 2: set_HL(cpu, nn);    break;
        case 3: set_SP(cpu, nn);    break;
    }
    cpu->PC += 2;
    return 10;
}

int inc_p_hl(Z80_State* cpu)
{

}