#include <stdio.h>
#include <stdlib.h>
#include "lexer.h"
int main()
{
    FILE *fp;
    char line[500];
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
    while((c = fgetc(line)) !=EOF){
        if(!comment){
            switch (c)
            {
                case '/' : checkComment(fp);
                default: fprintf(fout, "%c", c);

            }
        }
        else
        {
            switch (c)
            {
                case '*' :
                fprintf(fout, "%c", c);
                    break;
                default: fprintf(fout, " (operator)\n");
                        fprintf(fout, "%c", c);
                        comment = 0;

            }
        }
    }
    return 0;
}