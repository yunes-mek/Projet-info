typedef struct{
  long accident;
	long mort;
	long indemne;
	long grave;
	long leger;
}Stat;

void lire_fichier( Stats tab[]);
void initialiserTab(Stats stats[]);
void menu(Stats tab[]);
