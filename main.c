/**
 * @file main.c
 * @author Matthew Barber
 * @brief this program is a lexical anylizer that parses a program and splits it into its components sorting each into their category
 * @date 2025-10-03
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "lexer.h"
//accepts a file address, exits if recieves more than 2 arguments
int main(int argc, char *argv[])
{
    if(argc > 2){
        perror("Too many arguments entered:  ");
        exit(1);
    }
    FILE *fp;
    char c;
    fp = fopen(argv[1], "r");
    //opens a file specified by the user and then opens another file with $file.lexer to write to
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
    //the first check is comments, if inside a comment most/all cases checks are voided and the comment is copied as is
    while((c = (char)fgetc(fp)) !=EOF){
        if(!comment){
            switch (c)
            {
                //if the character is a " the program reads everything inside the "" and prints out as a string
                case '"' :
                    fprintf(fout, "%c",c);
                    checkString(fp,fout);
                    break;
                //if the character is a ' the program reads the character literal and prints in to the file(would break if there is a syntax error)
                case '\'':
                    fprintf(fout, "%c",c);
                    c = (char)fgetc(fp);
                    fprintf(fout, "%c",c);
                    c = (char)fgetc(fp);
                    fprintf(fout, "%c (character literal)\n",c);
                    break;
                //if not already a coment checks if the / is the start of a comment by checking the next character if not it is passed down to the operator check
                case '/' : 
                    comment = checkComment(fp,comment);
                    if(comment){
                        fprintf(fout, "%c",c);
                        break;
                    }
                //anything that makes it through the specific checks goes through the general checks newlines and spaces are skipped
                default: 
                if(c != ' ' && c!= '\n'){
                    //first checks if the character is a digit, if not then checks symbols/delimiters and if not a symbol moves to check if the character is part of a keyword or an identifier
                    if(!isDigit(c)){
                        if(!isDelimiter(c)){
                            checkKeyword(fp,fout,c);
                        }
                        // if the character is a symbol checks the operator to see if its a multiple character operator/ valid operator
                        else{
                            checkOperator(fp, fout,c);
                        }
                    }
                    //if the character is an integer checks for the entire integer literal including decimals and pound signs
                    else{
                        checkInteger(fp,fout,c);
                    }
                }
                        

            }
        }
        //most checks are completly skipped if inside a comment '*' is checked to see if the comment is ending otherwise prints straight to the file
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