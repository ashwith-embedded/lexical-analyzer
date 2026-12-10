#ifndef TOKENISE_H
#define TOKENISE_H

void tokenise(char *line);

int is_keyword(char *, int);
int is_identifier(char *, int);
int is_constant(char *, int);

int is_bin(char*, int);
int is_octal(char*, int);
int is_hexa(char*, int);
int is_decimal(char*, int);
int validate_curly_braces(char *token, int len);
int validate_parentheses(char *token, int len);
int validate_square_bracket(char *line);


#endif