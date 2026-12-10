#include<stdio.h>
#include"lexical_analyser.h"

int main()
{
    FILE *fp;
    char line[200];
    fp = fopen("sample.c","r");

    if(fp == NULL)
    {
        perror("Error");
        return 1;
    }

    while(fgets(line, sizeof(line), fp))
    {
        //printf("%s",line);
        tokenise(line);
        validate_square_bracket(line);

    }

    fclose(fp);

    validate_curly_braces(NULL,0);
    validate_parentheses(NULL,0);


    return 0;
}