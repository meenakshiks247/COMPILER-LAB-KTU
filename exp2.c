#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Stack and input
char stack[50];
char input[50];
int top = 0, i = 0;

// Precedence table for +, -, *, /, i (id), (, ), $
char prec[8][8] = {
    /*         +    -    *    /    i    (    )    $  */
    /* + */  {'>', '>', '<', '<', '<', '<', '>', '>'},
    /* - */  {'>', '>', '<', '<', '<', '<', '>', '>'},
    /* * */  {'>', '>', '>', '>', '<', '<', '>', '>'},
    /* / */  {'>', '>', '>', '>', '<', '<', '>', '>'},
    /* i */  {'>', '>', '>', '>', 'e', 'e', '>', '>'},
    /* ( */  {'<', '<', '<', '<', '<', '<', '>', 'e'},
    /* ) */  {'>', '>', '>', '>', 'e', 'e', '>', '>'},
    /* $ */  {'<', '<', '<', '<', '<', '<', '<', '>'}
};

// Grammar handles
char handles[][5] = {"E+E", "E-E", "E*E", "E/E", "(E)", "i"};
char lastHandle[10];

// Function to get precedence table index
int getIndex(char c) {
    switch (c) {
        case '+': return 0;
        case '-': return 1;
        case '*': return 2;
        case '/': return 3;
        case 'i': return 4;
        case '(': return 5;
        case ')': return 6;
        case '$': return 7;
        default: return -1;
    }
}

// Shift: move one symbol from input to stack
void shift() {
    stack[++top] = input[i++];
    stack[top + 1] = '\0';
}

// Try to reduce stack top using grammar handles
int reduce() {
    for (int h = 0; h < 6; h++) {
        int len = strlen(handles[h]);

        if (top + 1 >= len) {
            int match = 1;

            for (int k = 0; k < len; k++) {
                if (stack[top - len + 1 + k] != handles[h][k]) {
                    match = 0;
                    break;
                }
            }

            // If match found, replace with E
            if (match) {
                top = top - len + 1;
                stack[top] = 'E';
                stack[top + 1] = '\0';
                strcpy(lastHandle, handles[h]);
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    printf("Enter expression: ");
    scanf("%s", input);

    // Convert identifiers like 'a', 'b', 'x' → 'i'
    for (int k = 0; input[k] != '\0'; k++) {
        if (isalpha(input[k]) || isdigit(input[k]))
            input[k] = 'i';
    }

    strcat(input, "$");   // End marker
    strcpy(stack, "$");
    top = 0; // stack has only '$'

    printf("\nStack\tInput\tAction");

    while (1) {
        printf("\n%s\t%s\t", stack, input + i);

        char stackTop = stack[top];
        char nextInput = input[i];

        // Acceptance condition
        if (stackTop == 'E' && nextInput == '$' && stack[0] == '$' && stack[1] == 'E' && stack[2] == '\0') {
            printf("Accepted!");
            break;
        }

        int s = getIndex(stackTop);
        int in = getIndex(nextInput);

        // Invalid character or precedence entry
        if (s == -1 || in == -1) {
            printf("Error (invalid symbol)");
            break;
        }

        char relation = prec[s][in];

        if (relation == '<' || relation == 'e') {
            shift();
            printf("Shift");
        } 
        else if (relation == '>') {
            if (reduce())
                printf("Reduce by E→%s", lastHandle);
            else {
                printf("Error (no handle)");
                break;
            }
        } 
        else {
            printf("Error (no relation)");
            break;
        }
    }

    return 0;
}
