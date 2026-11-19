#ifndef STRUCTURE_H
#define STRUCTURE_H

typedef struct vict {
	int type, severite, genre, age;
	struct vict *next;
} Victime;

typedef struct vehi {
	Victime victimes; 
	int id_vehicule, but_trajet;
	struct vehi *next;
} Vehicule;

typedef struct arbre {
	Vehicule vehicules;
	int eq;
	char cle[14]; //4 pour année et 9 pour id accident (jusqu'à 999 999 999)
	struct arbre *g, *d;
} AVL;

typedef struct {
	int id_vehicule, location, type, severite, genre, annee_naissance, but_trajet;
	char *annee, *id_collision;
} Stats;

#endif
