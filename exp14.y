%{
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int yylex(void);
void yyerror(const char *s);
int keep_running = 1;  /* flag to control loop */
%}

%union {
    double dval;
}

%token <dval> NUMBER
%left '+' '-'
%left '*' '/'
%right '^'
%right UMINUS

%type <dval> expr

%%

input:
      /* empty */
    | input line
    ;

line:
      '\n'
    | expr '\n' {
        printf("Result = %g\n", $1);

        /* Ask if user wants to continue */
        char choice;
        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y' && choice != 'Y') {
            keep_running = 0;
            exit(0);
        }
      }
    ;

expr:
      NUMBER           { $$ = $1; }
    | expr '+' expr    { $$ = $1 + $3; }
    | expr '-' expr    { $$ = $1 - $3; }
    | expr '*' expr    { $$ = $1 * $3; }
    | expr '/' expr    { 
                          if ($3 == 0) { 
                              printf("Error: Division by zero!\n"); 
                              $$ = 0; 
                          } else $$ = $1 / $3; 
                        }
    | expr '^' expr    { $$ = pow($1, $3); }
    | '(' expr ')'     { $$ = $2; }
    | '-' expr %prec UMINUS { $$ = -$2; }
    ;

%%

void yyerror(const char *s) {
    printf("Error: %s\n", s);
}

int main() {
    printf("Calculator with Continue Option\n");
    printf("Enter expressions, press Enter to evaluate.\n");

    while (keep_running) {
        yyparse();
    }

    return 0;
}


