#include "Fonctions.h"

Liste *creerListe(Stats n) {
	Liste *nouveau = malloc(sizeof(Liste)); 
	if (nouveau == NULL) { 
		printf("Erreur.\n"); 
		exit(1); 
	}
	nouveau->d.conducteur_h = 0;
	nouveau->d.conducteur_f = 0;
	nouveau->d.conducteur_a = 0;
	
	nouveau->d.passager_h = 0;
	nouveau->d.passager_f = 0;
	nouveau->d.passager_a = 0;
	
	nouveau->d.pieton_h = 0;
	nouveau->d.pieton_f = 0;
	nouveau->d.pieton_a = 0;
	
	nouveau->age = n.annee - n.annee_naissance;
	nouveau->suivant = NULL; 
	return nouveau ; 
}

Liste* AjoutDonnees(Liste *liste, Stats n) {
    if (liste == NULL)
        liste = creerListe(n);
    switch(n.genre) {
	    case 0 : 
	        switch(n.type) {
	            case 1 : liste->d.conducteur_a ++ ; break;
	            case 2 : liste->d.passager_a ++ ; break;
	            case 3 : liste->d.pieton_a ++ ; break;
	        }
	        break;
	    case 1 : 
	        switch(n.type) {
	            case 1 : liste->d.conducteur_h ++ ; break;
	            case 2 : liste->d.passager_h ++ ; break;
	            case 3 : liste->d.pieton_h ++ ; break;
	        }
	        break; 
	    case 2 : 
	        switch(n.type) {
	            case 1 : liste->d.conducteur_f ++ ; break;
	            case 2 : liste->d.passager_f ++ ; break;
	            case 3 : liste->d.pieton_f ++ ; break;
	        }
	        break;
	}
	return liste;
}

Liste* insertionListe(Liste *l, Stats n) {
    int a = n.annee - n.annee_naissance;
    if (l == NULL)
        return AjoutDonnees(l, n);

	else if (a < l->age) { //ajout au début
		Liste* nouveau = AjoutDonnees(NULL, n);
		nouveau->suivant = l;
		return nouveau;
	}
	else if (a == l->age) { //le véhicule recherché est le premier de la liste
		l = AjoutDonnees(l, n);
		return l;
	}
	else {
		Liste* t = l;
		while (t->suivant != NULL && t->suivant->age < a)
			t = t->suivant;
			
		if (t->suivant == NULL) //ajout à la fin
			t->suivant = AjoutDonnees(t->suivant, n);
		
		else if (t->suivant->age > a) { //ajout au milieu
			Liste *tmp = AjoutDonnees(NULL, n);
			tmp->suivant = t->suivant;
			t->suivant = tmp;
		}
		else 
		    t->suivant = AjoutDonnees(t->suivant, n); //ajout à un âge déjà créer
	}
	return l;
}	 

void afficherListe(Liste* l) {
	if (l != NULL){ 
		printf("\n age : %d \n" , l->age );
		printf("Conducteur : \n - %d hommes\n - %d femmes\n - %d autres\n", l->d.conducteur_h, l->d.conducteur_f, l->d.conducteur_a);
		printf("Passager : \n - %d hommes\n - %d femmes\n - %d autres\n", l->d.passager_h, l->d.passager_f, l->d.passager_a);
		printf("Piéton : \n - %d hommes\n - %d femmes\n - %d autres\n", l->d.pieton_h, l->d.pieton_f, l->d.pieton_a);
		afficherListe(l->suivant);
	}
}

void libererListe(Liste* l) {
	if (l != NULL) {
		Liste* l1 = l;
		l = l->suivant;
		free(l1);
		libererListe(l);
	}
}

int executer_age_data(char *nom_fichier) {
	FILE *fichier = fopen("cy_crash_tech_small2_shuffled.txt", "r"); 
	
	if (fichier == NULL) { 
		printf ("Erreur d'ouverture de fichier .\n"); 
		return 0;
	}
	
	char ligne [512];
	fgets(ligne, sizeof(ligne),fichier);
	Stats lecture;

	Liste* liste = NULL;
	while (fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &lecture.annee, &lecture.id_collision, &lecture.id_vehicule, &lecture.localisation, &lecture.type, &lecture.gravite, &lecture.genre, &lecture.annee_naissance, &lecture.but_trajet) == 9) {
		liste = insertionListe(liste, lecture);
	}
	afficherListe(liste);
	fclose(fichier);
	libererListe(liste);
	return 1;
}
