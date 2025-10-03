#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

void checkString(FILE *file, FILE *fout){
    char c;
    while((c = (char)fgetc(file)) != '"'){
        fprintf(fout,"%c",c);
    }
    if(c == '"'){
        fprintf(fout,"%c (string)\n",c);        
    }
}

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
bool isDelimiter(char chr) {
    return (chr == ' ' || chr == '+' || chr == '-' || chr == '*' || chr == '/' ||
            chr == ',' || chr == ';' || chr == '%' || chr == '>' || chr == '<' ||
            chr == '=' || chr == '(' || chr == ')' || chr == '[' || chr == ']' ||
            chr == '{' || chr == '}' || chr == ':' || chr == '.' || chr == '!' || chr == '#');
}
bool isDigit(char chr) {
    return (chr == '0' || chr == '1' || chr == '2' || chr == '3' || chr == '4' || chr == '5' ||
            chr == '6' || chr == '7' || chr == '8' || chr == '9');
}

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

bool checkValidOp(char c,char ch){
    const char* operators[] = {":=",   "..",   "<<",   ">>",   "<>",   "<=",   ">=",   "**",  "!=",   "=>"};
     for (int i = 0; i < sizeof(operators) / sizeof(operators[0]); i++) {
        if (c == operators[i][0] && ch == operators[i][1]) {
            return true;
        }
    }
    return false;
}
