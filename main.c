#include <stdio.h>
#include <stdlib.h>
#include "year_data"
#include "age_data"
#include "crash_data"

int main(int argc , char *argv[]) {

    if(argc != 3 ) {
        printf("Erreur lors de l'éxecution");
        exit(1);
    }    
    if(strcmp(argv[1],"YEAR_DATA")==0){
        Year_data();
    }
    else if(strcmp(argv[2],"AGE_DATA")==0){
        Age_data();
    }
    else if(strcmp(argv[3],"CRASH_DATA")==0){ 
        Crash_data();
    }
    else{
        printf("\n Erreur \n");
    }
    return 0;
}
