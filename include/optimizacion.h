#ifndef OPTIMIZACION_H
#define OPTIMIZACION_H

#include "modelos.h"
#include "grafo.h"

ResultadoOptimizacion optimizar_fuerza_bruta(const Medicamento *arr, int n, int presupuesto, const GrafoDependencias *grafo);
ResultadoOptimizacion optimizar_backtracking(const Medicamento *arr, int n, int presupuesto, const GrafoDependencias *grafo);
ResultadoOptimizacion optimizar_mochila_dp(const Medicamento *arr, int n, int presupuesto);
void resultado_liberar(ResultadoOptimizacion *res);

#endif