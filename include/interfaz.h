#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "modelos.h"

#define ANSI_RESET "\033[0m"
#define ANSI_NEGRITA "\033[1m"
#define ANSI_ROJO "\033[31m"
#define ANSI_VERDE "\033[32m"
#define ANSI_AMARILLO "\033[33m"
#define ANSI_CYAN "\033[36m"

void limpiar_pantalla(void);
void pausar_terminal(void);
int leer_entero(const char *mensaje, int min, int max);
void leer_cadena(const char *mensaje, char *buffer, int tamano);
void mostrar_banner(void);
void mostrar_tabla_medicamentos(const Medicamento *arr, int n);
void mostrar_resultado_optimizacion(const Medicamento *arr, const ResultadoOptimizacion *res, const char *nombre_estrategia);
void mostrar_tabla_comparativa(const char **nombres, const Metricas *metricas, int total);

#endif