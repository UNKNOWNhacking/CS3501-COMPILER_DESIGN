%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
void yyerror(const char *);
int tempNum = 0;

int newTemp() {
    return ++tempNum;
}
%}

%union {
    int ival;
}

%token <ival> NUMBER
%type <ival> expr

%left '+' '-'
%left '*' '/' '%'

%%

calculation:
    expr '\n' { tempNum = 0; printf("\n"); }
    ;

expr:
    expr '+' expr {
        int t = newTemp();
        printf("t%d = t%d + t%d\n", t, $1, $3);
        $$ = t;
    }
  | expr '-' expr {
        int t = newTemp();
        printf("t%d = t%d - t%d\n", t, $1, $3);
        $$ = t;
    }
  | expr '*' expr {
        int t = newTemp();
        printf("t%d = t%d * t%d\n", t, $1, $3);
        $$ = t;
    }
  | expr '/' expr {
        int t = newTemp();
        printf("t%d = t%d / t%d\n", t, $1, $3);
        $$ = t;
    }
  | '(' expr ')' { $$ = $2; }
  | NUMBER {
        int t = newTemp();
        printf("t%d = %d\n", t, $1);
        $$ = t;
    }
  ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main(void) {
    printf("Enter expressions (Ctrl+Z then Enter to exit):\n");
    return yyparse();
}
