# Makefile para los programas en C bajo Linux
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGETS = listar_a_archivo buscar_por_tamano buscar_por_usuario
OUTPUT_FILE = listado_archivos.txt

all: $(TARGETS)

listar_a_archivo: listar_a_archivo.c
	$(CC) $(CFLAGS) -o $@ $<

buscar_por_tamano: buscar_por_tamano.c
	$(CC) $(CFLAGS) -o $@ $<

buscar_por_usuario: buscar_por_usuario.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS) $(OUTPUT_FILE)

test: all
	@echo "\n=== EJECUTANDO PRUEBAS ==="
	@echo "1. Probando listar_a_archivo en directorio actual..."
	@./listar_a_archivo . 2>/dev/null && echo "✓ Archivo $(OUTPUT_FILE) creado" || echo "✗ Error"
	@echo ""
	@echo "2. Probando buscar_por_tamano..."
	@./buscar_por_tamano . 0 10000 2>/dev/null | head -5
	@echo ""
	@echo "3. Probando buscar_por_usuario..."
	@./buscar_por_usuario . $(shell id -u) 2>/dev/null | head -5

help:
	@echo "Opciones disponibles:"
	@echo "  make all     - Compila todos los programas"
	@echo "  make clean   - Elimina ejecutables y archivos generados"
	@echo "  make test    - Ejecuta pruebas básicas"
	@echo "  make help    - Muestra esta ayuda"

.PHONY: all clean test help