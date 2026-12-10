#include<stdio.h>
#include<string.h>
#include"lexical_analyser.h"

char *my_strtok(char *,const char *,int *);
int is_special(char ch);
int is_operator(char ch);
int is_double_operator(char ch1, char ch2);

void tokenise(char *line)
{
    char str_pre[] = "#include";
    char *token;
    char del[] = " \r\t\n";
    int len;

    if(strncmp(str_pre, line,8) == 0)
    {
        printf("Preprocessor : %s",line);
    }

    else
    {

        token = my_strtok(line,del,&len);

        while(token != NULL)
        {
            //printf("%.*s\n",len,token);

            //printf("TOKEN = %.*s, LEN = %d\n", len, token, len);
            
            if(is_keyword(token, len) == 1)
            {
                printf("keyword : %.*s\n",len,token);
            }

            else if(is_bin(token,len) == 1)
            {
                printf("Binary Constant : %.*s\n",len,token);
            }

            else if(is_bin(token,len) == -1)
            {
                printf("Error : Invalid Binary Constant : %.*s\n",len,token);
            }

            else if(is_hexa(token,len) == 1)
            {
                printf("Hexadecimal Constant : %.*s\n",len,token);
            }

            else if(is_hexa(token,len) == -1)
            {
                printf("Error : Invalid Hexadecimal Constant : %.*s\n",len,token);
            }
            

            else if(is_octal(token,len) == 1)
            {
                printf("Octal Constant : %.*s\n",len,token);
            }

            else if(is_octal(token,len) == -1)
            {
                printf("Error : Invalid Octal Constant : %.*s\n",len,token);
            }

            else if(is_constant(token, len) == 1)
            {
                printf("Constant : %.*s\n",len,token);
            }

            else if(is_decimal(token,len) == 1)
            {
                printf("Decimal Constant : %.*s\n",len,token);
            }

            else if(is_decimal(token,len) == -1)
            {
                printf("Error : Invalid Decimal Constant : %.*s\n",len,token);
            }

            else if(is_identifier(token, len) == 1)
            {
                printf("Identifier : %.*s\n",len,token);
            }

            else if((token[0] == '\'' || token[0] == '"') && token[len - 1] == token[0])
            {
                if(token[0] == '\'')
                {
                    printf("Character constant : %.*s\n", len, token);
                }
                else
                {
                    printf("string literals : %.*s\n",len,token);
                }
            }

            else if(len == 2 && is_double_operator(token[0],token[1]) == 1)
            {
                printf("operator : %.*s\n",len,token);
            }

            else if(len == 1 && is_operator(token[0]) == 1)
            {
                printf("operator : %.*s\n",len,token);
            }

            else if(len == 1 && is_special(token[0]) == 1)
            {
                if(token[0] == '{' || token[0] == '}')
                {
                    validate_curly_braces(token,len);
                }
                else if(token[0] == '(' || token[0] == ')')
                {
                    validate_parentheses(token,len);
                }
                
                printf("special character : %.*s\n",len,token);
            }

            else if(is_identifier(token, len) == -1)
            {
                printf("Error : Invalid Identifier : %.*s\n",len,token);
            }


            token = my_strtok(NULL,del,&len);

        }
        return;
    }
}

char *my_strtok(char *line, const char *del, int *len)
{
    static int i;
    static char *ptr;
    static int comment;

    int j,start;
    char quote;

    if(line != NULL)
    {
        ptr = line;
        i = 0;
    }

    //It handles multiline comment this is because of we are raeding line by line using fgets.

    if(comment == 1)
    {
        while(ptr[i] != '\0')
        {
            if(ptr[i] == '*' && ptr[i + 1] == '/')
            {
                i+=2;
                comment = 0;
                break;
            }
            i++;
        }

        if(comment == 1)
        {
            return NULL;
        }
    }

    while(1)
    {
        //skip delimiters
        while(ptr[i] != '\0')
        {
            j = 0;
            
            while(del[j] != '\0')
            {
                if(ptr[i] == del[j])
                {
                    i++;
                    break;
                }
                j++;
            }

            if(del[j] == '\0')
            {
                break;
            }

        }

        //end of string
        if(ptr[i] == '\0')
        {
             return NULL;
        }

        //single line comment
        if(ptr[i] == '/' && ptr[i + 1] == '/')
        {
            while(ptr[i] != '\n' && ptr[i] != '\0')
            {
                i++;
            }

            continue;
        }

        //Multiline comment
        if(ptr[i] == '/' && ptr[i + 1] == '*')
        {
            i+=2;

            while(ptr[i] != '\0' && !(ptr[i] == '*' && ptr[i + 1] == '/'))
            {
                i++;
            }
        
            if(ptr[i] != '\0')
            {
                i+=2;
            }

            else
            {
                comment = 1;
                return NULL;
            }

            continue;
        }

        break;
    }

    
    start = i;

    //String literal & character literal handling
    if(ptr[i] == '"' || ptr[i] == '\'')
    {
        quote = ptr[i];
        i++;
        while(ptr[i] != '\0')
        {
            if(ptr[i] == quote)
            {
                i++;
                break;
            }

            i++;
        }

        *len = i - start;
        return ptr + start;
    }

    //If special character is first character
    if(is_special(ptr[i]) == 1)
    {
        i++;
        *len = 1;
        return ptr + start;
    }

    //If operator is first character
    if(is_operator(ptr[i]) == 1)
    {
        if(is_double_operator(ptr[i],ptr[i + 1]) == 1)
        {
            *len = 2;
             i += 2;
        }
        else
        {
            *len = 1;
            i++;
        }
        return ptr + start;
    }

    //For normal character
    while(ptr[i] != '\0')
    {
        j = 0;

        while(del[j] != '\0')
        {
            if(ptr[i] == del[j])
            {
                *len = i - start; 
                i++;
                return ptr + start;
            }

            j++;
        }

        if(is_special(ptr[i]) == 1)
        {
            *len = i - start;
            return ptr + start; 
        }

        if(is_operator(ptr[i]) == 1)
        {
            *len = i - start;
            return ptr + start;
        }

        i++;
    }
    //Token reached at end of string
    *len = i - start;

    return ptr + start;
}

int is_special(char ch)
{
    if(ch == '(' || ch == ')'||
      ch == '{' || ch == '}' ||
      ch == ';' || ch == ',' || 
      ch == '[' || ch == ']' || 
      ch == '?' || ch == ':')
      {
        return 1;
      }

    return 0;
}

int is_operator(char ch)
{
    if(ch == '+' ||
       ch == '-' ||
       ch == '*' || 
       ch == '/' || 
       ch == '%' || 
       ch == '&' || 
       ch == '^' || 
       ch == '|' || 
       ch == '!' || 
       ch == '<' || 
       ch == '>' || 
       ch == '=')
    {
        return 1;
    }
    return 0;
}

int is_double_operator(char ch1, char ch2)
{
    if((ch1 == '+' && ch2 == '=') || 
       (ch1 == '-' && ch2 == '=') ||
       (ch1 == '*' && ch2 == '=') ||
       (ch1 == '/' && ch2 == '=') || 
       (ch1 == '%' && ch2 == '=') || 
       (ch1 == '!' && ch2 == '=') ||
       (ch1 == '&' && ch2 == '&') || 
       (ch1 == '|' && ch2 == '|') || 
       (ch1 == '=' && ch2 == '=') ||
       (ch1 == '>' && ch2 == '>') || 
       (ch1 == '<' && ch2 == '<') || 
       (ch1 == '+' && ch2 == '+') ||
       (ch1 == '-' && ch2 == '-') || 
       (ch1 == '&' && ch2 == '=') || 
       (ch1 == '^' && ch2 == '=') || 
       (ch1 == '>' && ch2 == '=') || 
       (ch1 == '<' && ch2 == '='))
    {
        return 1;
    }
    return 0;
}