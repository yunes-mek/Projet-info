#include <stdlib.h>
#include "year_data.h"

void initialiserTab(Stats stats[]){
	for(int i = 0 ; i < 20 ; i++){
		tab[i].accident = 0;
		tab[i].mort = 0;
		tab[i].indemne = 0;
		tab[i].grave = 0;
		tab[i].leger = 0;
	}
}

void lire_fichier( Stats tab[]){
	FILE *data= fopen("data.csv" , "r");
	char ligne[1000];

	int annee,id ,vehicue, user ,location,gravite;
	

	while(fgets(ligne, 1000, data)!= NULL){

		fscanf(data,"%d;%d;%d;%d;%d;%d;%d", &annee , &id , &vehicule, &location, &user, &garvite);
		int i = annee -2005;
		if(i >= 0 && i < 20){
			if(gravite == 1){
				tab[i].indemne++;
			}else if(gravite == 2){
				tab[i].morts++;
			}else if(gravite == 3){
				tab[i].graves++;
			}else if(gravite == 4){
				tab[i].leger++;
			}
		}
	}
	fclose(data);
}




void afficher_stats(Stats tab[] , int annee){
	int i = annee - 2005;

	printf("\nStatistique de %d\n" , annee);
	printf("Nombres d'accidents : %d\n" , tab[i].accidents);
	printf("Nombre de morts :%d\n" , tab [i].mort);
	printf("Nombre d'indemne :%d\n" , tab[i].indemne);
	printf("Nombre de blessés graves :%d\n" , tab[i].grave);
	printf("Nombre de blessés legers :%d\n" , tab[i].leger);
}

void menu(Stats tab[]){
	int choix, annee;

	do{
		printf("==== CRASH TECH ====\n");
		printf("1.Consulter une année\n");
		printf("0.Quitter\n");
		printf("Votre choix\n");
		scanf("%d", &choix);
		
		if (choix == 1){
			printf("Entrez une année (2005-2024) : ");
			scanf("%d" , &annee);

			if(annee >= 2005 && annee <= 2024){
				afficher_stats(tab,annee);
			}
		}
	}while(choix!= 0);
}


void Yeardata(){
	
	Stat tab[20];

	initialiserTab(tab);
	lire_fichier(tab);
	menu(tab);
	
}
