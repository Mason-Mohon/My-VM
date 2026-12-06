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

uint32_t jumpCondition(uint32_t opcode) {
    _Bool jump = 0;
    uint32_t flag = registers[15];
    jump = (opcode & 0x7) & flag;
    if ((opcode >> 3) == 1) {jump = !jump;};
    return jump;
};

int main(void) {
    registers[15] = 1;
    printf("JNE Test:%08" PRIx32 "\n", jumpCondition(9));
    registers[15] = 8;
    printf("JMP Test:%08" PRIx32 "\n", jumpCondition(8));
}