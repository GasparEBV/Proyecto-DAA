@echo off
if not exist build mkdir build
gcc -Wall -Wextra -std=c11 -O2 -Iinclude src/main.c src/avl.c src/heap.c src/grafo.c src/busqueda.c src/ordenamiento.c src/optimizacion.c src/archivos.c src/interfaz.c -o build/decisionlab.exe
if %errorlevel% neq 0 (
    echo Error durante la compilacion.
    exit /b %errorlevel%
)
echo Compilacion exitosa. Ejecutando...
build\decisionlab.exe