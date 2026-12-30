# 1. Le compilateur à utiliser (GCC)
CC = gcc

# 2. Les options de compilation
# -Wall -Wextra : Affiche tous les avertissements (très utile pour debug)
CFLAGS = -Wall -Wextra

# 3. Le nom de ton exécutable final (tu peux le changer)
EXEC = huffman_V2

# 4. Liste de tes fichiers sources
SRC = main.c huffman.c tas_min.c

# --- RÈGLES ---

# Règle par défaut : ce qui se lance quand tu tapes juste 'make'
all: $(EXEC)

# Règle pour créer l'exécutable
$(EXEC): $(SRC)
	$(CC) $(CFLAGS) -o $(EXEC) $(SRC)

# Règle de nettoyage (pour supprimer l'exécutable et recommencer à zéro)
# Note : Sur Windows (PowerShell/CMD), remplace 'rm -f' par 'del'
clean:
	rm -f $(EXEC) *.o