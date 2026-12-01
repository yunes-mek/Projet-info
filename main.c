#include <stdio.h>
#include <stdlib.h>
#include "year_data"
#include "age_data"
#include "crash_data"

int main(int agrc,char *argv[]) {
    while(1){
        if(strcmp(argv[1],"YEAR_DATA")==0){
            Year_data();
            break;
        }else if(strcmp(argv[2],"AGE_DATA")==0){
            Age_data();
            break;
        }else if(strcmp(argv[3],"CRASH_DATA")==0){ 
            Crash_data();
            break;
        }else{
            printf("\n Option invalide \n");
        }
    }
    return 0;
}
