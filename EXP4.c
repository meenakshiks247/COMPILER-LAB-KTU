#include <stdio.h>
#include <string.h>
#include <ctype.h>

char prod[10][10], first[10], follow[10];
int n;

void findFirst(char c);
void findFollow(char c);
void addToSet(char *arr, char c);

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

// Add unique element to a set (string)
void addToSet(char *arr, char c) {
    if (!strchr(arr, c)) {
        int len = strlen(arr);
        arr[len] = c;
        arr[len + 1] = '\0';
    }
}

// Find FIRST set
void findFirst(char c) {
    for (int i = 0; i < n; i++) {
        if (prod[i][0] == c) {
            char next = prod[i][2];
            if (!isupper(next)) // terminal
                addToSet(first, next);
            else if (next == '#') // epsilon
                addToSet(first, '#');
            else
                findFirst(next); // non-terminal
        }
    }
}

// Find FOLLOW set
void findFollow(char c) {
    if (prod[0][0] == c)
        addToSet(follow, '$'); // start symbol

    for (int i = 0; i < n; i++) {
        for (int j = 2; j < strlen(prod[i]); j++) {
            if (prod[i][j] == c) {
                if (prod[i][j + 1] != '\0')
                    addToSet(follow, prod[i][j + 1]);
                else if (prod[i][0] != c)
                    findFollow(prod[i][0]);
            }
        }
    }
}
