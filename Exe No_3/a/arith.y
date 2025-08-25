/* arith.y */
%{
#include <stdio.h>
int yylex(void);
void yyerror(const char *s);
%}

/* Declare tokens for numbers */
%token NUMBER

/* Define operator precedence and associativity */
%left '+' '-'
%left '*' '/'

%%
/* Grammar Rules Section */

program:
      /* A program can be empty or have multiple lines */
      program line
    | /* empty */
    ;

line:
      '\n'
    | expr '\n' { printf("=> Valid Expression ✅\n"); }
    ;

expr:
      term
    | expr '+' term
    | expr '-' term
    ;

term:
      factor
    | term '*' factor
    | term '/' factor
    ;

factor:
      NUMBER
    | '(' expr ')'
    ;

%%
/* Auxiliary Functions Section */

// The main function starts the parsing.
int main(void) {
    printf("Enter an arithmetic expression (Ctrl+D to exit):\n");
    yyparse();
    return 0;
}

// This function is called by yyparse() on a syntax error.
void yyerror(const char *s) {
    fprintf(stderr, "=> Invalid Expression ❌\n");
}