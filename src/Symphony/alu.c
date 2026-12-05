#include <stdio.h>
#include <stdint.h>
#include <sys/types.h>
#include <inttypes.h>

uint32_t registers[8] = {[0]=0, [1]=0, [2]=0, [3]=0, [4]=0, [5]=0, [6]=0, [7]=0};

uint32_t ALU(int arg, uint32_t src1, uint32_t src2) {

    uint32_t output = 0;
    uint32_t argA = registers[src1];
    uint32_t argB = registers[src2];

    switch (arg) {
        case 0: /*NAND*/uint32_t nand = argA & argB; output = ~nand; break;
        case 1: /*OR*/  output = argA | argB; break;
        case 2: /*AND*/ output = argA & argB; break;
        case 3: /*NOR*/ uint32_t nor = argA | argB; output = ~nor; break;
        case 4: /*ADD*/ output = argA + argB; break;
        case 5: /*SUB*/ output = argA - argB; break;
        case 6: /*XOR*/ output = argA ^ argB; break;  
        case 7: /*LSL*/ output = argA << argB; break;
        case 8: /*LSR*/ output = argA >> argB; break;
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

int main(void) {
    registers[0] = 0x80000000;
    registers[1] = 1;
    registers[2] = 32;
    registers[3] = 33;

    printf("Output 1:%08" PRIx32 "\n", ALU(9,0,1));
    printf("Output 2:%08" PRIx32 "\n", ALU(9,0,2));
    printf("Output 3:%08" PRIx32 "\n", ALU(9,0,3));

    /*CMP stress test*/
    registers[4] = 0xFFFFFFFF;
    printf("Equal CMP, output 1:%08" PRIx32 "\n", ALU(10,1,1));
    printf("Two small positives 1 CMP, output 6:%08" PRIx32 "\n", ALU(10,2,3));
    printf("Two small positives 2 CMP, output 0:%08" PRIx32 "\n", ALU(10,3,2));
    printf("Two negatives 1 CMP, output 6:%08" PRIx32 "\n", ALU(10,0,4));
    printf("Two negatives 2 CMP, output 0:%08" PRIx32 "\n", ALU(10,4,0));
    printf("Neg and Pos 1 CMP, output 4:%08" PRIx32 "\n", ALU(10, 4, 1));
    printf("Neg and Pos 1 CMP, output 2:%08" PRIx32 "\n", ALU(10, 1, 4));
};