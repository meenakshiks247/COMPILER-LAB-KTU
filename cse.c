#include <stdio.h>
#include <string.h>

#define MAX_INSTR 100

typedef struct {
    char operator;
    char op1[10];
    char op2[10];
    char result[10];
} Instruction;

int is_same_expr(Instruction *a, Instruction *b) {
    if (a->operator != b->operator) return 0;

    if (a->operator == '+' || a->operator == '*') {
        return ((strcmp(a->op1, b->op1) == 0 && strcmp(a->op2, b->op2) == 0) ||
                (strcmp(a->op1, b->op2) == 0 && strcmp(a->op2, b->op1) == 0));
    } else {
        return (strcmp(a->op1, b->op1) == 0 && strcmp(a->op2, b->op2) == 0);
    }
}

// Check if any operand is redefined between instructions i and j
int is_redefined_between(Instruction instr[], int i, int j) {
    for (int k = i + 1; k < j; k++) {
        // Assignment (=) redefines op1
        if (instr[k].operator == '=') {
            if (strcmp(instr[k].op1, instr[i].op1) == 0 ||
                strcmp(instr[k].op1, instr[i].op2) == 0) {
                return 1; // Operand modified
            }
        }
    }
    return 0;
}

void common_subexpression_elimination(Instruction instr[], int n) {
    for (int i = 0; i < n; i++) {
        if (instr[i].operator == 0) continue; // Skip eliminated

        for (int j = i + 1; j < n; j++) {
            if (instr[j].operator == 0) continue;

            if (is_same_expr(&instr[i], &instr[j]) &&
                !is_redefined_between(instr, i, j)) {
                
                char old_result[10];
                strcpy(old_result, instr[j].result);

                for (int k = j; k < n; k++) {
                    if (strcmp(instr[k].op1, old_result) == 0) {
                        strcpy(instr[k].op1, instr[i].result);
                    }
                    if (strcmp(instr[k].op2, old_result) == 0) {
                        strcpy(instr[k].op2, instr[i].result);
                    }
                }

                instr[j].operator = 0; // Mark eliminated
            }
        }
    }
}

void print_instructions(Instruction instr[], int n) {
    for (int i = 0; i < n; i++) {
        if (instr[i].operator != 0) {
            printf("%c, %s, %s, %s\n",
                   instr[i].operator, instr[i].op1, instr[i].op2, instr[i].result);
        }
    }
}

int main() {
    int n;
    Instruction instr[MAX_INSTR];

    printf("Enter number of instructions: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Instruction %d: ", i + 1);
        scanf(" %c %s %s %s", &instr[i].operator, instr[i].op1, instr[i].op2, instr[i].result);
    }

    common_subexpression_elimination(instr, n);

    printf("\nAfter common subexpression elimination:\n");
    print_instructions(instr, n);

    return 0;
}
