#ifndef STRUCTURE_H
#define STRUCTURE_H

typedef struct vict {
	int type, gravite, genre, age;
	struct vict *next;
} Victime;

typedef struct vehi {
	Victime *victimes; 
	int id_vehicule, but_trajet;
	struct vehi *next;
} Vehicule;

typedef struct arbre {
	Vehicule *vehicules;
	int eq, annee, id_collision;
	struct arbre *g, *d;
} AVL;

typedef struct {
	int annee, id_collision, id_vehicule, localisation, type, gravite, genre, annee_naissance, but_trajet;
} Stats;

#endif
