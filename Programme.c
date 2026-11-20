#include "Fonctions.h"

int main(int argc, char *argv[]) {
	if (argc < 3) {
        printf("Usage : Nom_executable MODE fichier.csv\n");
        return 1;
    }
	if (strcmp(argv[1], "YEAR_DATA") == 0) { 
		return executer_annee_data(argv[2]));
	}
	if (strcmp(argv[1], "AGE_DATA") == 0) { 
		return ;
	}
	if (strcmp(argv[1], "CRASH_DATA") == 0) { 
		return executer_crash_data(argv[2]);
	}
	return 0;
}
