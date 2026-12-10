#include "Fonctions.h"

Liste *creerListe(Stats n) {
	/*Fonction qui permet de créer dynamiquement et d'initialiser un chainon d'une liste chainée*/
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
	/*Fonction qui permet de mettre à jour les données d'un chainon liste*/
    if (liste == NULL)
        liste = creerListe(n);
    switch(n.genre) {
	    default : 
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

Victime* creerVictime(Stats n) {
	/*Fonction qui permet la création d'une liste chainée contenant les informations d'une victime (age, type, genre et gravité)*/
	Victime* v = malloc(sizeof(Victime));
	if (v == NULL) {
		printf("Malloc corrompu creerVictime\n");
		exit(99);
	}
	v->age = n.annee - n.annee_naissance;
	v->type = n.type;
	v->genre = n.genre;
	v->gravite = n.gravite;
	v->next = NULL;
	return v;
}

Vehicule* creerVehicule(Stats n) {
	/*Fonction qui permet la création d'une liste de véhicules qui permet d'initialiser ses valeurs et contient une liste chainée de victimes*/
	
	Vehicule* liste = malloc(sizeof(Vehicule));
	if (liste == NULL) {
		printf("Malloc corrompu creerVehicule\n");
		exit(99);
	}
	liste->but_trajet = n.but_trajet;
	liste->id_vehicule = n.id_vehicule;
	liste->victimes = creerVictime(n);
	liste->next = NULL;
	return liste;
}

AVL* creerAVL(Stats n) { 
	/*Fonction qui permet la création d'un noeud d'un AVL identifié par son année et son id_collision et contenant une liste chainée de véhicule contenant une liste chainée de victimes*/
	AVL* a = malloc(sizeof(AVL));
	if (a == NULL) {
		printf("Malloc corrompu creerAVL\n");
		exit(99);
	}
	a->annee = n.annee;
	a->id_collision = n.id_collision;
	a->vehicules = creerVehicule(n);
	a->eq = 0;
	a->g = NULL;
	a->d = NULL;
	return a;
}
