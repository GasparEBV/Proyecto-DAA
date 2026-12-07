#ifndef HEAP_H
#define HEAP_H

#include "modelos.h"

typedef struct {
    Medicamento *datos;
    int capacidad;
    int tamano;
} HeapMaximo;

HeapMaximo *heap_crear(int capacidad);
int heap_insertar(HeapMaximo *heap, Medicamento med);
int heap_extraer_max(HeapMaximo *heap, Medicamento *salida);
int heap_ver_max(const HeapMaximo *heap, Medicamento *salida);
int heap_esta_vacio(const HeapMaximo *heap);
void heap_liberar(HeapMaximo *heap);

#endif