/**
 * @file lexer.c
 * @author Matthew Barber
 * @brief definitions for functions used as a part of the lexer and defined in lexer.h
 * @date 2025-10-03
 */
#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
/**
 * @brief checks to see if the next character in the file is the start or end of a comment for example checks / to see if * follows and vice versa
 * 
 * @param file the file we are reading
 * @param comment the current status of the comment
 * @return int returns 1 for in comment and 0 for out of comment
 */
int checkComment(FILE *file, int comment){
    if(comment == 0){
        char c = fgetc(file);
        ungetc(c,file);
        if(c == '*'){
            return 1;
        }
    }
    else if(comment == 1){
        char c = fgetc(file);
        ungetc(c,file);
        if(c == '/'){
            return 0;
        }
        else{
            return 1;
        }
    }
    return 0;
}
/**
 * @brief checks for the entirety of the contents of a string and prints to the file 
 * 
 * @param file the file we are reading
 * @param fout the file we are printing to
 */
void checkString(FILE *file, FILE *fout){
    char c;
    while((c = (char)fgetc(file)) != '"'){
        fprintf(fout,"%c",c);
    }
    if(c == '"'){
        fprintf(fout,"%c (string)\n",c);        
    }
}
/**
 * @brief checks to see if the operator is more than 1 character and then checks to see if that is a valid operator or 2 operators connected
 * 
 * @param file file we are reading from, for the next character
 * @param fout file we are printing to
 * @param c the first read character we are checking for its potential partner
 */
void checkOperator(FILE *file, FILE *fout, char c){
    char ch;
    ch = (char)fgetc(file);
    if(isDelimiter(ch) && ch != ' '){
        if(checkValidOp(c,ch)){
            fprintf(fout, "%c%c (operator)\n",c,ch);
        }
        else{
            ungetc(ch,file);
            fprintf(fout, "%c (operator)\n",c);
        }
    }
    else{
        ungetc(ch,file);
        fprintf(fout, "%c (operator)\n",c);
    }
}
/**
 * @brief checks for the entirety of the integer literal including decimals and pound signs
 * 
 * @param file the file we are reading from 
 * @param fout the file we are printing to
 * @param c and the starting character of the integer literal
 */
void checkInteger(FILE *file, FILE *fout, char c){
    char buffer[256];
    char ch;
    int i = 0;

    buffer[i] = c;
    i++;
    while(isDigit(ch = (char)fgetc(file)) || ch == '.' || ch == '#'){
        if(ch == '.'){
            if((ch = (char)fgetc(file))== '.'){
                ungetc(ch, file);
                break;
            }
            else{
                ungetc(ch,file);
            }
        }
            buffer[i] = ch;
            i++;
        
        
    }
    ungetc(ch,file);
    buffer[i] = '\0';
    fprintf(fout,"%s (numeric literal)\n",buffer);
}
/**
 * @brief checks a character to see if it belongs in our list of symbols and operators
 * 
 * @param chr the character to be read
 * @return true if the character is among the list
 * @return false and false if the character is not among the list
 */
bool isDelimiter(char chr) {
    return (chr == ' ' || chr == '+' || chr == '-' || chr == '*' || chr == '/' ||
            chr == ',' || chr == ';' || chr == '%' || chr == '>' || chr == '<' ||
            chr == '=' || chr == '(' || chr == ')' || chr == '[' || chr == ']' ||
            chr == '{' || chr == '}' || chr == ':' || chr == '.' || chr == '!' || chr == '#');
}
/**
 * @brief checks to see if the character is a digit 0-9
 * 
 * @param chr the character we are reading
 * @return true the character is a digit
 * @return false the character is not a digit
 */
bool isDigit(char chr) {
    return (chr == '0' || chr == '1' || chr == '2' || chr == '3' || chr == '4' || chr == '5' ||
            chr == '6' || chr == '7' || chr == '8' || chr == '9');
}
/**
 * @brief checks to see if a string of characters belongs in our keyword list or if it belongs as an identifier
 * 
 * @param file the file we are reading the string of characters from
 * @param fout the file we are printing the string of characters to as either a keyword or identifier
 * @param c the starting character of the string of characters
 */
void checkKeyword(FILE *file, FILE *fout, char c){
    char buffer[256];
    char ch;
    int i = 0;
    buffer[i] = c;
    i++;
    while(!isDelimiter(ch = (char)fgetc(file)) && ch != EOF && ch != '\n'){
        buffer[i] = ch;
        i++;
    }
    ungetc(ch,file);
    buffer[i] = '\0';
    if(isKeyword(buffer)){
        fprintf(fout,"%s (keyword)\n", buffer);
    }
    else{
        fprintf(fout,"%s (identifier)\n",buffer);
    }
}
/**
 * @brief recieves a string and compares it to our list of keywords, returns true if its inside the list and false if not
 * 
 * @param str the cstring used to check if the string is contained inside our list of keywords
 * @return true if the string is inside the list of keywords
 * @return false if the string is not inside the list of keywords
 */
bool isKeyword(char* str) {
    const char* keywords[] = {"accessor", "and", "array", "begin", "bool", "case", "character", "constant", "else", "elsif", "end", "exit", "function"
                            , "if", "in", "integer", "interface", "is", "loop", "module", "mutator", "natural", "null", "of", "or", "other", "out", "positive", "procedure"
                            , "range", "return", "struct", "subtype", "then", "type", "when", "while",};
    for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
        if (strcmp(str, keywords[i]) == 0) {
        return true;
        }
    }
    return false;
}
/**
 * @brief used to check if multy character operators are valid for example >= or .. and returns either true or false
 * 
 * @param c the first character in the pair of operators
 * @param ch the second character in the pair of operators
 * @return true returns true if the paired operators are contained in our list of operators
 * @return false returns false if the paired operators are invalid
 */
bool checkValidOp(char c,char ch){
    const char* operators[] = {":=",   "..",   "<<",   ">>",   "<>",   "<=",   ">=",   "**",  "!=",   "=>"};
     for (int i = 0; i < sizeof(operators) / sizeof(operators[0]); i++) {
        if (c == operators[i][0] && ch == operators[i][1]) {
            return true;
        }
    }
    return false;
}
