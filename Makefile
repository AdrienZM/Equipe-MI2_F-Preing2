# Nom de l'exécutable
TARGET = Crash_Tech_exe

# Compilateur + bibliothèques
CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lm

# Liste des fichiers sources
SRCS = Programme.c FonctionsVictimes.c FonctionsVehicules.c FonctionsAVL.c Programme_Crash_Data.c

# Liste des fichiers objets (générée automatiquement à partir des SRCS)
OBJS = $(SRCS:.c=.o)

# Règle par défaut : compile le projet
all: $(TARGET)

# Liaison des objets pour créer l'exécutable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

# Compilation des fichiers sources en fichiers objets
%.o: %.c Structures.h Fonctions.h
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des fichiers objets uniquement
clean:
	rm -f $(OBJS)

# Nettoyage complet (objets + exécutable)
fclean: clean
	rm -f $(TARGET)

# Recompiler de zéro
re: fclean all

.PHONY: all clean fclean re
