/**
 * @file lexer.h
 * @author Matthew Barber
 * @brief function declarations for functions used in the lexer, defined in lexer.c
 * @date 2025-10-03
 */
#ifndef lexer_h
#define lexer_h
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

//checks to see if inside or outside comment
int checkComment(FILE *file, int comment);
//grabs the whole contained string in "" and prints to the file
void checkString(FILE *file, FILE *fout);
//checks to see if a string of characters is a keyword or identifier
void checkKeyword(FILE *file, FILE *fout, char c);
//checks to see if an operator is multicharactered or not
void checkOperator(FILE *file, FILE *fout, char c);
//grabs the entire number literal and prints to the file, checks for .. operator
void checkInteger(FILE *file, FILE *fout, char c);
//checks to see if a character is inside a list of symbols and delimiters
bool isDelimiter(char chr);
//checks to see if a character is a digit 0-9
bool isDigit(char chr);
//checks to see if a string is a designated keyword
bool isKeyword(char* str);
//checks to see if a multi character operator is valid or not
bool checkValidOp(char c,char ch);
#endif