# Makefile pour SchedSim

# Variables
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = bin/schedsim.exe
SRC_DIR = src
BIN_DIR = bin
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/module_data.c $(SRC_DIR)/module_database.c $(SRC_DIR)/module_simulation.c
OBJS = $(BIN_DIR)/main.o $(BIN_DIR)/module_data.o $(BIN_DIR)/module_database.o $(BIN_DIR)/module_simulation.o)

.PHONY: all clean run debug help

# Créer le dossier bin s'il n'existe pas
$(shell mkdir -p $(BIN_DIR))

# Règle principale
all: $(TARGET)

# Création de l'exécutable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compilation des fichiers objets
$(BIN_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f $(BIN_DIR)/*.o $(TARGET)

# Exécution
run: $(TARGET)
	./$(TARGET)

# Exécution avec arguments
test: $(TARGET)
	./$(TARGET) 5

# Debug
debug: CFLAGS += -DDEBUG -O0
debug: $(TARGET)

# Aide
help:
	@echo "Commandes disponibles:"
	@echo "  make all     : Compile le projet"
	@echo "  make clean   : Nettoie les fichiers compilés"
	@echo "  make run     : Exécute le programme"
	@echo "  make test    : Exécute avec 5 tâches générées"
	@echo "  make debug   : Compile avec les flags de debug"
	@echo "  make help    : Affiche cette aide"