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
                case '"' :
                    fprintf(fout, "\n%c",c);
                    checkString(fp,fout);
                    break;
                case '*' :
                    if (comment == 1){
                        
                        comment = checkComment(fp,comment);
                        if(comment == 0){
                            fprintf(fout, "%c",c);
                            c = (char)fgetc(fp);
                            fprintf(fout, "%c (comment)\n",c );
                            break;
                        }
                        else{
                            fprintf(fout, "%c",c);
                        }
                    }
                case '/' : 
                    comment = checkComment(fp,comment);
                default: 
                    if(c != ' ')
                        fprintf(fout, "%c", c);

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
                    fprintf(fout, "%c (comment)",c );
                    break;
                }
                else{
                    fprintf(fout, "%c",c);
                    break;
                }
                default:
                if(comment == 1)
                        fprintf(fout, "%c", c);
            }
        }
    }
    return 0;
}