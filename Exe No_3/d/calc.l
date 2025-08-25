%{
#include "calc.tab.h"
#include <stdlib.h>
%}

%%
[0-9]+      { yylval = atoi(yytext); return NUMBER; }
[ \t]       ;            /* ignore whitespace */
\n          return '\n'; /* return newline to parser */
.           return yytext[0]; /* return any other character */
%%

int yywrap(void) { return 1; }
