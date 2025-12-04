#!/bin/bash
echo "=== COMPILANDO TODOS LOS PROGRAMAS ==="
echo ""

# Programa 1: Listar archivos a fichero
echo "1. Compilando listar_a_archivo..."
gcc -Wall -std=c11 -o listar_a_archivo listar_a_archivo.c
if [ $? -eq 0 ]; then
    echo "   ✅ OK"
else
    echo "   ❌ Error"
fi

# Programa 2: Buscar por tamaño
echo ""
echo "2. Compilando buscar_por_tamano..."
gcc -Wall -std=c11 -o buscar_por_tamano buscar_por_tamano.c
if [ $? -eq 0 ]; then
    echo "   ✅ OK"
else
    echo "   ❌ Error"
fi

# Programa 3: Buscar por usuario (VERSIÓN SIMPLE)
echo ""
echo "3. Compilando buscar_por_usuario..."
gcc -Wall -std=c11 -o buscar_por_usuario buscar_por_usuario.c
if [ $? -eq 0 ]; then
    echo "   ✅ OK"
else
    echo "   ❌ Error"
    echo "   Probando compilación simple..."
    gcc -o buscar_por_usuario_simple buscar_por_usuario_simple.c 2>/dev/null && echo "   ✅ Versión simple compilada" || echo "   ❌ Error en versión simple"
fi

echo ""
echo "=== VERIFICANDO EJECUTABLES ==="
if [ -f "./listar_a_archivo" ]; then
    echo "✅ listar_a_archivo - LISTO"
    chmod +x listar_a_archivo
fi

if [ -f "./buscar_por_tamano" ]; then
    echo "✅ buscar_por_tamano - LISTO"
    chmod +x buscar_por_tamano
fi

if [ -f "./buscar_por_usuario" ]; then
    echo "✅ buscar_por_usuario - LISTO"
    chmod +x buscar_por_usuario
fi

echo ""
echo "=== EJEMPLOS DE USO ==="
echo "./listar_a_archivo ."
echo "./buscar_por_tamano . 100 10000"
echo "./buscar_por_usuario . $(id -u)"