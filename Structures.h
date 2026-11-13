#ifndef STRUCTURE_H
#define STRUCTURE_H

typedef struct vict {
	int nb; // changer quand on aura le sujet
	struct vict *next;
} Victime;

typedef struct vehi {
	Victime victimes; // changer quand on aura le sujet
	struct vehi *next;
} Vehicule;

typedef struct arbre {
	Vehicule vehicules; // changer quand on aura le sujet
	int eq;
	char cle[20];
	struct arbre *g, *d;
} AVL;

#endif
