#include "Fonctions.h"

Liste* insertionListe(Liste *l, Stats n) {
	/*Fonction qui permet d'ajouter les données de n au bon chainon âge de la liste chainée (le créer si besoin)*/
    int a = n.annee - n.annee_naissance;
    if (n.annee_naissance < 1800)
    	return l;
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

Victime* insertionVictime(Victime* v, Stats n) { 
	/*Fonction qui permet d'insérer une victime à la fin d'une liste chainée*/
    Victime *nouveau = creerVictime(n);
	if (v == NULL) 
		v = nouveau;
	else
        nouveau->next = v;
	return nouveau;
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

AVL* insertionAVL(AVL* a, Stats n, int* h) {
	/*Fonction d'insérer une victime d'un accident de la route dans le véhicule correspondant du noeud correspondant ou d'en créer (noeud / véhicule) si besoin*/
	if (a == NULL) {
		*h = 1; 
		return creerAVL(n);
	}
	else if (n.annee < a->annee || (n.annee == a->annee && n.id_collision < a->id_collision)) {
		a->g = insertionAVL(a->g, n, h);
		*h = -*h;
	}
	else if (n.annee > a->annee || (n.annee == a->annee && n.id_collision > a->id_collision)) 
		a->d = insertionAVL(a->d, n, h);
	else {
		*h = 0; 
		a->vehicules = insertionVehicule(a->vehicules, n);
		return a;
	}
	if (*h != 0) {
		a->eq += *h;
		a = equilibrage(a);
		if (a->eq == 0)
			*h = 0;
		else if (a->eq == 1 || a->eq == -1)
			*h = 1;
	}
	return a;
}
