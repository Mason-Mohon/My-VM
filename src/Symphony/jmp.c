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
    uint32_t jump = 0;
    /* je opcode: 0001 # Jumps to %a if the values were equal (reading results from 'flags'). */
    /* jne opcode: 1001 # Jumps to %a if the values were not equal (reading results from 'flags'). */
    /* jb opcode: 0010 # Jumps to %a if the first value was below (unsigned) the second (reading results from 'flags'). */
    /* jae opcode: 1010 # Jumps to %a if the first value was above (unsigned) or equal to the second (reading results from 'flags').*/
    /* jbe opcode: 0011 # Jumps to %a if the First value was below (unsigned) or equal to the second (reading results from 'flags'). */
    /* ja opcode: 1011 # Jumps to %a if the first value was above (unsigned) the second (reading results from 'flags'). */
    /* jl opcode: 0100 # Jumps to %a if the first value was less (signed) than the second (reading results from 'flags'). */
    /* jge opcode: 1100 # Jumps to %a if the first value was greater (signed) or equal to the second (reading results from 'flags'). */
    /* jle opcode: 0101 # Jumps to %a if the first value was less (signed) or equal to the second (reading results from 'flags'). */
    /* jg opcode: 1101  # Jumps to %a if the first value was greater (signed) than the second (reading results from 'flags'). */
    
    
    return jump;
};

int main(void) {

}