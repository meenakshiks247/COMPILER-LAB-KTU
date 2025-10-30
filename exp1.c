#include <stdio.h>
#include <ctype.h>
#include <string.h>

char keywords[][10] = {"int", "float", "if", "else", "for", "while", "return"};
int keywordCount = 7;

// Function to check if a word is a keyword
int isKeyword(char *word) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int main() {
    FILE *fpIn, *fpOut;
    char ch, buffer[100];
    int i = 0;

    // Open input file
    fpIn = fopen("input.txt", "r");
    if (fpIn == NULL) {
        printf("Cannot open input file.\n");
        return 0;
    }

    // Open output file
    fpOut = fopen("output.txt", "w");
    if (fpOut == NULL) {
        printf("Cannot open output file.\n");
        fclose(fpIn);
        return 0;
    }

    fprintf(fpOut, "Lexeme\t\tToken\n");
    fprintf(fpOut, "--------------------------\n");

    while ((ch = fgetc(fpIn)) != EOF) {

        // 🧠 Detect string literals (anything inside double quotes "")
        if (ch == '"') {
            i = 0;
            buffer[i++] = ch; // store starting quote

            while ((ch = fgetc(fpIn)) != EOF && ch != '"') { // keep reading until closing quote
                buffer[i++] = ch;
            }

            buffer[i++] = '"'; // store closing quote
            buffer[i] = '\0';

            fprintf(fpOut, "%-15s\tstring literal\n", buffer);
        }

        // If alphabet or digit
        else if (isalnum(ch)) {
            buffer[i++] = ch;
        } 

        // When a space or newline ends a word
        else if ((ch == ' ' || ch == '\n' || ch == '\t') && i != 0) {
            buffer[i] = '\0';
            i = 0;

            if (isKeyword(buffer))
                fprintf(fpOut, "%-15s\tkeyword\n", buffer);
            else if (isdigit(buffer[0]))
                fprintf(fpOut, "%-15s\tnumber\n", buffer);
            else
                fprintf(fpOut, "%-15s\tidentifier\n", buffer);
        }

        // Single-character operators
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
                 ch == '=' || ch == '<' || ch == '>') {
            fprintf(fpOut, "%c\t\toperator\n", ch);
        }
    }

    printf("Lexical analysis completed. Results written to output.txt\n");

    fclose(fpIn);
    fclose(fpOut);
    return 0;
}
