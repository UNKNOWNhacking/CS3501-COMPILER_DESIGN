#include <stdio.h>
#include <string.h>

int main() {
    char tac[10][30]; // Array for input three address code lines
    int i = 0;
    
    printf("Enter three address code statements (type 'exit' to stop):\n");
    while (1) {
        scanf("%s", tac[i]);
        if (strcmp(tac[i], "exit") == 0)
            break;
        i++;
    }
    
    printf("\nGenerated 8086 Assembly Code:\n");
    for (int j = 0; j < i; j++) {
        char *stmt = tac[j];
        
        // Example input: t1=t2+t3 OR a=b-c etc.
        // Parse the statement: left = right1 op right2 or left=right
        char left[10], right1[10], right2[10], op = 0;
        int k = 0, m = 0;
        
        // Extract left variable
        while (stmt[k] != '=' && stmt[k] != '\0') {
            left[k] = stmt[k];
            k++;
        }
        left[k] = '\0';
        k++;  // skip '='
        
        // Check for unary or binary operation
        // If binary: right1 op right2
        // If unary/simple assignment: right1 only
        
        // Extract right1
        m=0;
        while (stmt[k] != '+' && stmt[k] != '-' && stmt[k] != '*' && stmt[k] != '/' && stmt[k] != '\0') {
            right1[m++] = stmt[k++];
        }
        right1[m] = '\0';
        
        // Check if operator exists
        if (stmt[k] == '+' || stmt[k] == '-' || stmt[k] == '*' || stmt[k] == '/') {
            op = stmt[k++];
            // Extract right2
            m=0;
            while (stmt[k] != '\0') {
                right2[m++] = stmt[k++];
            }
            right2[m] = '\0';
        }
        
        // Generate assembly:
        // Move right1 to AX
        // Perform operation with right2
        // Move result from AX to left
        
        if (op == 0) { // simple assignment
            printf("MOV AX, %s\n", right1);
            printf("MOV %s, AX\n\n", left);
        } else {
            printf("MOV AX, %s\n", right1);
            switch (op) {
                case '+': 
                    printf("ADD AX, %s\n", right2);
                    break;
                case '-': 
                    printf("SUB AX, %s\n", right2);
                    break;
                case '*': 
                    printf("MUL %s\n", right2);
                    break;
                case '/': 
                    printf("DIV %s\n", right2);
                    break;
            }
            printf("MOV %s, AX\n\n", left);
        }
    }
    
    return 0;
}
