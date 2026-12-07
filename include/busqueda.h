#ifndef BUSQUEDA_H
#define BUSQUEDA_H

#include "modelos.h"

int busqueda_secuencial_id(const Medicamento *arr, int n, int id, Metricas *m);
int busqueda_secuencial_nombre(const Medicamento *arr, int n, const char *texto, int *indices_encontrados, Metricas *m);
int busqueda_binaria_id(const Medicamento *arr, int n, int id, Metricas *m);
int busqueda_binaria_costo(const Medicamento *arr, int n, int costo, Metricas *m);

#endif