/* arith.l */
%{
#include "arith.tab.h"
#include <stdlib.h>
void yyerror(const char*);
%}

%%
[0-9]+      { return NUMBER; } /* Return NUMBER token for a sequence of digits */
[+\-*/()]   { return *yytext; } /* Return the operator/parenthesis character itself */
\n          { return '\n'; } /* Return newline character */
[ \t]+      { /* Ignore whitespace (space, tab) */ }
.           { yyerror("Invalid character"); } /* Handle any other character as an error */
%%

/* This function is required by the lexer */
int yywrap(void) {
    return 1;
}