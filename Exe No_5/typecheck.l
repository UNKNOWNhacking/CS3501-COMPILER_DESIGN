%{
#include "typecheck.tab.h"
#include <stdlib.h>
%}

%%
[0-9]+"."[0-9]+  { yylval.fval = atof(yytext); return FLOAT; }
[0-9]+           { yylval.ival = atoi(yytext); return INT; }
"int"            { return INT_TYPE; }
"float"          { return FLOAT_TYPE; }
[ \t]            ;             /* ignore whitespace */
\n               return '\n';  /* newline */
.                return yytext[0]; /* other chars */
%%

int yywrap() { return 1; }
