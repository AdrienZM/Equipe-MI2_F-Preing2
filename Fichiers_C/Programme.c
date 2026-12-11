#include "Fonctions.h"

int main(int argc, char *argv[]) {
	int choix;
    if (argc < 3) {
        printf("Usage : Mode executable fichier.csv\n");
        return 1;
    }
    
    else if (strcmp(argv[1], "Données_Année") == 0) 
		executer_annee_data(argv[2]);

	else if (strcmp(argv[1], "Données_Age") == 0) 
		executer_age_data(argv[2]);
	
	else if (strcmp(argv[1], "Données_Accident") == 0) 
		executer_crash_data(argv[2]);
		
	else {
		printf("Erreur.Mauvaise saisie.\n");
		return 1;
	}
	
	do {
		choix = afficherMenu();
        switch (choix) {
            case 1 :
                executer_annee_data(argv[2]);
                break;
            case 2 :
                executer_age_data(argv[2]);
                break;
            case 3 :
                executer_crash_data(argv[2]);
                break;
            case 0 :
                printf("Au revoir !\n");
                break;
        }
    } while (choix != 0);
	return 0;
}
