#include <stdio.h>
#include <stdint.h>
#include <sys/types.h>
#include <inttypes.h>

uint32_t registers[16] = {
    [0]=0, /*zr*/ 
    [1]=0, 
    [2]=0, 
    [3]=0, 
    [4]=0, 
    [5]=0, 
    [6]=0, 
    [7]=0,
    [8]=0, 
    [9]=0, 
    [10]=0, 
    [11]=0, 
    [12]=0, 
    [13]=0, 
    [14]=0,/*sp*/ 
    [15]=0 /*flags*/
};

struct decoded_instruction {
    uint32_t mode;
    uint32_t is_imm;
    uint32_t opcode;
    uint32_t dest;
    uint32_t regA;
    uint32_t regB;
    uint32_t imm_val;
};

uint32_t count = 0;
uint32_t counter(uint32_t value, _Bool overwrite) {
    if (overwrite == 1) {count = value;}
    else {count += 4;};
    return 0;
};

struct decoded_instruction decode(uint32_t instruction_32) {
    /* 
    0MM0OOOO DDDDAAAA 0000BBBB 00000000 
    0MM1OOOO DDDDAAAA IIIIIIII IIIIIIII
    MM = Mode
    0/1 after Mode = Immediate
    OOOO = Opcode
    DDDD = Destination Register
    AAAA = Register A
    BBBB = Register B
    I = Immediate Value
    */
    uint32_t is_imm = (instruction_32 >> 28) & 0x1;
    struct decoded_instruction instruction = {
        (instruction_32 >> 29) & 0x3, 
        is_imm,
        (instruction_32 >> 24) & 0xF, 
        (instruction_32 >> 20) & 0xF, 
        (instruction_32 >> 16) & 0xF, 
        0, 0 
    };
    if (is_imm == 1) {instruction.imm_val = instruction_32 & 0xFFFF;}
    else {instruction.regB = (instruction_32 >> 8) & 0xF;};
    return instruction;
}

uint32_t ALU(int arg, uint32_t argA, uint32_t argB) {
    uint32_t output = 0;
    switch (arg) {
        case 0: /*NAND*/uint32_t nand = argA & argB; output = ~nand; break;
        case 1: /*OR*/  output = argA | argB; break;
        case 2: /*AND*/ output = argA & argB; break;
        case 3: /*NOR*/ uint32_t nor = argA | argB; output = ~nor; break;
        case 4: /*ADD*/ output = argA + argB; break;
        case 5: /*SUB*/ output = argA - argB; break;
        case 6: /*XOR*/ output = argA ^ argB; break;  
        case 7: /*LSL*/ output = argA << (argB % 32); break;
        case 8: /*LSR*/ output = argA >> (argB % 32); break;
        case 9: /*ASR*/ 
            if ((argB % 32) == 0) {output = argA; break;}
            else {
                uint32_t sign = (argA >> 31) & 0x1; 
                uint32_t shift = argA >> (argB & 0x1F);
                uint32_t fill = 0;
                if (sign == 1) {fill = 0xFFFFFFFF << (32 - (argB & 0x1F));};
                output = shift | fill;
                break;
            }
        case 10:/*CMP*/
            uint32_t equal = argA == argB;
            uint32_t low = (argA < argB) << 1;
            int32_t argAs = argA;
            int32_t argBs = argB;
            uint32_t less = (argAs < argBs) << 2;
            output = equal | low | less;
            break;              
    };
    return output;
}

uint32_t jumpCondition(uint32_t opcode) {
    _Bool jump = 0;
    uint32_t flag = registers[15];
    jump = (opcode & 0x7) & flag;
    if ((opcode >> 3) == 1) {jump = !jump;};
    return jump;
};

int main(void) {
    uint32_t program[2] = {
        [0]=0x3110002A, // mov r1, 42
        [1]=0x02000100 // out r1
    };
    uint32_t programLength = sizeof(program);

    while ((count / 4) < programLength / 8) {
        uint32_t fetch = program[count / 4];
        struct decoded_instruction instruction = decode(fetch);
        uint32_t busA = instruction.regA;
        uint32_t busB = 0;
        if (instruction.is_imm == 1) {
            uint32_t busB = instruction.imm_val;
        }
        else {
            uint32_t busB = instruction.regB;
        };
        switch (instruction.mode) {
            case 0: 
                printf("Output:%08" PRIx32 "\n", busB);
                counter(0, 0); 
                break;
            case 1: 
                registers[instruction.dest] = ALU(instruction.opcode, busA, busB); 
                counter(0, 0); 
                break;
            case 2: 
                uint32_t jump = jumpCondition(instruction.opcode); 
                if (jump != 0) {counter(busB, 1);}
                else {counter(0, 0);};
                break;
        };
    }
};