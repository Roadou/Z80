#include "helper.h"
#include "log.h"
#include "cpu.h"

void init_lookup_table()
{
    z80_opcode_table[0x00] = &NOP;
    z80_opcode_table[0x01] = &LD_rr_nn;
    z80_opcode_table[0x11] = &LD_rr_nn;
    z80_opcode_table[0x21] = &LD_rr_nn;
    z80_opcode_table[0x31] = &LD_rr_nn;
}

void emulate_cycle(Z80_State* cpu)
{
    cpu->opcode = fetch_byte(cpu);

    instruction_handler handler = z80_opcode_table[cpu->opcode];
    if(handler) {
        log_info("Found handler");
        handler(cpu);
    }
    else {
        log_error("Unknown opcode!! 0x%x", cpu->opcode);
    }
}

int main(int* argc, char* argv[])
{
    log_info("Initializing CPU");
    Z80_State* cpu = malloc(sizeof(Z80_State));
    init_lookup_table();
    cpu->memory[0x1000] = 0x21;
    cpu->memory[0x1001] = 0x34;
    cpu->memory[0x1002] = 0x12;
    cpu->PC = 0x1000;
    emulate_cycle(cpu);
    return 0;
}