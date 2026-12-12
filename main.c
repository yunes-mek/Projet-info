#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

int main(int argc , char *argv[]) {

    if(argc != 3 ) {
        printf("Erreur lors de l'éxecution\n");
        exit(1);
    }
    if(strcmp(argv[1],"YEAR_DATA")==0){
        Year_data(argv[2]);
    }
    else if(strcmp(argv[1],"AGE_DATA")==0){
        Age_data(argv[2]);
    }
    else if(strcmp(argv[1],"CRASH_DATA")==0){
        Crash_data(argv[2]);
    }
    else{
        printf("\n Erreur \n");
        exit(1);
    }
    return 0;
}