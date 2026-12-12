#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#define FACTEUR 100000000LL

typedef struct Victime {
    unsigned char age;       /* 255 = age inconnu */
    unsigned char type;      /* 1 conducteur, 2 passager, 3 pieton */
    unsigned char genre;     /* 1 homme, 2 femme */
    unsigned char gravite;   /* 1 a 4 */
    struct Victime *suivant;
} Victime;

typedef struct Vehicule {
    int id;
    int purpose;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

typedef struct Accident {
    long long cle;           /* annee * 100000000 + collision_id */
    int hauteur;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;

Accident *creer_accident(long long cle);
Accident *inserer_accident(Accident *racine, Accident *nouveau);
Accident *rechercher_accident(Accident *racine, long long cle);
void ajouter_victime(Accident *acc, int annee, int naissance, int id_vehicule,
                     int purpose, int type, int genre, int gravite);
void afficher_accident(Accident *acc);
void liberer_accidents(Accident *racine);
void menu_crash(Accident *racine);
void Crash_data(char *fichier);

#endif
