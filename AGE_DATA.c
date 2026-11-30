#include <stdlib.h>
#include "age_data.h"

MaillonAge *creer_maillon(unsigned char age)
{
    MaillonAge *nouveau;

    nouveau = malloc(sizeof(MaillonAge));

    if (nouveau == NULL)
    {
        return NULL;
    }

    nouveau->age = age;

    nouveau->total = 0;

    nouveau->conducteurs = 0;
    nouveau->passagers = 0;
    nouveau->pietons = 0;

    nouveau->hommes = 0;
    nouveau->femmes = 0;

    nouveau->conducteurs_hommes = 0;
    nouveau->conducteurs_femmes = 0;

    nouveau->passagers_hommes = 0;
    nouveau->passagers_femmes = 0;

    nouveau->pietons_hommes = 0;
    nouveau->pietons_femmes = 0;

    nouveau->suivant = NULL;
    return nouveau;
}
    
void maj_compteurs_maillon(MaillonAge *m, int type, int genre) {
    m->total++;

    if (type == 1) {          
        m->conducteurs++;
        if (genre == 1) {
            m->hommes++;
            m->conducteurs_hommes++;
        } else if (genre == 2) {
            m->femmes++;
            m->conducteurs_femmes++;
        }
    } else if (type == 2) {   
        m->passagers++;
        if (genre == 1) {
            m->hommes++;
            m->passagers_hommes++;
        } else if (genre == 2) {
            m->femmes++;
            m->passagers_femmes++;
        }
    } else if (type == 3) {   
        m->pietons++;
        if (genre == 1) {
            m->hommes++;
            m->pietons_hommes++;
        } else if (genre == 2) {
            m->femmes++;
            m->pietons_femmes++;
        }
    } else {
        if (genre == 1) {
            m->hommes++;
        } else if (genre == 2) {
            m->femmes++;
        }
    }
}
    
MaillonAge *rechercher_age(MaillonAge *tete, unsigned char age) {
    MaillonAge *courant = tete;

    while (courant != NULL) {
        if (courant->age == age) {
            return courant;
        }
        if (courant->age > age) {
            return NULL;
        }
        courant = courant->suivant;
    }

    return NULL;
}

 MaillonAge *inserer_age_trie(MaillonAge **tete, unsigned char age) {
    MaillonAge *nouveau = creer_maillon(age);
    if (nouveau == NULL) {
        return NULL;
    }

    if (*tete == NULL || age < (*tete)->age) {
        nouveau->suivant = *tete;
        *tete = nouveau;
        return nouveau;
    }

    MaillonAge *courant = *tete;
    while (courant->suivant != NULL && courant->suivant->age < age) {
        courant = courant->suivant;
    }

    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;

    return nouveau;
}

int inserer_ou_maj_age(MaillonAge **tete, unsigned char age, int type, int genre) {
    if (tete == NULL) {
        return -1;
    }

    MaillonAge *cible = rechercher_age(*tete, age);

    if (cible == NULL) {
        cible = inserer_age_trie(tete, age);
        if (cible == NULL) {
            return -1;
        }
    }

    maj_compteurs_maillon(cible, type, genre);
    return 0;
}
