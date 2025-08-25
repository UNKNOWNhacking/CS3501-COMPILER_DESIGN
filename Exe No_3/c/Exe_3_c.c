#include <stdio.h>
#include <string.h>
#include <ctype.h>

int isValidForLoop(char *str) {
    int openPar = 0, closePar = 0, semicolons = 0;
    if (strncmp(str, "for", 3) != 0) return 0;
    for (int i = 3; str[i]; i++) {
        if (str[i] == '(') openPar++;
        else if (str[i] == ')') closePar++;
        else if (str[i] == ';') semicolons++;
    }
    return (openPar == 1 && closePar == 1 && semicolons == 2);
}

int isValidWhileLoop(char *str) {
    int openPar=0, closePar=0;
    if (strncmp(str, "while", 5) != 0) return 0;
    for (int i = 5; str[i]; i++) {
        if (str[i] == '(') openPar++;
        else if (str[i] == ')') closePar++;
    }
    return (openPar == 1 && closePar == 1);
}

int isValidIfElse(char *str) {
    // Checking if it starts with 'if'
    if (strncmp(str, "if", 2) != 0) return 0;
    // Check for parentheses balance after if and optional else
    int openPar = 0, closePar = 0;
    int i = 2;
    while (isspace(str[i])) i++;
    if (str[i] != '(') return 0;
    for (; str[i]; i++) {
        if (str[i] == '(') openPar++;
        else if (str[i] == ')') closePar++;
        if (openPar && openPar == closePar) break;
    }
    // If balanced parentheses found, optionally check for else keyword later
    // This simple check just ensures valid if statement header.
    return (openPar == closePar && openPar > 0);
}

int isValidSwitchCase(char *str) {
    int openPar = 0, closePar = 0;
    if (strncmp(str, "switch", 6) != 0) return 0;
    for (int i=6; str[i]; i++) {
        if (str[i] == '(') openPar++;
        else if (str[i] == ')') closePar++;
    }
    return (openPar == 1 && closePar == 1);
}

int main() {
    char *testStrings[] = {
        "for(i=0; i<10; i++)",
        "while(x>0)",
        "if(x==y)",
        "if(x==y) else",
        "switch(choice)",
        "for i=0; i<10; i++",
        "while x>0",
        "if x==y",
        "switch choice"
    };

    for (int i = 0; i < 9; i++) {
        printf("Checking: %s\n", testStrings[i]);
        if (isValidForLoop(testStrings[i]))
            printf("Valid for loop syntax\n");
        else if (isValidWhileLoop(testStrings[i]))
            printf("Valid while loop syntax\n");
        else if (isValidIfElse(testStrings[i]))
            printf("Valid if-else syntax\n");
        else if (isValidSwitchCase(testStrings[i]))
            printf("Valid switch-case syntax\n");
        else
            printf("Invalid syntax\n");
        printf("\n");
    }

    return 0;
}
