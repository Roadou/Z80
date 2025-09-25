#include "helper.h"
#include "cpu.h"


instruction_handler z80_opcode_table[256];


void nop(Z80_State* cpu)
{
    printf("NOP\n");
    cpu->PC++;
}

void ld_rr_nn(Z80_State* cpu)
{
    uint16_t nn = fetch_word(cpu);
    uint8_t reg_index = (cpu->opcode >> 4) & 0x03;
    log_trace("LD_rr_nn, index: %d", reg_index);
    switch(reg_index)
    {
        
        case 0b00: get_BC(cpu);
                    break;
        case 0b01: get_DE(cpu);
                    break;
        case 0b10: get_HL(cpu);
                    break;
        case 0b11: cpu->SP = nn;
                    break;
    }
    cpu->PC++;
}

void inc_r16(Z80_State* cpu)
{

    uint8_t reg_index = (cpu->opcode >> 4) & 0x03;
    switch(reg_index)
    {
        case 0b00: 
                set_BC(cpu, get_BC(cpu)+1);
                break;
        case 0b01:
                set_DE(cpu, get_DE(cpu)+1);
                break;
        case 0b10: 
                set_HL(cpu, get_HL(cpu)+1);
                break;
        case 0b11: 
                set_SP(cpu, get_SP(cpu)+1);
                break;
    }
    cpu->PC++;
}

void inc_r8(Z80_State* cpu)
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
        case 7:
        

    }
    
}

void inc_p_hl(Z80_State* cpu)
{

}