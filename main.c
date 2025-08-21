#include <stdio.h>
#include <stdlib.h>
int main()
{
    FILE *fp;
    char line[500];
    fp = fopen("files/complex.cci", "r");
    if(!fp){
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }
    while(fgets(line, 500, fp)){
        printf("%s", line);
    }
    return 0;
}