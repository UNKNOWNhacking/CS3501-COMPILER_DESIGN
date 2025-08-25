%{
#include <stdio.h>
#include <stdlib.h>

void yyerror(const char *s);
int yylex(void);

/* Type codes */
#define TYPE_INT 1
#define TYPE_FLOAT 2

%}

%union {
    int ival;
    float fval;
    int type;  /* To hold the data type info */
}

%token <ival> INT
%token <fval> FLOAT
%token INT_TYPE FLOAT_TYPE

%type <type> expr type_expr

%left '+' '-'
%left '*' '/' '%'

%%

program:
    | program stmt '\n'
    ;

stmt:
    type_expr expr {
        /* Check if types match */
        if ($1 != $2) {
            printf("Type Error: Mismatched types\n");
        } else {
            if ($1 == TYPE_INT)
                printf("Integer expression accepted\n");
            else if ($1 == TYPE_FLOAT)
                printf("Float expression accepted\n");
        }
    }
    ;

type_expr:
      INT_TYPE           { $$ = TYPE_INT; }
    | FLOAT_TYPE         { $$ = TYPE_FLOAT; }
    ;

expr:
      expr '+' expr      { 
                            if ($1 == $3) $$ = $1; 
                            else { 
                                printf("Type Error: Cannot add different types\n");
                                $$ = 0; 
                            }
                         }
    | expr '-' expr      { 
                            if ($1 == $3) $$ = $1; 
                            else { 
                                printf("Type Error: Cannot subtract different types\n");
                                $$ = 0; 
                            }
                         }
    | expr '*' expr      { 
                            if ($1 == $3) $$ = $1; 
                            else { 
                                printf("Type Error: Cannot multiply different types\n");
                                $$ = 0; 
                            }
                         }
    | expr '/' expr      { 
                            if ($1 == $3) $$ = $1; 
                            else { 
                                printf("Type Error: Cannot divide different types\n");
                                $$ = 0; 
                            }
                         }
    | '(' expr ')'       { $$ = $2; }
    | INT                { $$ = TYPE_INT; }
    | FLOAT              { $$ = TYPE_FLOAT; }
    ;
%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main(void) {
    printf("Enter statements like: int 5+3\n");
    printf("Or: float 2.5 + 3.5\n");
    printf("(Ctrl+Z then Enter to exit)\n");
    yyparse();
    return 0;
}
