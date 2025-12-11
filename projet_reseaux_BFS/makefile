# Répertoires
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# Compilateur et flags
CC = gcc
CFLAGS = -Wall -Werror -I$(SRC_DIR) 
# -I$(SRC_DIR) permet de trouver bst.h facilement

# --- FICHIERS ---

# 1. La librairie commune (votre logique BST)
#    C'est le fichier qui ne contient PAS de main()
COMMON_SRCS = $(SRC_DIR)/bst.c
COMMON_OBJS = $(BUILD_DIR)/bst.o

# 2. Les points d'entrée (Fichiers contenant main())
UNIT_TEST_SRC = $(SRC_DIR)/test_bst.c
PERF_TEST_SRC = $(SRC_DIR)/perf_bst.c

# --- EXECUTABLES CIBLES ---
TARGET_UNIT = $(BIN_DIR)/test_unit
TARGET_PERF = $(BIN_DIR)/test_perf

.PHONY: all clean test_unit test_perf mkdirs

# Par défaut, on compile tout
all: mkdirs $(TARGET_UNIT) $(TARGET_PERF)

# Création des dossiers
mkdirs:
	@mkdir -p $(BIN_DIR)
	@mkdir -p $(BUILD_DIR)

# --- REGLES DE LINKING (Création des exécutables) ---

# 1. Programme Principal (lie main.o + bst.o)
$(TARGET_MAIN): $(COMMON_OBJS) $(BUILD_DIR)/main.o
	$(CC) $(CFLAGS) $^ -o $@
	@echo "Build Main App OK: $@"

# 2. Tests Unitaires (lie test_bst.o + bst.o)
$(TARGET_UNIT): $(COMMON_OBJS) $(BUILD_DIR)/test_bst.o
	$(CC) $(CFLAGS) $^ -o $@
	@echo "Build Unit Tests OK: $@"

# 3. Tests de Performance (lie perf_bst.o + bst.o)
$(TARGET_PERF): $(COMMON_OBJS) $(BUILD_DIR)/perf_bst.o
	$(CC) $(CFLAGS) $^ -o $@
	@echo "Build Perf Tests OK: $@"

# --- REGLE DE COMPILATION GENERIQUE (.c -> .o) ---
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# --- COMMANDES DE TEST ---

# Lancer les tests unitaires
run_unit: $(TARGET_UNIT)
	@echo "\n--- Lancement des Tests Unitaires ---"
	./$(TARGET_UNIT)

# Lancer les tests de performance
run_perf: $(TARGET_PERF)
	@echo "\n--- Lancement des Tests de Performance ---"
	./$(TARGET_PERF)

# Tout nettoyer
clean:
	rm -rf $(BIN_DIR) $(BUILD_DIR)
