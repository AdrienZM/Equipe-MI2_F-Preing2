#include "Fonctions.h"

void viderBuffer() {
    int c;
	while((c = getchar()) != '\n' && c != EOF);
}

int afficherMenu() {
    int choix = -1;
	printf("Souhaitez - vous essayer un autre mode ? \n Oui : 1 ; Non : 0\n");
	while (choix < 0 || choix > 1) {
        if ((scanf("%d", &choix) != 1) || choix < 0 || choix > 1) {
        	printf("Mauvaise saisie.\n");
            choix = -1;
        }
        viderBuffer();
    }
	
    if (choix == 1) {
    	do {
		    printf("\033[2J\033[H");

		    printf("=============================\n");
		    printf("         Crash Tech          \n");
		    printf("=============================\n\n");

		    printf("1. Mode Year Data\n");
		    printf("2. Mode Age Data\n");
		    printf("3. Mode Crash Data\n");
		    printf("0. Quitter\n\n");

		    printf("Votre choix : ");

		    if (scanf("%d", &choix) != 1) {
		        printf("\nMauvaise saisie.\n");
		        choix = -1;
		    }
		    viderBuffer();
    	} while (choix < 0 || choix > 3);
    }
    return choix;
}
