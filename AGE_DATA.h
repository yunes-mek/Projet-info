#ifndef AGE_DATA_H
#define AGE_DATA_H

typedef struct MaillonAge {
    unsigned char age;

    unsigned int total;

    unsigned int conducteurs;
    unsigned int passagers;
    unsigned int pietons;

    unsigned int hommes;
    unsigned int femmes;

    unsigned int conducteurs_hommes;
    unsigned int conducteurs_femmes;
    unsigned int passagers_hommes;
    unsigned int passagers_femmes;
    unsigned int pietons_hommes;
    unsigned int pietons_femmes;

    struct MaillonAge *suivant;
} MaillonAge;

MaillonAge *creer_maillon(unsigned char age);
void maj_compteurs_maillon(MaillonAge *m, int type, int genre);
MaillonAge *rechercher_age(MaillonAge *tete, unsigned char age);
MaillonAge *inserer_age_trie(MaillonAge **tete, unsigned char age);
int inserer_ou_maj_age(MaillonAge **tete, unsigned char age, int type, int genre);
int valeur_filtree(int type, int genre, MaillonAge *m);
long somme_totale_filtree(MaillonAge *tete, int type, int genre);
void afficher_pyramide_age(MaillonAge *tete, int type, int genre);
void liberer_ages(MaillonAge *tete);
void menu_age(MaillonAge *tete);
void Age_data(char *fichier);

#endif
