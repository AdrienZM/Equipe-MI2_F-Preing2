#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fonctions.h"

Vehicule* creerVehicule(int n) { //A voir en fonction du sujet
	/*Fonction qui permet la création d'une liste chainée qui contient une liste chainée*/
	
	Vehicule* liste = malloc(sizeof(Vehicule));
	if (liste == NULL) {
		printf("Malloc corrompu creerVehicule\n");
		exit(99);
	}
	liste->L = creerVictime(n); //A voir en fonction du sujet
	liste->next = NULL;
	return liste;
}

Vehicule* insertionVehicule(Vehicule* liste, int n) { //type de n en fonction du sujet
	/*Fonction qui permet d'insérer    un entier    dans une liste chainée qui contient une liste chainée*/
	
	if (liste == NULL) 
		liste = creerVehicule(n); //A voir en fonction du sujet
	else {
		Vehicule* t = liste, *nouveau = creerVehicule(n); //A voir en fonction du sujet
		while (t->next != NULL)
			t = t->next;
		t->next = nouveau;
	}
	return liste;
}

Vehicule* libererVehicule(Vehicule* liste) { 
	/*Fonction qui permet de libérer un véhicule et ses victimes*/

	if (liste == NULL) {
		printf("Liste vide, impossible de supprimer (freeVehicule)\n");
		return liste;
	}
	Vehicule* t = liste;
	while (t->victimes != NULL) 
		t->victimes = libererVictime(t->victimes);
	liste = liste->next;
	free(t);
	return liste;
}
