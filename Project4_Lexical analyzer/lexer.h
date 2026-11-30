#ifndef LEXER_H
#define LEXER_H

int is_keyword(char str[]);
int is_operator(char ch);
int is_delimiter(char ch);
void analyze(char input[]);

#endif