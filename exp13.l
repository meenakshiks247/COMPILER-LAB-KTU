%{
#include <stdio.h>
#include <stdlib.h>

int COMMENT = 0;
int line_no = 1;   // Track current line number
%}

identifier [a-zA-Z_][a-zA-Z0-9_]*
keyword (int|float|char|double|while|for|struct|typedef|do|if|break|continue|void|switch|return|else|goto)

%%

\n                                { line_no++; } 

"#".*                             {}

{keyword}                         { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "KEYWORD"); }

"/*"                              { COMMENT = 1; }

"*/"                              { COMMENT = 0; }

{identifier}"("                   { /*ignore */ }

"{"                               { /*ignore*/ }

"}"                               { /*ignore*/ }

{identifier}(\[[0-9]*\])?         { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "IDENTIFIER"); }

\"([^"])*\"                       {}

[0-9]+                            { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "DIGIT"); }

"="                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "ASSIGNMENT OPERATOR"); }

"+"                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "ARITHMETIC OPERATOR (ADD)"); }

"-"                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "ARITHMETIC OPERATOR (SUB)"); }

"*"                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "ARITHMETIC OPERATOR (MUL)"); }

"/"                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "ARITHMETIC OPERATOR (DIV)"); }

"%"                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "ARITHMETIC OPERATOR (MOD)"); }

"<="                              { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "RELATIONAL OPERATOR (LE)"); }

">="                              { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "RELATIONAL OPERATOR (GE)"); }

"=="                              { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "RELATIONAL OPERATOR (EQ)"); }

"<"                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "RELATIONAL OPERATOR (LT)"); }

">"                               { if (!COMMENT) printf("%s \t%d \t%s\n", yytext, line_no, "RELATIONAL OPERATOR (GT)"); }

[();:]                            { /* Ignore */ }

.                                 { /* Ignore other characters */ }

%%

int yywrap() {
    return 1;
}

int main() {
    FILE *file = fopen("code.c", "r");
    if (!file) {
        printf("Could not open the file\n");
        exit(1);
    }

    printf("%s \t%s \t%s\n", "Lexeme", "Line no", "Token");   // Header line

    yyin = file;
    yylex();

    printf("\n");
    fclose(file);
    return 0;
}



