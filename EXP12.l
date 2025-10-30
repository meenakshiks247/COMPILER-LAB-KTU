%{
#include <stdio.h>

int char_count = 0;
int word_count = 0;
int line_count = 0;

extern FILE *yyin;
%}

%%
[a-zA-Z0-9]+   { 
                  word_count++; 
                  char_count += yyleng; 
               }
[ \t]+         { 
                  //ignore whitespace 
               }
\n             {
                  line_count++; 
               }
.              { 
                  char_count++; 
               }
%%

int yywrap(void){}

int main() {
    FILE *file = fopen("in.txt", "r");
    if (!file) {
        perror("fopen");
        return 1;
    }
    yyin = file;
    yylex();
    printf("Lines: %d Words: %d Characters: %d\n", line_count, word_count, char_count);
    fclose(file);
    return 0;
}
