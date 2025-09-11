#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
int main()
{
    FILE *fp;
    char c;
    fp = fopen("files/complex.cci", "r");
    if(!fp){
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }
    FILE *fout = fopen("out.lexer", "w");
    if(!fout){
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }
    int comment = 0;
    while((c = (char)fgetc(fp)) !=EOF){
        if(!comment){
            switch (c)
            {
                //case '/' : checkComment(fp);
                default: fprintf(fout, "%c", c);

            }
        }
        else
        {
            
        }
    }
    return 0;
}