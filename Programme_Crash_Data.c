#include "Fonctions.h"

int main(){
    Stats n;
    int h;
    AVL* a = NULL;
    FILE* f = fopen("cy_crash_tech_small2_shuffled.txt", "r");
    if (f == NULL) {
        printf("Le fichier de données n'existe pas");
        exit(1);
    }
    char ligne[1024];
    if (fgets(ligne, sizeof(ligne), f) == NULL) {
        printf("Fichier vide\n");
        fclose(f);
        return 1;
    }
    while (fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &n.annee, &n.id_collision, &n.id_vehicule, &n.localisation, &n.type, &n.gravite, &n.genre, &n.annee_naissance, &n.but_trajet) == 9) {
        a = insertionAVL(a, n, &h);
    }
    fclose(f);
    affichage(a, 2005, 1);
    return 0;
}
