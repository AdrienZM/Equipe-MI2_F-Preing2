#include "Fonctions.h"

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

Vehicule* insertionVehicule(Vehicule* liste, Stats n) { 
	/*Fonction qui permet d'insérer un véhicule dans une liste chainée de véhicules à sa bonne place (triée par ordre croissant)*/
	
	if (liste == NULL) 
		liste = creerVehicule(n); 
	
	else if (n.id_vehicule < liste->id_vehicule) { //insertion début
		Vehicule* nouveau = creerVehicule(n);
		nouveau->next = liste;
		return nouveau;
	}
	
	else if (n.id_vehicule == liste->id_vehicule) { //le véhicule recherché est le premier de la liste
		liste->victimes = insertionVictime(liste->victimes, n);
		return liste;
	}
	
	else {
		Vehicule* t = liste;
		while (t->next != NULL && t->next->id_vehicule < n.id_vehicule)
			t = t->next;
			
		if (t->next == NULL) //le véhicule n'existe pas
			t->next = creerVehicule(n);
		
		else if (t->next->id_vehicule > n.id_vehicule) { //le véhicule recherché est dans la liste
			Vehicule *tmp = creerVehicule(n);
			tmp->next = t->next;
			t->next = tmp;
		}
		
		else //le véhicule recherché est le dernier
			t->next->victimes = insertionVictime(t->next->victimes, n); 
	}
	return liste;
}

Vehicule* libererVehicule(Vehicule* liste) { 
	/*Fonction qui permet de libérer tous les véhicules d'un accident et ses victimes*/
	while (liste != NULL) {
	    Vehicule* t = liste;
	    liste = liste->next;
	    t->victimes = libererVictime(t->victimes);
	    free(t);
	}
	return NULL;
}
