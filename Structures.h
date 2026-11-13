#ifndef STRUCTURE_H
#define STRUCTURE_H

typedef struct l1 {
	int nb; // changer quand on aura le sujet
	struct l1 *next, *back;
} Victime;

typedef struct l2 {
	Liste1 L; // changer quand on aura le sujet
	struct l2 *next, *back;
} Vehicule;

typedef struct arbre {
	Liste2 liste; // changer quand on aura le sujet
	int eq;
	struct arbre *g, *d;
} AVL;

#endif
