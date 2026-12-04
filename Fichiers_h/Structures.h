#ifndef STRUCTURE_H
#define STRUCTURE_H

typedef struct {
	/*Structure contenant le nombre total de différentes valeurs pour chaque âge*/
    int conducteur_h, conducteur_f, conducteur_a; //le nombre total de conducteurs masculin, féminin et autres
    int passager_h, passager_f, passager_a; //le nombre total de passagers masculin, féminin et autres
    int pieton_h, pieton_f, pieton_a; //le nombre total de piétons masculin, féminin et autres
} Donnees;

typedef struct liste {
	/*Chainon représenté par un âge et contenant un attribut données et le suivant dans la liste chainée*/
    Donnees d;
    int age;
	struct liste *suivant;
} Liste;

typedef struct vict {
	/*Chainon représentant une victime d'un accident de la route contenant les informations : le type de personne (conducteur (1), passager (2), piéton (3)), la gravité de la blessure (indemne (1), mort (2), blessé léger (3), blessé grave (4)), le genre (homme (1), femme (2), autre (3)) et l'âge de la victime ; ainsi qu'un pointeur sur la victime suivante*/
	int type, gravite, genre, age;
	struct vict *next;
} Victime;

typedef struct vehi {
	/*Chainon représentant un véhicule d'un accident de la route contenant les informations : une liste de victimes liée à ce véhicule, l'id du véhicule et le but du trajet du véhicule ; ainsi qu'un pointeur sur le véhicule suivant*/
	Victime *victimes; 
	int id_vehicule, but_trajet;
	struct vehi *next;
} Vehicule;

typedef struct arbre {
	/*Chainon représentant un accident de la route contenant les informations : une liste de véhicule liés à l'accident, un facteur d'équilibre, l'année de l'accident et son id ; ainsi que deux pointeurs sur deux autres accidents*/
	Vehicule *vehicules;
	int eq, annee, id_collision;
	struct arbre *g, *d;
} AVL;

typedef struct {
	/*Structure permettant de récupérer les stats d'un fichier csv sous format 9 int*/
	int annee, id_collision, id_vehicule, localisation, type, gravite, genre, annee_naissance, but_trajet;
} Stats;

#endif
