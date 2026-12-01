typedef struct{
  long accident;
	long mort;
	long indemne;
	long grave;
	long leger;
}Stat;


void afficher_stats(Stats tab[] , int annee);
void lire_fichier( Stats tab[]);
void initialiserTab(Stats stats[]);
void menu(Stats tab[]);
