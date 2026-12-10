#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include"lexical_analyser.h"


int is_keyword(char *token, int len)
{
    int i;

    char *keywords[] = { "if", "else", "for", "while", "do", "break",
                        "continue", "switch", "case", "default",
                        "char", "int", "float", "double", "short",
                        "long", "signed", "unsigned", "auto", "const",
                        "extern", "register", "static", "typedef",
                        "struct", "union", "enum", "void", "sizeof",
                        "return", "goto", "volatile", "restrict" };

    for(i = 0; i < 32;i++)
    {
        if( strlen (keywords[i]) == len && strncmp(token, keywords[i], len) == 0)
        {
            return 1;
        }

    }

    return 0;    
}

int is_identifier(char *token, int len)
{
    int i;

    if(isalpha(token[0]) || token[0] == '_')
    {
        for(i = 1;i < len;i++)
        {
            if( !(isalpha(token[i])) && !(isdigit(token[i])) && token[i] != '_')
            {
                return -1;
            }
        }

        return 1;

    }
    else
    {
        for(i = 0;i < len;i++)
        {
            if(!(isdigit(token[i])))
            {
                return -1;
            }
        }

        return 0;
    }

}

int is_constant(char *token, int len)
{
    int i, digit = 0, dot = 0;

    for(i = 0;i < len;i++)
    {
        if(isdigit(token[i]))
            digit = 1;
        else if(token[i] == '.' && dot == 0)
            dot = 1;
        else
            return 0;
    }

    if(digit == 1)
        return 1;

    return 0;
}

