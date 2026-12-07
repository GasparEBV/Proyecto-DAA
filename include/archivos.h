#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "modelos.h"
#include "avl.h"
#include "grafo.h"

int cargar_medicamentos_csv(const char *ruta, NodoAVL **raiz);
int guardar_medicamentos_csv(const char *ruta, NodoAVL *raiz);
int cargar_dependencias_csv(const char *ruta, GrafoDependencias *grafo);
int guardar_dependencias_csv(const char *ruta, const GrafoDependencias *grafo);
Medicamento *generar_lote_sintetico(int cantidad, int costo_maximo, unsigned int semilla);

#endif