#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

char *keywords[] =
{
    "auto","break","case","char","const","continue",
    "default","do","double","else","enum","extern",
    "float","for","goto","if","int","long",
    "register","return","short","signed","sizeof",
    "static","struct","switch","typedef","union",
    "unsigned","void","volatile","while"
};

int is_keyword(char str[])
{
    int size = sizeof(keywords) / sizeof(keywords[0]);

    for(int i = 0; i < size; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int is_operator(char ch)
{
    return (ch == '+' || ch == '-' || ch == '*' ||
            ch == '/' || ch == '%' || ch == '=' ||
            ch == '<' || ch == '>' || ch == '!');
}

int is_delimiter(char ch)
{
    return (ch == ';' || ch == ',' || ch == '(' ||
            ch == ')' || ch == '{' || ch == '}' ||
            ch == '[' || ch == ']');
}

void analyze(char input[])
{
    int i = 0;

    while(input[i] != '\0')
    {
        if(isspace(input[i]))
        {
            i++;
            continue;
        }

        /* Identifier / Keyword */
        if(isalpha(input[i]) || input[i] == '_')
        {
            char token[100];
            int j = 0;

            while(isalnum(input[i]) || input[i] == '_')
            {
                token[j++] = input[i++];
            }

            token[j] = '\0';

            if(is_keyword(token))
                printf("%s --> KEYWORD\n", token);
            else
                printf("%s --> IDENTIFIER\n", token);
        }

        /* Integer */
        else if(isdigit(input[i]))
        {
            char token[100];
            int j = 0;

            while(isdigit(input[i]))
            {
                token[j++] = input[i++];
            }

            token[j] = '\0';

            printf("%s --> INTEGER\n", token);
        }

        /* Operator */
        else if(is_operator(input[i]))
        {
            printf("%c --> OPERATOR\n", input[i]);
            i++;
        }

        /* Delimiter */
        else if(is_delimiter(input[i]))
        {
            printf("%c --> DELIMITER\n", input[i]);
            i++;
        }

        else
        {
            printf("%c --> UNKNOWN\n", input[i]);
            i++;
        }
    }
}