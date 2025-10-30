#include <stdio.h>
#include <string.h>
#include <ctype.h>

char prod[10][10], first[10], follow[10];
int n;

void findFirst(char c);
void findFollow(char c);

int main() {
    int i;
    char ch;

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (like E=E+T or T=a):\n");
    for (i = 0; i < n; i++)
        scanf("%s", prod[i]);

    for (i = 0; i < n; i++) {
        char c = prod[i][0];
        first[0] = '\0';
        follow[0] = '\0';
        findFirst(c);
        findFollow(c);
        printf("\nFIRST(%c) = { %s }", c, first);
        printf("\nFOLLOW(%c) = { %s }\n", c, follow);
    }

    return 0;
}

// Find FIRST set
void findFirst(char c) {
    for (int i = 0; i < n; i++) {
        if (prod[i][0] == c) {
            char next = prod[i][2];
            if (!isupper(next)) { // terminal
                if (!strchr(first, next))
                    strncat(first, &next, 1);
            } 
            else if (next == '#') { // epsilon
                if (!strchr(first, '#'))
                    strncat(first, "#", 1);
            } 
            else {
                findFirst(next); // non-terminal
            }
        }
    }
}

// Find FOLLOW set
void findFollow(char c) {
    if (prod[0][0] == c) { // start symbol
        if (!strchr(follow, '$'))
            strncat(follow, "$", 1);
    }

    for (int i = 0; i < n; i++) {
        for (int j = 2; j < strlen(prod[i]); j++) {
            if (prod[i][j] == c) {
                if (prod[i][j + 1] != '\0') {
                    char next = prod[i][j + 1];
                    if (!strchr(follow, next))
                        strncat(follow, &next, 1);
                } 
                else if (prod[i][0] != c) {
                    findFollow(prod[i][0]);
                }
            }
        }
    }
}
