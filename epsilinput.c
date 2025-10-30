    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>

    #define MAX_STATES 26
    #define MAX_SYMBOLS 10

    int n;
    int symbol_count;
    char symbols[MAX_SYMBOLS];
    int transitions[MAX_STATES][MAX_SYMBOLS+1][MAX_STATES];
    int t;
    int main(){
    printf("Enter the number of transitions: ");
    scanf("%d", &t);

    printf("Enter transitions in format: State + symbol -> State\n");
    printf("Use uppercase letters for states (A-Z) and 'e' for epsilon.\n");
    for (int i = 0; i < t; i++) {
        char from, arrow[3], symbol, to;
        scanf(" %c + %c %2s %c", &from, &symbol, arrow, &to);

        

        if (symbol == 'e')
            printf("Recorded epsilon transition: %c -> %c\n", from, to);
        else
            printf("Recorded transition: %c + %c -> %c\n", from, symbol, to);
    }

 

    return 0;
}