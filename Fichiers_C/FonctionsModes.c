#include "Fonctions.h"

int executer_annee_data(char *nom_fichier) {
	/*Fonction exécutant le mode YEAR_DATA : 
	- initialise un tableau à 2 dimensions à 0 
	-- 1er tableau pour les années : 2005 - 2024
	-- 2e tableau : 1ère case pour le nombre d'accidents dans l'année, 2e - 5e case : nombre de personnes indemnes, mortes, blessées légèrement, sévèrement
	- demande à l'utilisateur l'année qu'il veut consulter
	- affiche les données de l'année
	- demande à l'utilisateur s'il veut consulter une autre années
	-- si oui, recommence depuis affiche les données
	-- sinon, quitte le programme*/
	
	int tab[20][5];
	// Ouvrir le fichier CSV
    FILE *fichier = fopen(nom_fichier, "r");
    FILE *f = fopen("fichier_id.txt", "w");
    if (fichier == NULL) {
        printf("Erreur ouverture fichier\n");
        exit(1);
    }
	
    char ligne[512];
    // Ignorer la première ligne (en-têtes)
    fgets(ligne, sizeof(ligne), fichier);
	
	//Initialiser le tableau à 0
	for (int i = 0 ; i < 20 ; i++){
		for (int j = 0 ; j < 5 ; j++) {
			tab[i][j] = 0;
		}
	}
	
	Stats lecture;
	while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &lecture.annee, &lecture.id_collision, 
		&lecture.id_vehicule, &lecture.localisation, &lecture.type, &lecture.gravite, 
		&lecture.genre, &lecture.annee_naissance, &lecture.but_trajet) == 9) {
	    
		if (existe(f, lecture.annee, lecture.id_collision) == 0) {
		    fprintf(f, "%d %d\n", lecture.annee, lecture.id_collision);
		    tab[lecture.annee-2005][0] ++;
		}
		tab[lecture.annee-2005][lecture.gravite]++;
	}
	//fin du remplissage du tableau
	int an = 0;
	char c;
	do {
		an = choixAnnee();
		afficheTabStats(tab, an - 2005);
		printf("Souhaitez - vous consulter une autre année ? Oui : 'o' ; Non : 'n'\n");
		do {
			if (scanf(" %c", &c) != 1 || (c != 'o' && c != 'n')) {
				printf("Erreur. Mauvaise saisie.\n");
				c = 'a';
			}
			viderBuffer();
		} while (c == 'a');
	} while(c == 'o');
	fclose(f);
	fclose(fichier);
	return 1;
}

int executer_age_data(char *nom_fichier) {
	/*Fonction qui exécute le mode AGE_DATA : 
	- créer une liste où un chainon représente un âge
	- demande à l'utilisateur quelle statistiques il veut consulter
	- demande à l'utilisateur s'il veut utiliser un filtre
	-- si oui, demande quel filtre utiliser
	- affiche les données pour tous les âges
	- libère la liste et quitte le programme*/
	
	FILE *fichier = fopen(nom_fichier, "r"); 
	
	if (fichier == NULL) { 
		printf ("Erreur d'ouverture de fichier .\n"); 
		return 0;
	}
	
	char ligne [512];
	fgets(ligne, sizeof(ligne),fichier);
	Stats lecture;
	
	Liste* liste = NULL;
	while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &lecture.annee, &lecture.id_collision, &lecture.id_vehicule, &lecture.localisation, &lecture.type, &lecture.gravite, &lecture.genre, &lecture.annee_naissance, &lecture.but_trajet) == 9) 
        liste = insertionListe(liste, lecture);
	
	//fin de la création de la liste chainée
	char c, choix;
	int genre = 0, type = 0, parametre = 0;
	
	printf("Quelles statistiques voulez-vous consulter ? Genre : 'g' ; Types de personnes : 't'\n");
	do {
		if (scanf(" %c", &choix) != 1) {
			printf("\nErreur de saisie. Réessayer.\n");
			viderBuffer();
			choix = 'e';
		}
		else if (choix != 'g' && choix != 't') {
			printf("Mauvaise saisie. Réessayer.\n");
			choix = 'e';
		}
		viderBuffer();
	} while (choix != 'g' && choix != 't');
	
	printf("Voulez - vous choisir un filtre ? Oui : 'o' ; Non : 'n'\n");
	do {
		if (scanf(" %c", &c) != 1) {
			printf("\nErreur de saisie. Réessayer.\n");
			viderBuffer();
			c = 'e';
		}
		else if (c != 'o' && c != 'n') {
			printf("Mauvaise saisie. Réessayer.\n");
			c = 'e';
		}
		viderBuffer();
	} while (c != 'o' && c != 'n');
	
	do {
		if (c == 'o') {
			printf("Avec quel fitre voulez-vous voir les données :\n");
			printf(" - Homme : 1\n - Femme : 2\n - Autre : 3\n - Conducteur : 4\n - Passager : 5\n - Piétons : 6\n");
			if (scanf("%d", &parametre) != 1) {
				printf("\nErreur de saisie. Réessayer.\n");
				viderBuffer();
				parametre = -1;
			}
			else if (parametre < 0 || parametre > 6) {
				printf("Mauvaise saisie. Réessayer.\n");
				parametre = -1;
			}
		}
	} while (parametre < 0 || parametre > 6);
	
	switch(parametre) {
	    case 1 : genre = 1 ; break;
	    case 2 : genre = 2 ; break;
	    case 3 : genre = 3 ; break;
	    case 4 : type = 1 ; break;
	    case 5 : type = 2 ; break;
	    case 6 : type = 3 ; break;
	}
	afficherListe(liste, choix, genre, type);
	fclose(fichier);
	libererListe(liste);
	return 1;
}

int executer_crash_data(char *nom_fichier) {
	/*Fonction qui execute le mode crash data : 
	- créer un AVL où chaque noeud est un accident
	- demande à l'utilisateur de saisir une année et un identifiant pour accéder à un accident
	- vérifie qu'il existe
	-- si oui, affiche toutes les informations liées à cet accident
	-- si non, affiche un message sur sa non existence
	- demande à l'utilisateur s'il veut regarder un autre accident
	-- si oui repare de la demande à l'utilisateur
	-- sinon, libère l'arbre et toutes les listes contenues dans les noeuds*/
	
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
			if (scanf("%d %d", &annee, &id) != 2 || (annee < 2005 || annee > 2024 || id < 1)) {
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
