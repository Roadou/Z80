#include "helper.h"
#include "log.h"
#include "cpu.h"
#include "Windows.h"
void init_lookup_table()
{
    z80_opcode_table[0x00] = &nop;
    z80_opcode_table[0x01] = &ld_rr_nn;
    z80_opcode_table[0x11] = &ld_rr_nn;
    z80_opcode_table[0x21] = &ld_rr_nn;
    z80_opcode_table[0x31] = &ld_rr_nn;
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

uint8_t program_bytes[] = {
    0x01, 0x34, 0x12, 0x11, 0xCD, 0xAB, 0x21, 0x0F, 0x0F, 0x31,
    0x00, 0xFF, 0x03, 0x13, 0x23, 0x33, 0x3E, 0x10, 0x06, 0x20,
    0x0E, 0x30, 0x16, 0x40, 0x1E, 0x50, 0x26, 0x60, 0x2E, 0x70,
    0x3C, 0x04, 0x0C, 0x14, 0x1C, 0x24, 0x2C
};


int main(int argc, char* argv[])
{
    log_info("Initializing CPU");
    Z80_State* cpu = malloc(sizeof(Z80_State));
    init_lookup_table();
    memcpy(cpu->memory, program_bytes, sizeof(program_bytes));
    cpu->PC = 0x0;
    emulate_cycle(cpu);
    return 0;
}