
%{
#include "variable.tab.h"
#include <string.h>

extern YYSTYPE yylval;
%}

%%
[a-zA-Z][a-zA-Z0-9]* { yylval.str = strdup(yytext); return IDENTIFIER; }

\n                      { return '\n'; }

[ \t]+                  { /* This comment is OK because it's inside an action block */ }

.                       { return INVALID_TOKEN; }
%%

int yywrap() {
    return 1;
}