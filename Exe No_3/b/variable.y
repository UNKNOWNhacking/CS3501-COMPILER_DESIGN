/* variable.y: YACC parser to validate an identifier */
%{
#include <stdio.h>
#include <stdlib.h>

void yyerror(const char *s);
int yylex(void);
%}

/* Define the data type for tokens that carry a string value */
%union {
    char *str;
}

/* Declare the tokens from the Lexer, specifying IDENTIFIER holds a string */
%token <str> IDENTIFIER
%token INVALID_TOKEN

%%
/* Grammar Rules */
program:
      /* A program can be empty or have one or more lines */
      | program line
    ;

line:
      /* A valid line is an IDENTIFIER followed by a newline */
      IDENTIFIER '\n'    { printf("✔️ Valid Variable: %s\n", $1); free($1); }

    /* A line with an invalid token */
    | INVALID_TOKEN '\n' { printf("❌ Invalid Input.\n"); }

    /* A line can also be empty (just a newline) */
    | '\n'               { /* Ignore empty lines */ }
    ;
%%

/* C Code Section */
int main(void) {
    printf("Enter variable names (Ctrl+Z then Enter to exit on Windows).\n");
    yyparse();
    return 0;
}

void yyerror(const char *s) {
    /* This can be empty to suppress the default "syntax error" message,
       as we handle errors explicitly in the grammar. */
}