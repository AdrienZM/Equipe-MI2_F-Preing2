#include "Fonctions.h"

int main(int argc, char *argv[]) {
	int choix;
    if (argc < 3) {
        printf("Usage : Mode executable fichier.csv\n");
        return 1;
    }
    /*if (strcmp(argv[1], "YEAR_DATA") == 0) 
		executer_annee_data(argv[2]);
	
	
	if (strcmp(argv[1], "AGE_DATA") == 0) 
		executer_age_data(argv[2]);
	*/
	if (strcmp(argv[1], "CRASH_DATA") == 0) 
		executer_crash_data(argv[2]);
	
	
	do {
		choix = afficherMenu();
        switch (choix) {
            /*case 1:
                executer_annee_data(argv[2]);
                break;
            case 2:
                executer_age_data(argv[2]);
                break;*/
            case 3:
                executer_crash_data(argv[2]);
                break;
            case 0:
                printf("Au revoir !\n");
                break;
        }

        if (choix != 0) {
            printf("\nAppuyez sur Entree pour revenir au menu...\n");
            viderBuffer();
            choix = -1;
        }
    } while (choix != 0);
	return 0;
}
