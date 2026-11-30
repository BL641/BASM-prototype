
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "bstack.h"
#include "bvector.h"
#include "barray.h"

#define RAM_SIZE 65536
#define CODE_SIZE 1024
#define BASE_LEN 128

typedef enum {
	lodcn = 16,
	write = 17,
	readm = 18,
	bitor = 43,
	addop = 44,
	subop = 45,
	mulop = 46,
	divop = 47,
	print = 65
} opcode;

typedef struct {
	opcode op;
	int arg;
} Instruction;

bvector(inst, Instruction)
bstack(stk, int)
barray(ram, int)

Instruction* inst_malloc(opcode op, int arg) {
	Instruction* node = (Instruction*)malloc(sizeof(Instruction));
	if (node == NULL) {
		return NULL;
	}

	node->op = op;
	node->arg = arg;

	return node;
}

void inst_free(Instruction* self) {
	if (self == NULL) return;
	free(self);
}

vector* lexer(char* code_buff) {
	if (code_buff == NULL) return NULL;
	
	char* delims = ", \n\t\r";
	vector* inst = inst_init(BASE_LEN);
	if (inst == NULL) {
		return NULL;
	}

	opcode oper = 0;
	int arg = 0;

	char* token = strtok(code_buff, delims);
	while (token != NULL) {
		
		if (strcmp(token, "lodcn") == 0) {
			oper = lodcn;
		} else if (strcmp(token, "readm") == 0) {
			oper = readm;
		} else if (strcmp(token, "write") == 0) {
			oper = write;
		} else if (strcmp(token, "bitor") == 0) {
			oper = bitor;
		} else if (strcmp(token, "print") == 0) {
			oper = print;
		} else if (strcmp(token, "addop") == 0) {
			oper = addop;
		} else if (strcmp(token, "subop") == 0) {
			oper = subop;
		} else if (strcmp(token, "mulop") == 0) {
			oper = mulop;
		} else if (strcmp(token, "divop") == 0) {
			oper = divop;
		}

		token = strtok(NULL, delims);
		if (token == NULL) {
			vec_free(inst);
			return NULL;
		}
		
		arg = atoi(token);

		Instruction* some = inst_malloc(oper, arg);
		inst_push(inst, *some);
		inst_free(some);
		
		token = strtok(NULL, delims);
	}

	return inst;
}

int bvm(vector *inst) {
	if (inst == NULL) return 1;
	
	stack *stack = stk_init(BASE_LEN);
	if (stack == NULL) return 2;
	array *ramarr = ram_init(RAM_SIZE);
	ram_fill(ramarr, 0);

	int* block = NULL;
	int* data = NULL;
	for (Instruction *it = inst_beg(inst); it != inst_end(inst); it++){
		switch (it->op){
			case lodcn: {
				stk_push(stack, it->arg);
				break;
			}
			case write: {
				block = ram_gi(ramarr, it->arg);
				*block = *stk_top(stack);
				stk_pop(stack);
				break;
			}
			case readm: {
				block = ram_gi(ramarr, it->arg);
				stk_push(stack, *block);
				break;
			}		
			case bitor: {
				block = ram_gi(ramarr, it->arg);
				data = stk_top(stack);
				stk_pop(stack);
				stk_push(stack, (*block | *data));
				break;
			}
			case print: {
				printf("%d\n", ram_at(ramarr, it->arg));
				break;
			}
			case addop: {
				block = ram_gi(ramarr, it->arg);
				data = stk_top(stack);
				stk_pop(stack);
				*block += *data;
				break;
			}
			case subop: {
				block = ram_gi(ramarr, it->arg);
				data = stk_top(stack);
				stk_pop(stack);
				*block -= *data;
				break;
			}
			case mulop: {
				block = ram_gi(ramarr, it->arg);
				data = stk_top(stack);
				stk_pop(stack);
				*block *= *data;
				break;
			}
			case divop: {
				block = ram_gi(ramarr, it->arg);
				data = stk_top(stack);
				stk_pop(stack);
				*block /= *data;
				break;
			}
		}
	}
	stk_free(stack);
	ram_free(ramarr);
	return 0;
}


int main(int argc, char** argv) {
	if (argc < 2) {
		fprintf(stderr, "Where is file path?\n");
		return 1;
	}

	FILE* code = fopen(argv[1], "r");
	if (code == NULL) {
		fprintf(stderr, "Wrong path\n");
		return 2;
	}
	
	char code_buff[CODE_SIZE];
	size_t bytes = fread(code_buff, sizeof(char), sizeof(code_buff) - 1, code);
	*(code_buff + bytes) = '\0';
	
	vector* hv = lexer(code_buff);
	int res = bvm(hv);
	if (res != 0) fprintf(stderr, "bvm err\n");

	vec_free(hv);
	fclose(code);
}
