#include <cstdio>
#include <cstdlib>
#include <conio.h>

enum registers {
    R1 = 0b00000001,
    R2 = 0b00000010,
    R3 = 0b00000011,
    R4 = 0b00000100,
    R5 = 0b00000101,
    R6 = 0b00000110,
    R7 = 0b00000111,
    R8 = 0b00001000,
};

enum opcodes {
    MOV = 0b00000001,
    ADD = 0b00000010,
    SUB = 0b00000011,
    MUL = 0b00000100,
    DIV = 0b00000101
};

char is_reg(int reg){
    if ((reg & 0b00001111) > 0 && (reg & 0b00001111) < 9)
        return 1;
    else
        return 0;
}

int main(){
    FILE *file = fopen("app.ex32", "rb");
    if (file == NULL){
        printf("err open");
        exit(-1);
    }
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    unsigned char program[file_size];

    fread(program, 1, file_size, file);
    fclose(file);

    int program_len = sizeof(program)/sizeof(program[0]);

    int reg[8] = { 0 };
    
    for(int pc = 0; pc < program_len;){
        if (program[pc] == MOV){
            if (is_reg(program[pc + 1])){
                if (program[pc + 1] & 0b10000000){
                    reg[(program[pc+1] & 0b00001111) - 1] = reg[program[pc+2] - 1];
                }
                else {
                    reg[program[pc+1] - 1] = program[pc+2];
                }
            }
            pc += 3;
        }
        if (program[pc] == ADD){
            if (is_reg(program[pc + 1])){
                if (program[pc + 1] & 0b10000000){
                    reg[(program[pc+1] & 0b00001111) - 1] += reg[program[pc+2] - 1];
                }
                else {
                    reg[program[pc+1] - 1] += program[pc+2];
                }
            }
            pc += 3;
        }
        if (program[pc] == SUB){
            if (is_reg(program[pc + 1])){
                if (program[pc + 1] & 0b10000000){
                    reg[(program[pc+1] & 0b00001111) - 1] -= reg[program[pc+2] - 1];
                }
                else {
                    reg[program[pc+1] - 1] -= program[pc+2];
                }
            }
            pc += 3;
        }
        if (program[pc] == MUL){
            if (is_reg(program[pc + 1])){
                if (program[pc + 1] & 0b10000000){
                    reg[(program[pc+1] & 0b00001111) - 1] *= reg[program[pc+2] - 1];
                }
                else {
                    reg[program[pc+1] - 1] *= program[pc+2];
                }
            }
            pc += 3;
        }
        if (program[pc] == DIV){
            if (is_reg(program[pc + 1])){
                if (program[pc + 1] & 0b10000000){
                    reg[(program[pc+1] & 0b00001111) - 1] /= reg[program[pc+2] - 1];
                }
                else {
                    reg[program[pc+1] - 1] /= program[pc+2];
                }
            }
            pc += 3;
        }
    }

    for(int i = 0; i < 8; i++)
        printf("%d ", reg[i]);

    _getch();
    return 0;
}