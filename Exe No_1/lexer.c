#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Note: clrscr() and getch() are non-standard and part of <conio.h>
// This code avoids them to be portable.

void main()
{
    FILE *fi, *fo, *f_op, *f_key;
    int flag = 0, line = 1;
    char c, token[15], temp_token[15], file_name[25];

    // --- Step 1: Create an intermediate file with space-separated tokens ---

    printf("\n>>> Enter the C source file to analyze (e.g., input.txt): ");
    scanf("%s", file_name);

    fi = fopen(file_name, "r");
    if (fi == NULL)
    {
        printf("\n[ERROR] Cannot open file: %s\n", file_name);
        return; // Exit if file cannot be opened
    }

    // This file will store a processed version of the input
    fo = fopen("inter.txt", "w");

    while ((c = fgetc(fi)) != EOF)
    {
        // Separate operators and special characters with spaces
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '=' ||
            c == '<' || c == '>' || c == '!' || c == '&' || c == '|' || c == '^' ||
            c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || c == ']' ||
            c == '#' || c == ',' || c == ';' || c == ':' || c == '"' || c == '\'')
        {
            fprintf(fo, " %c ", c);
        }
        else if (c == '\n')
        {
            // Use a special marker for newlines
            fprintf(fo, " $ ");
        }
        else
        {
            // Write alphanumeric characters and periods directly
            fputc(c, fo);
        }
    }

    fclose(fi);
    fclose(fo);

    // --- Step 2: Read from the intermediate file and classify tokens ---

    fi = fopen("inter.txt", "r");
    f_op = fopen("oper.txt", "r");
    f_key = fopen("key.txt", "r");

    if (fi == NULL || f_op == NULL || f_key == NULL)
    {
        printf("\n[ERROR] Could not open data files (inter.txt, oper.txt, key.txt).\n");
        printf("Please ensure oper.txt and key.txt are in the same directory.\n");
        return;
    }

    printf("\n--------------------------\n");
    printf("    LEXICAL ANALYSIS      \n");
    printf("--------------------------\n");
    printf("\nLINE: %d\n", line++);

    // Read tokens one by one from the intermediate file
    while (fscanf(fi, "%s", token) != EOF)
    {
        // Check for our newline marker
        if (strcmp(token, "$") == 0)
        {
            printf("\nLINE: %d\n", line++);
            continue;
        }

        flag = 0; // Reset flag for each token

        // Check if the token is a keyword
        rewind(f_key); // Go to the beginning of the keywords file
        while (fscanf(f_key, "%s", temp_token) != EOF)
        {
            if (strcmp(token, temp_token) == 0)
            {
                printf("\t%-20s : Keyword\n", token);
                flag = 1;
                break;
            }
        }

        // If not a keyword, check if it is an operator
        if (flag == 0)
        {
            rewind(f_op); // Go to the beginning of the operators file
            char op_name[20];
            while (fscanf(f_op, "%s %s", temp_token, op_name) != EOF)
            {
                if (strcmp(token, temp_token) == 0)
                {
                    printf("\t%-20s : Operator (%s)\n", token, op_name);
                    flag = 1;
                    break;
                }
            }
        }

        // If not a keyword or an operator, it's an identifier or a constant
        if (flag == 0)
        {
            if (isdigit(token[0]))
            {
                printf("\t%-20s : Constant\n", token);
            }
            else
            {
                // Handles identifiers and things like "stdio.h"
                printf("\t%-20s : Identifier\n", token);
            }
        }
    }

    // Close all the files
    fclose(fi);
    fclose(f_op);
    fclose(f_key);
}
