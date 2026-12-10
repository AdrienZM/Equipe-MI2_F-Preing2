#include "Fonctions.h"

void libererListe(Liste* l) {
	/*Fonction qui permet de libérer la mémoire allouée dynamiquement d'une liste chainée*/
	if (l != NULL) {
		Liste* l1 = l;
		l = l->suivant;
		free(l1);
		libererListe(l);
	}
}

Victime* libererVictime(Victime* v) { 
	/*Fonction qui permet de supprimer toutes les victimes dans une liste chainée*/
	while (v != NULL) {
        Victime* t = v->next;
        free(v);
        v = t;
    }
    return NULL;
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

AVL* libererAVL(AVL* a) {
	/*Fonction qui permet de libérer tous les véhicules et les victimes de tous les accidents (ordre : victimes -> véhicules -> accident)*/
	if (a == NULL)
		return a;
	a->g = libererAVL(a->g);
	a->d = libererAVL(a->d);
	a->vehicules = libererVehicule(a->vehicules);
	free(a);
	return NULL;
}
