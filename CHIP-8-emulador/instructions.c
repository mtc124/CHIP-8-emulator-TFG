#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "chip8.h"

#define MASK0 0x000F
#define MASK4 0x00F0
#define MASK8 0x0F00
#define MASK16 0xF000


void instr_00E0(struct chip8* chip8_pnt) {
	

}


void instr_00EE(struct chip8* chip8_pnt) {


}

void instr_0NNN(struct chip8* chip8_pnt) {


}

void instr_1NNN(struct chip8* chip8_pnt){
	/*1NNN (JMP): Salta a la direcci ´on NNN. PC = NNN.*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint16_t addr = opc & 0x0FFF;

	uint16_t pc = chip8_pnt->pc;

	pc = addr;
}

void instr_2NNN(struct chip8* chip8_pnt){
	/*2NNN (JMP): Ejecuta una subrutina que empieza en la direcci ´on NNN. Guarda
	en el PC la direcci ´on NNN. Guarda el PC actual en la pila y aumenta en una unidad
	el SP.
	B*/

	uint16_t opc = chip8_pnt->opcode;

	uint16_t addr = opc & 0x0FFF;

	uint16_t* stack = chip8_pnt->stack;

	uint8_t* sp = &chip8_pnt->sp;

	uint16_t* pc = &chip8_pnt->pc;

	stack[*sp] = *pc;

	sp += 1;
	
	*pc = addr;

}

void instr_3XNN(struct chip8* chip8_pnt){


}

void instr_4XNN(struct chip8* chip8_pnt) {


}

void instr_5XY0(struct chip8* chip8_pnt){


}

void instr_6XNN(struct chip8* chip8_pnt){
	/*6XNN (MOV): VX = NN. Almacena el valor NN en VX.*/
	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t inm = (opc & 0x00FF);

	uint8_t* v = chip8_pnt->data_registers_v;

	v[x] = inm;

}

void instr_7XNN(struct chip8* chip8_pnt){
	/*7XNN (ADDi): VX = VX + NN. Suma el valor NN a VX*/

	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t inm = (opc & 0x00FF);

	uint8_t *v = chip8_pnt->data_registers_v;

	uint16_t add = v[x] + inm;

	v[x] = add;

}

void instr_8XY0(struct chip8* chip8_pnt){
	/*8XY0 (MOV): VX = VY. Almacena el valor de VY en VX*/

	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0800) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t* v = chip8_pnt->data_registers_v;

	v[x] = v[y];

}

void instr_8XY1(struct chip8* chip8_pnt){
	/*8XY1 (OR): VX = VX OR VY*/

	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t or = v[x] | v[y];

	v[x] = or;

}
void instr_8XY2(struct chip8* chip8_pnt){
	/*8XY2 (AND): VX = VX AND VY*/

	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t and = v[x] & v[y];

	v[x] = and;

}
void instr_8XY3(struct chip8* chip8_pnt){
	/*8XY3 (XOR): VX = VX XOR VY.*/

	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t xor = v[x] ^ v[y];

	v[x] = xor;

}

void instr_8XY4(struct chip8* chip8_pnt) {
	/*8XY4 (ADD): Suma VX = VX + VY. VF = 01 si hay acarreo (si el numero resulta
	ser mayor de 8 bits), si no VF = 00*/

	uint16_t opc = chip8_pnt->opcode;
	
	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t *v = chip8_pnt->data_registers_v;

	uint16_t add=v[x]+v[y];
	v[x]= add & 0x00FF;
	 

	if (add > 0xFF) {
		v[0xF] = 0x1;
	}else{
		v[0xF] = 0x0;
	}
}

void instr_8XY5(struct chip8* chip8_pnt){
	/*8XY5(SUB) : Resta VX = VX - VY.VF = 00 si hay pr´estamo, borrow(hay borrow
		si VY > VX). Si no VF = 01. Es decir, hace un NOT al borrow*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t *v = chip8_pnt->data_registers_v;

	uint16_t sub = v[x] - v[y];
	v[x] = sub & 0x00FF;


	if (v[x] > v[y]) {
		v[0xF] = 0x1;
	}
	else {
		v[0xF] = 0x0;
	}
}


void instr_8XY6(struct chip8* chip8_pnt){
	/*8XY6(SHR) : Almacena en VX el valor de VY desplazado un bit a la derecha.
		VF(el registro F) = bit menos significativo de VY antes del desplazamiento.VY no
		cambia*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t lsb = v[y] & 0x0001;
	v[0xF] = lsb;

	uint8_t shr = v[y] >> 1;
	v[x] = shr;

}

void instr_8XY7(struct chip8* chip8_pnt) {
	/*8XY7(SUB con operandos inversos) : Resta VX = VY - VX.VF = 00 si hay
		pr´estamo(hay borrow si VX > VY), si no VF = 01. Es decir, hace un NOT al
		borrow.*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t *v = chip8_pnt->data_registers_v;

	uint16_t sub = v[y] - v[x];
	v[x] = sub & 0xFF;


	if (v[x] < v[y]) {
		v[0xF] = 0x1;
	}
	else {
		v[0xF] = 0x0;
	}
}


void instr_8XYE(struct chip8* chip8_pnt){
	/*8XYE (SHL): Almacena en VX el valor de VY desplazado un bit a la izquierda.
	VF = bit m´as significativo de VY antes del desplazamiento. VY no cambia*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t y = (opc & 0x00F0) >> 4;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t msb = (v[y] & 0x80) >> 7;
	v[0xF] = msb;

	uint8_t shl = v[y] << 1;
	v[x] = shl;
}

void instr_9XY0(struct chip8* chip8_pnt); //20 -
void instr_ANNN(struct chip8* chip8_pnt) {
	/*ANNN (MOV): I (el registro I) = NNN.*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint8_t inm = opc & 0x0FFF;  
	
	uint16_t i = chip8_pnt->adress_register_i;

	i = inm;
}

void instr_BNNN(struct chip8* chip8_pnt){
	/*BNNN (JMP): Salta a la direcci ´on NNN + V0. Guarda en el PC la direcci ´on NNN
	+ valor de V0. Guarda el PC actual en la pila y aumenta el SP*/

	uint16_t opc = chip8_pnt->opcode;

	uint16_t* v = chip8_pnt->data_registers_v;
	
	uint16_t addr = (opc & 0x0FFF) + v[0];

	uint16_t* pc = &chip8_pnt->pc;

	uint8_t* sp = &chip8_pnt->sp;

	uint16_t* stack = chip8_pnt->stack;

	stack[*sp] = *pc;

	*sp += 1;

	*pc = addr;

}

void instr_CXNN(struct chip8* chip8_pnt){
	/*CXNN (RND): VX = n ´umero aleatorio (entre 0 y 255) AND NN.*/
	
	srand(time(NULL));
	int rnd = rand();

	uint16_t opc = chip8_pnt->opcode;
	
	uint8_t nn= opc & 0x00FF;
	
	uint8_t and = rnd & nn;

	uint8_t x = (opc & 0x0F00) >> 8;
	uint8_t* v = chip8_pnt->data_registers_v;

	v[x] = and;
}

void instr_DXYN(struct chip8* chip8_pnt); //24 -
void instr_EX9E(struct chip8* chip8_pnt); //25 -
void instr_EXA1(struct chip8* chip8_pnt); //26 -
void instr_FX07(struct chip8* chip8_pnt) {
	/*FX07 (MOV): Vx = valor del delay time*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint8_t delay_timer = chip8_pnt->delay_timer;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	v[x] = delay_timer;

}

void instr_FX0A(struct chip8* chip8_pnt); //28 -
void instr_FX15(struct chip8* chip8_pnt) {
	/*FX15 (MOV): delay timer = Vx*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint8_t delay_timer = chip8_pnt->delay_timer;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	delay_timer = v[x];

}

void instr_FX18(struct chip8* chip8_pnt) {
	/*FX18 (MOV): sound timer = Vx */

	int16_t opc = chip8_pnt->opcode;

	uint8_t sound_timer = chip8_pnt->sound_timer;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	sound_timer = v[x];
}

void instr_FX1E(struct chip8* chip8_pnt) {
	/*FX1E (ADD): I = I + VX.*/

	uint16_t opc = chip8_pnt->opcode;
	
	uint16_t i = chip8_pnt->adress_register_i;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	i=i+v[x];
}


void instr_FX29(struct chip8* chip8_pnt) {
	/*FX29 (MOV): I = sprite addr[Vx]. Guarda en registro I la posici ´on del sprite
	hexadecimal correspondiente al valor de Vx. Los car´acteres (0-F) se representan con
	una fuente de 4x5*/

	uint16_t opc = chip8_pnt->opcode;

	uint16_t i = chip8_pnt->adress_register_i;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	i = v[x];
}
void instr_FX33(struct chip8* chip8_pnt) {
	/*FX33 (SD): Guarda el valor BCD (Binary-coded decimal) de VX en las
	direcciones I (centenas), I+1 (decenas), I+2 (unidades)*/
	
	uint16_t opc = chip8_pnt->opcode;

	uint16_t i = chip8_pnt->adress_register_i;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	uint8_t* mem = chip8_pnt->memory;

	mem[i] = v[x] / 100;
	mem[i+1] = v[x] / 10 % 10;
	mem[i+2] = v[x] % 10;
}
void instr_FX55(struct chip8* chip8_pnt) {
	/*FX55 (SD): Guarda los registros V0 a VX en memoria desde la direcci ´on I. Tras
	la operaci ´on, I pasa a valer I + X + 1.*/

	uint16_t opc = chip8_pnt->opcode;

	uint16_t i = chip8_pnt->adress_register_i;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	uint8_t* mem = chip8_pnt->memory;
	uint16_t count=i;

	for (int n=0x0; n<=x; n++){
		mem[count] = v[n];
		count += 1;
	}

	i= x + 1;
}
void instr_FX65(struct chip8* chip8_pnt) {
	/*X65 (LD): Rellena los registros V0 a VX con los valores de memoria desde la
	direcci ´on I. Tras la operaci ´on, I pasa a valer I + X + 1.*/
	uint16_t opc = chip8_pnt->opcode;

	uint16_t i = chip8_pnt->adress_register_i;

	uint8_t* v = chip8_pnt->data_registers_v;

	uint8_t x = (opc & 0x0F00) >> 8;

	uint8_t* mem = chip8_pnt->memory;
	uint16_t count = i;

	for (int n = 0x0; n <= x; n++) {
		 v[n] = mem[count];
		count += 1;
	}

	i = x + 1;
}
