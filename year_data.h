#ifndef YEAR_DATA_H
#define YEAR_DATA_H

typedef struct {
    long accident;
    long mort;
    long indemne;
    long grave;
    long leger;
} Stats;

void initialiserTab(Stats tab[]);
void lire_fichier(Stats tab[], char *fichier);
void afficher_stats(Stats tab[], int annee);
void menu(Stats tab[]);
void Year_data(char *fichier);

#endif
