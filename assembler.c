#include <stdio.h>
#include <string.h>
#include "bit.h"
#include "word16.h"

bit *getOpcode(char *word1) {
	if(strcmp(word1, "halt") == 0) {
		return 0;
	}
	else if(strcmp(word1, "add") == 0) {
		return 1;
	}
	else if(strcmp(word1, "and") == 0) {
                return 2;
	}
	else if(strcmp(word1, "multiply") == 0) {
                return 3;
	}
	else if(strcmp(word1, "leftShift") == 0) {
                return 4;
	}
	else if(strcmp(word1, "subtract") == 0) {
                return 5;
	}
	else if(strcmp(word1, "or") == 0) {
                return 6;
	}
	else if(strcmp(word1, "rightShift") == 0) {
                return 7;
	}
	else if(strcmp(word1, "syscall") == 0) {
                return 8;
	}
	else if(strcmp(word1, "call") == 0) {
                return 9;
	}
	else if(strcmp(word1, "return") == 0) {
                return 10;
	}
	else if(strcmp(word1, "compare") == 0) {
                return 11;
	}
        else if(strcmp(word1, "ble") == 0) {
                return 12;
	}
        else if(strcmp(word1, "blt") == 0) {
                return 13;
	}
        else if(strcmp(word1, "bge") == 0) {
                return 14;
	}
        else if(strcmp(word1, "bgt") == 0) {
                return 15;
	}
        else if(strcmp(word1, "beq") == 0) {
                return 16;
	}
        else if(strcmp(word1, "bne") == 0) {
                return 17;
	}
        else if(strcmp(word1, "load") == 0) {
                return 18;
	}
        else if(strcmp(word1, "store") == 0) {
                return 19;
	}
        else if(strcmp(word1, "copy") == 0) {
                return 20;
	}
	else {
		return -1;
	}
}

bit *setImmediate5Bits(int number) {
	if(number < 0){
		bit 16slot = 1;
	}
	else {
		bit 16slot = 0;
	}
        bit 8slot = (opcode % 16) / 8;
        bit 4slot = (opcode % 8) / 4;
        bit 2slot = (opcode % 4) / 2;
        bit 1slot = (opcode % 2) / 1;

        bit *5Bits = (bit *)malloc(5 * sizeof(bit));
        5Bits[0] = 16slot;
        5Bits[1] = 8slot;
        5Bits[2] = 4slot;
        5Bits[3] = 2slot;
        5Bits[4] = 1slot;

	return 5Bits;
}

bit *setRegister5bits(bit *word) {
        bit 16slot = opcode / 16;
        bit 8slot = (opcode % 16) / 8;
        bit 4slot = (opcode % 8) / 4;
        bit 2slot = (opcode % 4) / 2;
        bit 1slot = (opcode % 2) / 1;

        bit *5Bits = (bit *)malloc(5 * sizeof(bit));
        5Bits[0] = 16slot;
        5Bits[1] = 8slot;
        5Bits[2] = 4slot;
        5Bits[3] = 2slot;
        5Bits[4] = 1slot;

	return 5Bits;
}

int main(int argc, char **argv) {
	char *userInputFile = argv[1];
	FILE *inFile = fopen(userInputFile, "r");
	if(inFile == NULL) {
                perror("Cannot open input file\n");
                return 1;
        }

        char outputNoExtension[1000];
        strncpy(outputNoExtension, userInputFile, 1000);
        char *outputFile = strcat(storedOutputFile, ".out");

        FILE *outFile = fopen(outputFile, "w");

        char line[1000];
	while(fgets(line, 1000, inFile) != NULL) {
                word16 bitLine = create16();

                char *word1 = strtok(line, " \n");
		if(word1 != NULL) {
			int opcode = getOpcode(word1);
			if(opcode == -1) {
				printf("First word is not an applicable opcode\n");
				return 1;
			}

			char *word2 = strtok(NULL, " \n");
			if(word2 != NULL) {
				if(word2[0] == 'r') {
					bitLine[5] = 0;
					bit *word2Bits = setRegister5Bits(word2);

					char *word3 = strtok(NULL, " \n");
					if(word3 != NULL) {
						if(word3[0] == 'r') {
							bit *word3Bits = setRegister5Bits(word3);
						}
						else {
							printf("Third word is not a register!\n");
							return 1;
					}
					else {
						printf("Third word is not a register!\n");
						return 1;
					}
				}
				else if(word2[0] == '-') {
					bitLine[5] = 1;
				}
				else if(word2[0] > 0 && word2[0] <= 9) {
					bitLine[5] = 1;
				}
			}
		}
		else {

		}
	}

        fclose(inFile);
        fclose(outFile);
	return 0;
}
