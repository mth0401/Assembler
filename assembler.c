#include <stdio.h>
#include <string.h>
#include "bit.h"
#include "word16.h"


int main(int argc, char **argv) {
	printf("Input the name of the .txt file (with the extension): ");
	char storedUserInput[1000];
	char *userInputFile = fgets(storedUserInput, 1000, stdin);

	if(strlen(userInputFile) > 0) {
		userInputFile[strlen(userInputFile)-1] = '\0';
	}
	//need to fix extension
	char storedOutputFile[1000];
	strncpy(storedOutputFile, userInputFile, 1000);
	char *outputFileExtension = ".out";
	char *outputFile = strcat(storedOutputFile, outputFileExtension);

	FILE *inFile = fopen(userInputFile, "r");
        FILE *outFile = fopen(outputFile, "w");

        if(inFile == NULL) {
                perror("Cannot open input file\n");
                return 1;
        }
	if(outFile == NULL) {
                printf("Cannot open output file\n");
                return 1;
        }

        char s[1000];

        while(fgets(s, 1000, inFile) != NULL) {
                fputs(s, outFile);
        }

        fclose(inFile);
        fclose(outFile);

	return 0;
}
