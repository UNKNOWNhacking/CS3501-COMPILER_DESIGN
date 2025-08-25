%{
#include "tac_calc.tab.h"
%}

%%
[0-9]+ { yylval.ival = atoi(yytext); return NUMBER; }

[ \t]       ;            /* ignore whitespace */
\n          return '\n'; /* return newline */
.           return yytext[0]; /* return any other character */
%%

int yywrap(void) { return 1; }
