#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
#include "commun.h"

void initialiserTab(Stats tab[]) {
    for (int i = 0; i < 20; i++) {
        tab[i].accident = 0;
        tab[i].mort = 0;
        tab[i].indemne = 0;
        tab[i].grave = 0;
        tab[i].leger = 0;
    }
}

void lire_fichier(Stats tab[], char *fichier) {
    FILE *data = ouvrir_fichier(fichier);
    int annee, id, vehicule, location, user, gravite, genre, naissance, purpose;
    int derniere_annee = 0;
    int dernier_id = -1;

    while (fscanf(data, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &id, &vehicule,
                  &location, &user, &gravite, &genre, &naissance, &purpose) == 9) {
        int i = annee - 2005;
        if (i >= 0 && i < 20) {
            /* un nouvel accident commence quand l'annee ou l'id change */
            if (annee != derniere_annee || id != dernier_id) {
                tab[i].accident++;
                derniere_annee = annee;
                dernier_id = id;
            }
            if (gravite == 1) {
                tab[i].indemne++;
            } else if (gravite == 2) {
                tab[i].mort++;
            } else if (gravite == 3) {
                tab[i].grave++;
            } else if (gravite == 4) {
                tab[i].leger++;
            }
        }
    }
    fclose(data);
}

void afficher_stats(Stats tab[], int annee) {
    int i = annee - 2005;

    printf("\nStatistiques de %d\n", annee);
    printf("Nombre d'accidents : %ld\n", tab[i].accident);
    printf("Nombre de morts : %ld\n", tab[i].mort);
    printf("Nombre d'indemnes : %ld\n", tab[i].indemne);
    printf("Nombre de blessés graves : %ld\n", tab[i].grave);
    printf("Nombre de blessés légers : %ld\n", tab[i].leger);
}

void menu(Stats tab[]) {
    int choix, annee;

    do {
        printf("\n==== CRASH TECH ====\n");
        printf("1. Consulter une année\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = saisir_nombre();

        if (choix == 1) {
            printf("Entrez une année (2005-2024) : ");
            annee = saisir_nombre();
            if (annee >= 2005 && annee <= 2024) {
                afficher_stats(tab, annee);
            } else {
                printf("Année invalide\n");
            }
        } else if (choix != 0) {
            printf("Choix invalide\n");
        }
    } while (choix != 0);
}

void Year_data(char *fichier) {
    Stats tab[20];

    initialiserTab(tab);
    lire_fichier(tab, fichier);
    menu(tab);
}
