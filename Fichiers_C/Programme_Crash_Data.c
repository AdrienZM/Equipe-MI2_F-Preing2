#include "Fonctions.h"

int executer_crash_data(char *nom_fichier) {
	/*Fonction qui execute le mode crash data : 
	- créer un AVL où chaque noeud est un accident
	- demande à l'utilisateur de saisir une année et iun identifiant pour accéder à un accident
	- vérifie qu'il existe
	-- si oui, affiche toutes les informations liées à cet accident
	-- si non, affiche un message sur sa non existence
	- demande à l'utilisateur s'il veut regarder un autre accident*/
	
    Stats n;
    int h;
    AVL* a = NULL;
    FILE* f = fopen(nom_fichier, "r");
    
    if (f == NULL) {
        printf("Le fichier de données n'existe pas.\n");
        exit(1);
    }
    
    char ligne[1024];
    if (fgets(ligne, sizeof(ligne), f) == NULL) { //ignore la première ligne
        printf("Fichier vide\n");
        fclose(f);
        return 1;
    }
    
    //création de l'AVL
    while (fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &n.annee, &n.id_collision, &n.id_vehicule, &n.localisation, &n.type, &n.gravite, &n.genre, &n.annee_naissance, &n.but_trajet) == 9) {
        a = insertionAVL(a, n, &h);
    }
    
    fclose(f);
    int annee = -1, id = -1;
    char c = 'o';
    do {
    	do {
			printf("Saisir l'année (2005 - 2024) et l'id de l'accident : ");
			if (scanf("%d %d", &annee, &id) != 2) {
				printf("\nErreur de saisie. Réessayer.\n");
				viderBuffer();
				annee = -1;
				id = -1;
			}
			printf("\n");
    	} while (annee == -1 || id == -1);
    	
    	affichageAVL(a, annee, id);
    	printf("\nAutre accident ? Oui : o ; Non : n\n");
    	
    	do {
    		if (scanf(" %c", &c) != 1) {
				printf("\nErreur de saisie. Réessayer.\n");
				viderBuffer();
				c = 'a';
			}
    	} while (c == 'a');
    	
    } while (c == 'o');
    a = libererAVL(a);
    return 0;
}
