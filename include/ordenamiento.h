#ifndef ORDENAMIENTO_H
#define ORDENAMIENTO_H

#include "modelos.h"

int esta_ordenado(const Medicamento *arr, int n, CriterioOrden criterio);
void ordenar_mergesort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m);
void ordenar_quicksort_lomuto(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m);
void ordenar_quicksort_hoare(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m);
void ordenar_heapsort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m);
void ordenar_countingsort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m);
void ordenar_radixsort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m);

#endif