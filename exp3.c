#include <stdio.h>
#include <string.h>
#include <ctype.h>

char input[100];
char output[100];
int i, err, k;
int errType;  // 0 = no error, 1 = missing ), 2 = invalid token

void E();
void F();
void T();
void EPrime();
void TPrime();

void E() {
    T();
    EPrime();
}

void EPrime() {
    if (input[i] == '+' || input[i] == '-') {
        output[k++] = input[i];
        i++;
        T();
        EPrime();
    }
}

void T() {
    F();
    TPrime();
}

void TPrime() {
    if (input[i] == '*' || input[i] == '/') {
        output[k++] = input[i];
        i++;
        F();
        TPrime();
    }
}

void F() {
    if (isalnum(input[i])) {
        output[k++] = 'i';
        i++;
    } else if (input[i] == '(') {
        i++;
        E();
        if (input[i] == ')') {
            i++;
        } else {
            err = 1;
            errType = 1;  // missing )
        }
    } else {
        err = 1;
        errType = 2;  // invalid token
    }
}

int main() {
    i = 0;
    err = 0;
    errType = 0;
    k = 0;
    
    printf("Enter the expression:\n");
    scanf("%s", input);

    E();

    if (strlen(input) == i && err == 0) {
         // Null terminate output string
        printf("Expression accepted  %s\n", output);
    } else {
       
        printf("Expression not accepted\n");
    }
    return 0;
}