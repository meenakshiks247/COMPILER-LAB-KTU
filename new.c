#include <stdio.h> 
#include <string.h>
#include <stdlib.h>

#define MAX_STATES 26
#define MAX_SYMBOLS 10

int n;
int symbol_count;
char symbols[MAX_SYMBOLS];
int transitions[MAX_STATES][MAX_SYMBOLS+1][MAX_STATES];

void find_epsilon_closure(int state, int closure[], int n){
    if (closure[state]) return;
    closure[state] = 1;
    for (int i = 0; i < n; i++) {
        if (transitions[state][0][i]) {
            find_epsilon_closure(i, closure, n);
        }
    }
}

void print_epsilon_closures(){
    printf("\nEpsilon Closures Table:\n");
    printf("State | Epsilon Closure\n");
    printf("-----------------------\n");
    for (int i = 0; i < n; i++) {
        int closure[MAX_STATES] = {0};
        find_epsilon_closure(i, closure, n);
        printf("  %c   | {", 'A' + i);
        int first = 1;
        for (int j = 0; j < n; j++) {
            if (closure[j]) {
                if (!first) printf(", ");
                printf("%c", 'A' + j);
                first = 0;
            }
        }
        printf("}\n");
    }
}

int main() {
    printf("Enter the number of states (max 26): ");
    scanf("%d", &n);
    if (n > MAX_STATES) {
        printf("Max states allowed is 26.\n");
        return 1;
    }

    printf("Enter the number of input symbols (excluding epsilon): ");
    scanf("%d", &symbol_count);
    printf("Enter the input symbols (without spaces, e.g. abcd): ");
    scanf("%s", symbols);

    // Initialize transitions
    for (int i = 0; i < MAX_STATES; i++)
        for (int j = 0; j <= MAX_SYMBOLS; j++)
            for (int k = 0; k < MAX_STATES; k++)
                transitions[i][j][k] = 0;

    int t;
    printf("Enter the number of transitions: ");
    scanf("%d", &t);

    printf("Enter transitions in format: State + symbol -> State\n");
    printf("Use uppercase letters for states (A-Z) and 'e' for epsilon.\n");

    for (int i = 0; i < t; i++) {
        char from, arrow[3], symbol, to;
        scanf(" %c + %c %2s %c", &from, &symbol, arrow, &to);

        int from_index = from - 'A';
        int to_index = to - 'A';
        int sym_index = 0;

        if (symbol == 'e') {
            sym_index = 0;  // epsilon transition
        } else {
            // Inline version of symbol_to_index()
            int found = 0;
            for (int j = 0; j < symbol_count; j++) {
                if (symbols[j] == symbol) {
                    sym_index = j + 1; // same indexing as before
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("Invalid symbol %c. Try again.\n", symbol);
                i--;
                continue;
            }
        }

        transitions[from_index][sym_index][to_index] = 1;

        if (symbol == 'e')
            printf("Recorded epsilon transition: %c -> %c\n", from, to);
        else
            printf("Recorded transition: %c + %c -> %c\n", from, symbol, to);
    }

    print_epsilon_closures();

    return 0;
}
