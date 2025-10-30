#include <stdio.h>

int main() {
    FILE *inFile, *outFile;
    char ch;

    // Open input file for reading
    inFile = fopen("input.txt", "r");
    if (inFile == NULL) {
        printf("Error: Cannot open input.txt\n");
        return 1;
    }

    // Open output file for writing
    outFile = fopen("out.txt", "w");
    if (outFile == NULL) {
        printf("Error: Cannot open output.txt\n");
        fclose(inFile);
        return 1;
    }

    // Read each character and write to output file
    while ((ch = fgetc(inFile)) != EOF) {
        fputc(ch, outFile);
    }
    fprintf(outFile, "Hello, this is a file write test!\n");
    fprintf(outFile, "This content is written using C file handling.\n");
    fprintf(outFile, "File writing successful!\n");

    printf("File copied successfully!\n");

    fclose(inFile);
    fclose(outFile);

    return 0;
}
