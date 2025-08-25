#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Constant Folding: evaluates simple binary arithmetic expressions
int constant_folding(const char *expr) {
    int result = 0;
    int val1 = 0, val2 = 0;
    char op = 0;

    // Handles only single operator expressions like "3+4"
    if (sscanf(expr, "%d%c%d", &val1, &op, &val2) == 3) {
        switch (op) {
            case '+': result = val1 + val2; break;
            case '-': result = val1 - val2; break;
            case '*': result = val1 * val2; break;
            case '/': 
                if (val2 != 0) result = val1 / val2;
                else return 0; // avoid division by zero
                break;
            default: return 0;
        }
    } else {
        // Try convert single number expression
        result = atoi(expr);
    }
    return result;
}

// Strength Reduction: converts multiplication by 2 to addition
void strength_reduction(char *expr) {
    char buffer[100];
    int j = 0;
    int len = strlen(expr);
    for (int i = 0; i < len; i++) {
        if (expr[i+1] == '*' && expr[i+2] == '2') {
            buffer[j++] = expr[i];
            buffer[j++] = '+';
            buffer[j++] = expr[i];
            i += 2; // skip '*2'
        } else {
            buffer[j++] = expr[i];
        }
    }
    buffer[j] = '\0';
    strcpy(expr, buffer);
}

// Algebraic transformations: simplifies x*1, x+0, x*0
void algebraic_transformation(char *expr) {
    char buffer[100];
    int j = 0;
    int len = strlen(expr);
    for (int i = 0; i < len; i++) {
        if (expr[i+1] == '*' && expr[i+2] == '1') {
            buffer[j++] = expr[i];
            i += 2; // skip '*1'
        } else if (expr[i+1] == '+' && expr[i+2] == '0') {
            buffer[j++] = expr[i];
            i += 2; // skip '+0'
        } else if ((expr[i+1] == '*' && expr[i+2] == '0') || (expr[i] == '0' && expr[i+1] == '*')) {
            // replace whole expression with 0 for x*0
            buffer[0] = '0';
            buffer[1] = '\0';
            strcpy(expr, buffer);
            return;
        } else {
            buffer[j++] = expr[i];
        }
    }
    buffer[j] = '\0';
    strcpy(expr, buffer);
}

int main() {
    char expr[100];
    char test_exprs[][100] = {"3+4", "x*2", "y*1+0", "z*0+5"};
    int n = sizeof(test_exprs) / sizeof(test_exprs[0]);

    for (int i = 0; i < n; i++) {
        strcpy(expr, test_exprs[i]);
        int folded = constant_folding(expr);
        printf("Original: %s, Constant folded: %d\n", expr, folded);

        strength_reduction(expr);
        printf("After strength reduction: %s\n", expr);

        algebraic_transformation(expr);
        printf("After algebraic transformation: %s\n", expr);

        printf("-------------------------------\n");
    }
    return 0;
}
