#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <conio.h> // For getch()

// A simple symbol table to store unique variable names
char symbol_table[100][100];
int variable_count = 0;

/**
 * @brief Finds or adds a variable to the symbol table.
 *
 * @param var The variable name (a single character string).
 * @return The memory address of the variable in the symbol table.
 */
char *get_variable_address(char var[])
{
    // Check if the variable already exists in the table
    for (int i = 0; i < variable_count; i++)
    {
        if (strcmp(symbol_table[i], var) == 0)
        {
            return symbol_table[i]; // Return the address of the existing variable
        }
    }

    // If not found, add the new variable to the table
    strcpy(symbol_table[variable_count], var);
    variable_count++;
    return symbol_table[variable_count - 1]; // Return the address of the new variable
}

int main()
{
    char input_string[100];
    char current_char;
    char identifier[2]; // To hold a single character identifier + null terminator

    // --- Get Input ---
    printf("Enter the Input String:");
    scanf("%s", input_string);

    // --- Process the String ---
    for (int i = 0; i < strlen(input_string); i++)
    {
        current_char = input_string[i];

        // Check if the character is an alphabet (an identifier)
        if (isalpha(current_char))
        {
            // Create a null-terminated string for the identifier
            identifier[0] = current_char;
            identifier[1] = '\0';

            // Get the address from the symbol table and print
            char *address = get_variable_address(identifier);
            printf("%c\t<1,%p>\n", current_char, address);
        }
        // Check if the character is a known operator
        else if (current_char == '+' || current_char == '*' || current_char == '-' || current_char == '/')
        {
            // Print the operator and its ASCII value twice
            printf("%c\t<%d,%d>\n", current_char, current_char, current_char);
        }
    }

    // --- Wait for user to exit ---
    getch();
    return 0;
}