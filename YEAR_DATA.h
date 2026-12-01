#ifndef YEAR_DATA_H
#define YEAR_DATA_H

typedef struct{
  long accident;
	long mort;
	long indemne;
	long grave;
	long leger;
}Stat;

void initialiserTab(Stats stats[]);
void lire_fichier( Stats tab[]);
void afficher_stats(Stats tab[] , int annee);
void menu(Stats tab[]);

#endif
