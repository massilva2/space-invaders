# # 1. Variables
# TARGET = space_invaders
# CC = gcc
# CFLAGS = -Wall -Wextra -I./include
# LDFLAGS = -lncurses
# OBJ_DIR = build

# # 2. Fichiers
# SRCS = $(wildcard src/*.c)
# OBJS = $(SRCS:src/%.c=$(OBJ_DIR)/%.o)

# # 3. Règle principale (Compilation finale)
# all: $(TARGET)
# $(TARGET): $(OBJ_DIR) $(OBJS)
# 	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# # 4. Règle pour créer les fichiers .o
# $(OBJ_DIR)/%.o: src/%.c
# 	$(CC) $(CFLAGS) -c $< -o $@

# # 5. Créer le dossier build s'il n'existe pas
# $(OBJ_DIR):
# 	mkdir -p $(OBJ_DIR)

# # 6. Utilitaires
# clean:
# 	rm -rf $(OBJ_DIR) $(TARGET)

# run: $(TARGET)
# 	./$(TARGET)
# # Règle pour lancer Valgrind
# valgrind: all
# 	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)
# ==========================================
# 1. VARIABLES ET CONFIGURATION
# ==========================================
TARGET = space_invaders
CC = gcc
CFLAGS = -Wall -Wextra -I./include
# On lie à la fois ncurses et SDL2 pour que les deux modes fonctionnent
LDFLAGS = -lncurses -lSDL2 -lSDL2_image -lm

OBJ_DIR = build
SRC_DIR = src

# Détection des fichiers sources
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# ==========================================
# 2. CIBLES PRINCIPALES
# ==========================================

# Règle par défaut : compile tout le projet
all: $(TARGET)

$(TARGET): $(OBJ_DIR) $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Compilation des fichiers objets (.o)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Création du dossier build s'il n'existe pas
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# ==========================================
# 3. CIBLES D'EXÉCUTION (RUN)
# ==========================================

# Lance le jeu et l'utilisateur choisira dans le menu (ou via argument si géré)
run: all
	./$(TARGET)

# Cibles spécifiques demandées par votre livrable
run-ncurses: all
	./$(TARGET) --ncurses

run-sdl: all
	./$(TARGET) --sdl

# ==========================================
# 4. UTILITAIRES ET TESTS
# ==========================================

# Nettoyage des fichiers temporaires et de l'exécutable
clean:
	rm -rf $(OBJ_DIR) $(TARGET)

# Analyse de mémoire avec Valgrind
valgrind: all
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET)

# Déclaration des cibles qui ne sont pas des fichiers
.PHONY: all clean run run-ncurses run-sdl valgrind