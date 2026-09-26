#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "bit.h"
#include "word16.h"

int getOpcode(char *word1) {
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

bit isImmediate(char *word, int size) {
	int i;
	if(word[0] == '-') {
		i = 1;
	}
	else {
		i = 0;
	}
	for(i; i < strlen(word); i++) {
		if(!isdigit(word[i])) {
			return false;
                }
	}
	int number = atoi(word);
        if((number < -16 || number > 15) && size == 5) {
                return false;
        }
        if(number < -1024 || number > 1023) {
                return false;
        }
	return true;
}

word16 setImmediateBits(char *word, int size) {
	word16 immediateBits = createword16();

	int number = atoi(word);
	if(number < 0) {
		number = abs(number);
		for(int i = size - 1; i >= 0; i--) {
			bit bitValue = not(number % 2);
			number = number / 2;
			setNbit16(i, bitValue, immediateBits);
		}

		bit carry = 1;
		for(int i = size - 1; i >= 0; i--) {
			bit currentValue = getNbit16(i, immediateBits);
    			if(carry == 1) {
        			if(currentValue == 1) {
            				setNbit16(i, 0, immediateBits);
        			}
        			else {
            				setNbit16(i, 1, immediateBits);
            				carry = 0;
        			}
    			}
		}
	}
	else {
		for(int i = size - 1; i >= 0; i--) {
                        bit bitValue = number % 2;
                        number = number / 2;
                        setNbit16(i, bitValue, immediateBits);
                }
	}
	return immediateBits;
}

bit isRegister(char *word) {
	if(word[0] == 'r') {
		if(strlen(word) == 1) {
			return false;
		}
		for(int i = 1; i < strlen(word); i++) {
			if(!isdigit(word[i])) {
				return false;
			}
		}
		word = word + 1;
		int number = atoi(word);
		if(number >= 0 && number < 32) {
                	return true;
        	}
        	else {
                	return false;
        	}
	}
	else {
		return false;
	}
}

word16 setRegisterBits(char *word) {
        word16 registerBits = createword16();
	int number = atoi(word + 1);
	for(int i = 4; i >= 0; i--) {
		bit bitValue = number % 2;
                number = number / 2;
                setNbit16(i, bitValue, registerBits);
	}
	return registerBits;
}

int main(int argc, char **argv) {
	char *userInputFile = argv[1];
	FILE *inFile = fopen(userInputFile, "r");
	if(inFile == NULL) {
                perror("Cannot open input file");
                return 1;
        }

        char outputNoExtension[1000];
        strncpy(outputNoExtension, userInputFile, 1000);
        char *outputFile = strcat(outputNoExtension, ".out");

        FILE *outFile = fopen(outputFile, "w");

        char line[1000];
	while(fgets(line, 1000, inFile) != NULL) {
                word16 bitLine = create16();

                char *word1 = strtok(line, " \n");
		if(word1 != NULL) {
			int opcode = getOpcode(word1);
			if(opcode == -1) {
				printf("First word is not an applicable instruction\n");
				return 1;
			}
			word16 opCodeBits = setRegisterBits(word1);
			for(int i = 0; i < 5; i++) {
				setNbit16(i, opCodeBits[i], bitLine);
			}

			if(opcode == 0) {
				char *word2 = strtok(NULL, " \n");
				if(word2 != NULL) {
					printf("halt doesn't need operands\n");
					return 1;
				}
				for(int i = 0; i < 12; i++) {
					if(i == 11) {
						word2[i] == '\0';
					}
					else {
						word2[i] = 0;
					}
				}
				word16 word2Bits = setImmediateBits(word2, 11);
				for(int i = 5; i < 16; i++) {
                                	setNbit16(i, word2Bits[i], bitLine);
                        	}

			}
			else {
				char *word2 = strtok(NULL, " \n");
				if(word2 != NULL) {
					if(opcode > 7 && opcode < 18) {
						if(!isImmediate(word2, 11)) {
							printf("if opcode is Call/Return the first operand must be an 11 bit immediate!\n");
							return 1;
						}
						else {
							char *word3 = strtok(NULL, " \n");
							if(word3 != NULL) {
								printf("if opcode is Call/Return there cannot be a second operand\n");
								return 1;
							}
							else {
								word16 word2Bits = setImmediateBits(word2, 11);
								for(int i = 5; i < 16; i++) {
                                					setNbit16(i, word2[i], bitLine);
                        					}

							}
						}
					}
					else if(opcode == 19) {
						if(!isRegister(word2)) {
							printf("if opcode is 2R only the operands must be registers!\n");
							return 1;
						}
						else {
							char *word3 = strtok(NULL, " \n");
							if(word3 != NULL) {
								if(!isRegister(word3)) {
									printf("if opcode is 2R only the operands must be registers!\n");
	                                                		return 1;
								}
								else {
									word16 word2Bits = setRegisterBits(word2);
									word16 word3Bits = setRegisterBits(word3);
									for(int i = 5; i < 10; i++) {
                                						setNbit16(i, word2Bits[i], bitLine);
                        						}
									for(int i = 10; i < 16; i++) {
                                						setNbit16(i, word3Bits[i], bitLine);
                        						}


								}
							}
							else {
								printf("Missing operand(s)\n");
							}
						}
					}
					else {
						if(isRegister(word2)) {
							setNbit16(5, 0, bitLine);
							word16 word2Bits = setRegisterBits(word2);
							for(int i = 6; i < 11; i++) {
                                				setNbit16(i, word2Bits[i], bitLine);
                        				}
							for(int i = 11; i < 16; i++) {
                                				setNbit16(i, word3[i], bitLine);
                        				}



							char *word3 = strtok(NULL, " \n");
							if(word3 != NULL) {
								if(isRegister(word3)) {
									word16 word3Bits = setRegisterBits(word3);
									for(int i = 11; i < 16; i++) {
                                						setNbit16(i, word3Bits[i], bitLine);
                        						}

								}
								else {
									printf("Third word is not a register!\n");
									return 1;
								}
							}
							else {
								printf("Missing operand(s)!\n");
								return 1;
							}
						}
						else if(isImmediate(word2, 5)) {
	 						setNbit16(5, 1, bitLine);
							word16 word2Bits = setImmediateBits(word2, 5);
							for(int i = 6; i < 11; i++) {
                                				setNbit16(i, word2Bits[i], bitLine);
                        				}

							char *word3 = strtok(NULL, " \n");
	                                        	if(word3 != NULL) {
	                                                	if(isRegister(word3)) {
	                                                        	word16 word3Bits = setRegisterBits(word3);
									for(int i = 11; i < 16; i++) {
                                						setNbit16(i, word3Bits[i], bitLine);
                        						}

	                                                	}
	                                                	else {
	                                                        	printf("Third word is not a register!\n");
	                                                        	return 1;
	                                        		}
							}
	                                        	else {
	                                                	printf("Missing operand(s)!\n");
								return 1;
	                                        	}
						}
						else if(isImmediate(word2, 11)) {
							word16 word2Bits = setImmediateBits(word2, 11);
							for(int i = 5; i < 16; i++) {
				                                setNbit16(i, word2Bits[i], bitLine);
                        				}


							char *word3 = strtok(NULL, " \n");
							if(word3 != NULL) {
								if(isRegister(word3)) {
									printf("Cannot have third operand when immediate is 11 bits!\n");
									return 1;
								}
								else {
									printf("Cannot have third operand when immediate is 11 bits!\n");
									return 1;
								}
							}
						}
						else {
							printf("Missing operand(s)!\n");
							return 1;
						}
					}
				}
				else {
					printf("Missing operand(s)!\n");
					return 1;
				}
			}
		}
		else {
			printf("Missing operand(s)!\n")
			return 1;
		}

	}

        fclose(inFile);
        fclose(outFile);
	return 0;
}
