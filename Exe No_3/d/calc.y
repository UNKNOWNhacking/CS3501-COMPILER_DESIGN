%{
#include <stdio.h>
int yylex(void);
void yyerror(const char *s);
%}

%token NUMBER

%left '+' '-'
%left '*' '/' '%'

%%
calculation:
    expr '\n'         { printf("Result = %d\n", $1); }
    ;

expr:
    expr '+' expr     { $$ = $1 + $3; }
  | expr '-' expr     { $$ = $1 - $3; }
  | expr '*' expr     { $$ = $1 * $3; }
  | expr '/' expr     { $$ = $1 / $3; }
  | expr '%' expr     { $$ = $1 % $3; }
  | '(' expr ')'      { $$ = $2; }
  | NUMBER            { $$ = $1; }
  ;
  
%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main(void) {
    printf("Enter arithmetic expressions (Ctrl+Z then Enter to exit):\n");
    yyparse();
    return 0;
    
}
