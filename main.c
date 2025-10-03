#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "lexer.h"
int main(int argc, char *argv[])
{
    if(argc > 2){
        perror("Too many arguments entered:  ");
        exit(1);
    }
    FILE *fp;
    char c;
    fp = fopen(argv[1], "r");
    if(!fp){
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }
    FILE *fout = fopen(strcat(argv[1], ".lexer"), "w");
    if(!fout){
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }
    int comment = 0;
    while((c = (char)fgetc(fp)) !=EOF){
        if(!comment){
            switch (c)
            {
                case '"' :
                    fprintf(fout, "%c",c);
                    checkString(fp,fout);
                    break;
                case '\'':
                    fprintf(fout, "%c",c);
                    c = (char)fgetc(fp);
                    fprintf(fout, "%c",c);
                    c = (char)fgetc(fp);
                    fprintf(fout, "%c (character literal)\n",c);
                    break;
                case '/' : 
                    comment = checkComment(fp,comment);
                    if(comment){
                        fprintf(fout, "%c",c);
                        break;
                    }
                default: 
                if(c != ' ' && c!= '\n'){
                    if(!isDigit(c)){
                        if(!isDelimiter(c)){
                            checkKeyword(fp,fout,c);
                        }
                        else{
                            checkOperator(fp, fout,c);
                        }
                    }
                    else{
                        checkInteger(fp,fout,c);
                    }
                }
                        

            }
        }
        else
        {
            switch (c)
            {
                case '*' :
                
                    comment = checkComment(fp,comment);
                    if(comment == 0){
                        fprintf(fout, "%c",c);
                        c = (char)fgetc(fp);
                        fprintf(fout, "%c (comment)\n",c );
                    }
                    else{
                        fprintf(fout, "%c",c);
                    }
                    break;
                default:
                if(comment == 1)
                    fprintf(fout, "%c", c);
            }
        }
    }
    return 0;
}