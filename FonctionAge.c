#include <stdio.h>
#include "Structures.h"
#include "Fonctions.h"

typedef struct liste {
	struct liste *suivant ; 
	int age ; 
	int nb[3][3] ; // genre 1=masculin  2=féminin 0=autres et types  1=passager,  2= piéton , 0=conducteur 
} Liste ; 

Liste *creerListe(int a ) {
	Liste *nouveau = malloc(sizeof(Liste)); 
	if (nouveau == NULL) { 
		printf("Erreur.\n"); 
		exit(1); 
	}
	
	for (int i = 0 ; i < 3 ; i++) 
		for (int j = 0 ; j < 3 ; j++) 
			nouveau->nb[i][j] = 0;
	nouveau->age = a;
	nouveau->suivant = NULL; 
	return nouveau ; 
}


Liste * rechercheAge(Liste*l, int valeur ) {
	if (l == NULL)
		return NULL;
	if (l->age == valeur) 
		return l;
	else {
		l = l->suivant;
		return rechercheAge(l, valeur); 
	}
}

void freeListe(Liste*l) {
	if (l != NULL) {
		Liste*l1 = l->suivant ; 
		free(l); 
		freeListe(l1); 
	}
}

Liste *AjouterAge(Liste *l, int a) {
	if (rechercheAge(l, a) != NULL)
		return l;
	
	Liste *nouveau = creerListe (a); 
	if (l == NULL)
		return nouveau ;
	Liste *l1 = l ; 
	Liste *l2 = l ;
	
	while (l1 != NULL) {
		if (l1->age > a) {
			nouveau->suivant = l1; 
			return nouveau ; 
		}	
		if (l1->suivant == NULL) {
			l1->suivant = nouveau ;
			return l; 
		}
		l2 = l1->suivant ;
		if (l2->age > a) {
			l1->suivant = nouveau;
			nouveau->suivant = l2;
			return l; 
		}
		l1 = l1->suivant ;
	}
}	 

void afficheTab(Liste*l) {
	if (l != NULL){ 
		printf("\n age : %d \n" , l->age ); 
		for (int i = 0 ; i < 3 ; i++) { 
			for (int j = 0 ; j < 3 ; j++) { 
				printf( "%d ", l->nb[i][j]); 
			}
			printf("\n");
		}
		afficheTab(l->suivant);
	}
}

int executer_age_data(char *nom_fichier) {
	Liste *l = NULL;
	FILE *fichier = fopen (nom_fichier, "r"); 
	
	if(fichier == NULL){ 
		printf ("Erreur d'ouverture de fichier .\n"); 
		return 0;
	}
	
	char ligne [512]; 
	
	fgets(ligne, sizeof(ligne),fichier );
	
	Stats lecture;

	int a;
	Liste*l1 = NULL;
	int i, j;
	while (fscanf(fichier , "%d;%d;%d;%d;%d;%d;%d;%d;%d",  &lecture.annee, &lecture.id_collision, &lecture.id_vehicule, &lecture.localisation, &lecture.type, &lecture.gravite, &lecture.genre, &lecture.annee_naissance, &lecture.but_trajet)==9){
		
		a = lecture.annee-lecture.annee_naissance;
		l = AjouterAge(l,a);
		l1 = rechercheAge(l,a);
		
		//selectionne le genre
		i = lecture.genre; 
		if (i != 1 && i != 2)
			i = 0;
		j = lecture.type -1; 
		if (j > 2 || j < 0 || i > 2 || i < 0) { 
			printf("Erreur.\n"); 
			exit(2); 
		}
		l1->nb[i][j]++;	
	}
	return 1;
}

    
