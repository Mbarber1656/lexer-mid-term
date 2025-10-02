#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>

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
bool isDelimiter(char chr) {
    return (chr == ' ' || chr == '+' || chr == '-' || chr == '*' || chr == '/' ||
            chr == ',' || chr == ';' || chr == '%' || chr == '>' || chr == '<' ||
            chr == '=' || chr == '(' || chr == ')' || chr == '[' || chr == ']' ||
            chr == '{' || chr == '}');
}
bool isDigit(char chr) {
    return (chr == '1' || chr == '2' || chr == '3' || chr == '4' || chr == '5' ||
            chr == '6' || chr == '7' || chr == '8' || chr == '9');
}
