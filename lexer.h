#ifndef lexer_h
#define lexer_h
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int checkComment(FILE *file, int comment);
void checkString(FILE *file, FILE *fout);
void checkKeyword(FILE *file, FILE *fout, char c);
void checkOperator(FILE *file, FILE *fout, char c);
void checkInteger(FILE *file, FILE *fout, char c);
bool isDelimiter(char chr);
bool isDigit(char chr);
bool isKeyword(char* str);
bool checkValidOp(char c,char ch);
#endif