#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(){
    int transitions[100][20][100];
    int n,m,t;
    char symbols[10];
    printf("enter no of states");
    scanf("%d",&n);
    printf("enter no of input symbols");
    scanf("%d",&m);
    printf("enter input symbols");
    scanf("%s",symbols);
    for(int i=0;i<100;i++)
        for(int j=0;j<20;j++)
            for(int k=0;k<100;k++)
                transitions[i][j][k]=0;

    printf("enter no trans");
    scanf("%d",&t);
    printf("enter transitions in format: State + symbol -> State\nUse uppercase letters for states (A-Z) and 'e' for epsilon.\n");
    for(int i=0;i<t;i++){
        char from,arrow[3],symbol,to;

        scanf(" %c + %c %2s %c",&from,&symbol,arrow,&to);

        int fromindex=from-'A';
        int toindex=to-'A';
        
        if(symbol=='e'){
            printf("recorded epsilon transition: %c -> %c\n",from,to);
        }
        else{
            printf("recorded transition: %c + %c -> %c\n",from,symbol,to);
        }
        
    }}