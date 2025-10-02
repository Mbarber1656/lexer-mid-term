#ifndef lexer_h
#define lexer_h
#include <stdio.h>

int checkComment(FILE *file, int comment);
void checkString(FILE *file, FILE *fout);
bool isDelimiter(char chr);
bool isDigit(char chr);
#endif