# =============================================================
# Makefile - Simulateur d'Ordonnancement de Processus
# Auteurs : Arslane, Douaa, Yanis
# =============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -g -Iinclude
SRC_DIR = src
OBJ_DIR = obj
BIN     = simulateur

# Trouver automatiquement tous les fichiers .c dans src/
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# ── Cible principale ──────────────────────────────────────────
all: $(OBJ_DIR) $(BIN)
	@echo "✓ Compilation reussie : ./$(BIN)"

# Creer le dossier obj/ si il n'existe pas
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compiler l'executable final
$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $(BIN)

# Compiler chaque .c en .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# ── Documentation Doxygen ─────────────────────────────────────
doc:
	doxygen Doxyfile
	@echo "✓ Documentation generee dans doc/html/index.html"

# ── Installation ──────────────────────────────────────────────
install: $(BIN)
	@if [ -w /usr/local/bin ]; then \
		cp $(BIN) /usr/local/bin/; \
		echo "✓ Installe dans /usr/local/bin/"; \
	else \
		mkdir -p $(HOME)/.local/bin; \
		cp $(BIN) $(HOME)/.local/bin/; \
		echo "✓ Installe dans $(HOME)/.local/bin/"; \
	fi

# ── Tests ─────────────────────────────────────────────────────
test: $(BIN)
	@echo "\n=== Test FIFO ==="
	./$(BIN) -f tests/test1.txt -a fifo
	@echo "\n=== Test SJF ==="
	./$(BIN) -f tests/test1.txt -a sjf
	@echo "\n=== Test SJRF ==="
	./$(BIN) -f tests/test1.txt -a sjrf
	@echo "\n=== Test RR quantum=4 ==="
	./$(BIN) -f tests/test1.txt -a rr -q 4

# ── Nettoyage ─────────────────────────────────────────────────
clean:
	rm -rf $(OBJ_DIR) $(BIN) *.csv
	@echo "✓ Nettoye"

cleanall: clean
	rm -rf doc/html doc/latex

.PHONY: all doc install test clean cleanall
