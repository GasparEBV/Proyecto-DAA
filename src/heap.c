#include <stdlib.h>
#include "heap.h"

static int tiene_mayor_prioridad(Medicamento a, Medicamento b) {
    if (a.beneficio != b.beneficio) {
        return a.beneficio > b.beneficio;
    }
    return a.costo < b.costo;
}

static void intercambiar_med(Medicamento *a, Medicamento *b) {
    Medicamento temp = *a;
    *a = *b;
    *b = temp;
}

static void flotar(HeapMaximo *heap, int indice) {
    while (indice > 0) {
        int padre = (indice - 1) / 2;
        if (tiene_mayor_prioridad(heap->datos[indice], heap->datos[padre])) {
            intercambiar_med(&heap->datos[indice], &heap->datos[padre]);
            indice = padre;
        } else {
            break;
        }
    }
}

static void hundir(HeapMaximo *heap, int indice) {
    while (1) {
        int mayor = indice;
        int izq = 2 * indice + 1;
        int der = 2 * indice + 2;

        if (izq < heap->tamano && tiene_mayor_prioridad(heap->datos[izq], heap->datos[mayor])) {
            mayor = izq;
        }
        if (der < heap->tamano && tiene_mayor_prioridad(heap->datos[der], heap->datos[mayor])) {
            mayor = der;
        }

        if (mayor != indice) {
            intercambiar_med(&heap->datos[indice], &heap->datos[mayor]);
            indice = mayor;
        } else {
            break;
        }
    }
}

HeapMaximo *heap_crear(int capacidad) {
    if (capacidad <= 0) {
        return NULL;
    }

    HeapMaximo *heap = (HeapMaximo *)malloc(sizeof(HeapMaximo));
    if (heap == NULL) {
        return NULL;
    }

    heap->datos = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)capacidad);
    if (heap->datos == NULL) {
        free(heap);
        return NULL;
    }

    heap->capacidad = capacidad;
    heap->tamano = 0;
    return heap;
}

int heap_insertar(HeapMaximo *heap, Medicamento med) {
    if (heap == NULL || heap->tamano >= heap->capacidad) {
        return 0;
    }

    heap->datos[heap->tamano] = med;
    flotar(heap, heap->tamano);
    heap->tamano++;
    return 1;
}

int heap_extraer_max(HeapMaximo *heap, Medicamento *salida) {
    if (heap_esta_vacio(heap)) {
        return 0;
    }

    if (salida != NULL) {
        *salida = heap->datos[0];
    }

    heap->tamano--;
    if (heap->tamano > 0) {
        heap->datos[0] = heap->datos[heap->tamano];
        hundir(heap, 0);
    }

    return 1;
}

int heap_ver_max(const HeapMaximo *heap, Medicamento *salida) {
    if (heap_esta_vacio(heap)) {
        return 0;
    }
    if (salida != NULL) {
        *salida = heap->datos[0];
    }
    return 1;
}

int heap_esta_vacio(const HeapMaximo *heap) {
    return (heap == NULL || heap->tamano == 0);
}

void heap_liberar(HeapMaximo *heap) {
    if (heap == NULL) {
        return;
    }
    free(heap->datos);
    free(heap);
}