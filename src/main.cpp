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
    MOV  = 0b00000001,
    ADD  = 0b00000010,
    SUB  = 0b00000011,
    MUL  = 0b00000100,
    DIV  = 0b00000101,
    JMP  = 0b00000110,
    PRNT = 0b00000111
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
    
    for(int ip = 0; ip < program_len;){
        if (program[ip] == MOV){
            if (is_reg(program[ip + 1])){
                if (program[ip + 1] & 0b10000000){
                    reg[(program[ip+1] & 0b00001111) - 1] = reg[program[ip+2] - 1];
                }
                else {
                    reg[program[ip+1] - 1] = program[ip+2];
                }
            }
            ip += 3;
        }
        else if (program[ip] == ADD){
            if (is_reg(program[ip + 1])){
                if (program[ip + 1] & 0b10000000){
                    reg[(program[ip+1] & 0b00001111) - 1] += reg[program[ip+2] - 1];
                }
                else {
                    reg[program[ip+1] - 1] += program[ip+2];
                }
            }
            ip += 3;
        }
        else if (program[ip] == SUB){
            if (is_reg(program[ip + 1])){
                if (program[ip + 1] & 0b10000000){
                    reg[(program[ip+1] & 0b00001111) - 1] -= reg[program[ip+2] - 1];
                }
                else {
                    reg[program[ip+1] - 1] -= program[ip+2];
                }
            }
            ip += 3;
        }
        else if (program[ip] == MUL){
            if (is_reg(program[ip + 1])){
                if (program[ip + 1] & 0b10000000){
                    reg[(program[ip+1] & 0b00001111) - 1] *= reg[program[ip+2] - 1];
                }
                else {
                    reg[program[ip+1] - 1] *= program[ip+2];
                }
            }
            ip += 3;
        }
        else if (program[ip] == DIV){
            if (is_reg(program[ip + 1])){
                if (program[ip + 1] & 0b10000000){
                    reg[(program[ip+1] & 0b00001111) - 1] /= reg[program[ip+2] - 1];
                }
                else {
                    reg[program[ip+1] - 1] /= program[ip+2];
                }
            }
            ip += 3;
        }
        else if (program[ip] == JMP){
            ip = program[ip+1];
        }
        else if (program[ip] == PRNT){
            printf("%d \n", reg[program[ip+1] - 1]);
            ip += 2;
        }
    }

    for(int i = 0; i < 8; i++)
        printf("%d ", reg[i]);

    _getch();
    return 0;
}