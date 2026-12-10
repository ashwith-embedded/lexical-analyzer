#include<stdio.h>
#include<ctype.h>
#include"lexical_analyser.h"

int is_bin(char *token, int len)
{
    int i;
    if(len < 3)
    {
        return 0;
    }

    else if(token[0] == '0' && (token[1] == 'b' || token[1] == 'B'))
    {
        for(i = 2;i < len;i++)
        {
            if(token[i] != '0' && token[i] != '1')
            {
                return -1;
            }
        }

        return 1;
    }

    return 0;
}

int is_octal(char *token, int len)
{
    int i;
    if(len < 2)
    {
        return 0;
    }

    else if(token[0] == '0')
    {
        for(i = 1;i < len;i++)
        {
            if(!(token[i] >= '0' && token[i] <= '7'))
            {
                return -1;
            }

        }
        return 1;
    }

    return 0;
}

int is_hexa(char *token, int len)
{
    int flag, i, j;
    char str[22] = {
    '0','1','2','3','4','5','6','7','8','9',
    'A','B','C','D','E','F',
    'a','b','c','d','e','f'
};
    if(len < 3)
    {
        return 0;
    }

    /*
    if(!((token[i] >= '0' && token[i] <= '9') ||
     (token[i] >= 'A' && token[i] <= 'F') ||
     (token[i] >= 'a' && token[i] <= 'f')))
     {
        return -1;
     }
    */

    else if(token[0] == '0' && (token[1] == 'x' || token[1] == 'X'))
    {
        for(i = 2;i < len;i++)
        {
            flag = 0;
            for(j = 0;j < 22;j++)
            {
                if(token[i] == str[j])
                {
                    flag = 1;
                    break;
                }
            }

            if(flag == 0)
                return -1;
        }

        return 1;
    }

    return 0;
}

int is_decimal(char *token,int len)
{
    int i;

    if(isdigit(token[0]))
    {
        for(i = 1;i < len;i++)
        {
            if(!(isdigit(token[i])))
            {
                return -1;
            }
        }

        return 1;
    }

    return 0;
}

int validate_curly_braces(char *token, int len)
{
    static int count1 = 0;

    if(token == NULL && len == 0)
    {
        if(count1 != 0)
        {
            printf("Error : Unclosed {\n");
            return -1;
        }

        return 0;
    }

    if(len == 1 && token[0] == '{')
    {
        count1++;
    }

    else if(len == 1 && token[0] == '}')
    {
        count1--;

        if(count1 < 0)// This is specifically for when we first encounter '}'
        {
            printf("Error : Unmatched }\n");
            count1 = 0;
            return -1;
        }
    }

    return 0;
}

int validate_parentheses(char *token, int len)
{
    static int count2 = 0;

    if(token == NULL && len == 0)
    {
        if(count2 != 0)
        {
            printf("Error : Unclosed (\n");
            return -1;
        }

        return 0;
    }

    if(len == 1 && token[0] == '(')
    {
        count2++;
    }

    else if(len == 1 && token[0] == ')')
    {
        count2--;

        if(count2 < 0)// This is specifically for when we first encounter ')'
        {
            printf("Error : Unmatched )\n");
            count2 = 0;
            return -1;
        }
    }

    return 0;
}

int validate_square_bracket(char *line)
{
    int count = 0,i;

    for(i = 0;line[i] != '\n' && line[i] != '\0';i++)
    {
        if(line[i] == '[')
        {
            count++;
        }
        else if(line[i] == ']')
        {
            count--;

            if(count < 0)
            {
                printf("Error : Unmatched ]\n");
                count = 0;
                return -1;
            }
        }

    }

    if(count != 0)
    {
        printf("Error : Unclosed [\n");
        return -1;
    }

    return 0;
}