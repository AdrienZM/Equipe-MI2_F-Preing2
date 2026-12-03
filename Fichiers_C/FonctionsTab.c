#include "Fonctions.h"

int choixAnnee() {
	int nb = 0, secu = 0;
	for(int j = 0 ; j < 3 ; j++) {
		for(int i = 0 ; i < 41 ; i++) {
			if (j == 0) {
				if (i == 0)
					printf("\n┏");
				else if (i == 40)
					printf("┓\n");
				else if (i % 2 == 1)
					printf("━━━━");
				else if (i % 2 == 0)
					printf("┳");
			}
				
			else if (j == 2) {
				if (i == 0)
					printf("\n┗");
				else if (i == 40)
					printf("┛\n");
				else if (i % 2 == 1)
					printf("━━━━");
				else if (i % 2 == 0)
					printf("┻");
			}
				
			else if (j == 1) {
				if (i % 2 == 0)
					printf("┃");
				else
					printf("%d", 2005+(i/2));
			}
		}
	}
	
	printf("\n Entrez l'année (2005 - 2024) dont vous souhaitez consulter les statistiques : ");
	do {
		if ((scanf("%d", &nb) != 1) || nb < 2005 || nb > 2024) {
			secu = 1;	//force la condition de rentrer de la boucle while
			printf("Une erreur c'est produite, vérifiez bien que la valeur entrée est une année comprise entre 2005 et 2024 inclu.\n Veulliez recommencer : ");
		}
			
		else 
			secu = 0;
		viderBuffer();
	} while (secu == 1);
	return nb;
}

char menuTab() {
	char var;
	int secu = 0;
	printf("Souhaitez vous consulter les statistiques d'une année ? Oui : o ; Non : n\n");
	do{
		if ((scanf(" %c", &var) != 1) || (var != 'o' && var != 'n')) {
			secu = 1;
			printf("Une erreur c'est produite, vérifiez bien que la valeur entrée est une année comprise entre 2005 et 2024 inclu.\n Veulliez recommencer : ");
		}
			
		else {
			if (var >= 'A' && var <= 'Z')
				var += 'a' - 'A';
			secu = 0;
		}
		
		viderBuffer();
	} while (secu == 1);
	return var;		
}

void afficheTabStats(int tab[20][5], int an) {
	printf("\n En %d, il y a eu %d accident(s), qui ont tué %d personne(s), %d ont été blessé gravement, %d légerment, et %d sont indemne.\n\n", 
		an+2005, tab[an][0], tab[an][2],tab[an][3], tab[an][4], tab[an][1]);
}

int existe(FILE* f, int annee, int id) {
    int a, b; //annee, id
    while(fscanf(f, "%d %d", &a, &b) == 2) {
        if (a == annee && b == id)
            return 1;
    }
    return 0;
}

int executer_annee_data(char *nom_fichier) {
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
	for (int i = 0 ; i < 20 ; i++) {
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
	int an = 0;
	do {
		an = choixAnnee();
		afficheTabStats(tab, an - 2005);
	} while(menuTab() == 'o');
	fclose(f);
	fclose(fichier);
	return 1;
}
