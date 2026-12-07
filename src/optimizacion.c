#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "optimizacion.h"

static ResultadoOptimizacion crear_resultado_vacio(int n, int presupuesto) {
    ResultadoOptimizacion res;
    res.indices_seleccionados = (n > 0) ? (int *)malloc(sizeof(int) * (size_t)n) : NULL;
    res.cantidad_seleccionada = 0;
    res.costo_total = 0;
    res.beneficio_total = 0;
    res.presupuesto_disponible = presupuesto;
    res.completado = 1;
    res.metricas.tiempo_ms = 0.0;
    res.metricas.comparaciones = 0;
    res.metricas.intercambios = 0;
    res.metricas.estados_explorados = 0;
    return res;
}

static void guardar_mejor_seleccion(ResultadoOptimizacion *res, const Medicamento *arr, const int *seleccion, int n, int costo, int beneficio) {
    res->costo_total = costo;
    res->beneficio_total = beneficio;
    res->cantidad_seleccionada = 0;
    for (int i = 0; i < n; i++) {
        if (seleccion[i]) {
            res->indices_seleccionados[res->cantidad_seleccionada++] = i;
        }
    }
    (void)arr;
}

static void fuerza_bruta_rec(
    const Medicamento *arr,
    int n,
    int idx,
    int presupuesto,
    const GrafoDependencias *grafo,
    int *seleccion_actual,
    int costo_actual,
    int beneficio_actual,
    ResultadoOptimizacion *mejor
) {
    if (mejor->metricas.estados_explorados >= LIMITE_ESTADOS_EXHAUSTIVO) {
        mejor->completado = 0;
        return;
    }

    mejor->metricas.estados_explorados++;

    if (idx == n) {
        mejor->metricas.comparaciones++;
        if (costo_actual <= presupuesto && beneficio_actual > mejor->beneficio_total) {
            if (grafo_validar_seleccion(grafo, seleccion_actual, n)) {
                guardar_mejor_seleccion(mejor, arr, seleccion_actual, n, costo_actual, beneficio_actual);
            }
        }
        return;
    }

    seleccion_actual[idx] = 1;
    fuerza_bruta_rec(arr, n, idx + 1, presupuesto, grafo, seleccion_actual,
                     costo_actual + arr[idx].costo, beneficio_actual + arr[idx].beneficio, mejor);

    if (!mejor->completado) {
        return;
    }

    seleccion_actual[idx] = 0;
    fuerza_bruta_rec(arr, n, idx + 1, presupuesto, grafo, seleccion_actual,
                     costo_actual, beneficio_actual, mejor);
}

ResultadoOptimizacion optimizar_fuerza_bruta(const Medicamento *arr, int n, int presupuesto, const GrafoDependencias *grafo) {
    ResultadoOptimizacion res = crear_resultado_vacio(n, presupuesto);
    if (arr == NULL || n <= 0 || presupuesto < 0 || res.indices_seleccionados == NULL) {
        return res;
    }

    int *seleccion_actual = (int *)calloc((size_t)n, sizeof(int));
    if (seleccion_actual == NULL) {
        return res;
    }

    clock_t inicio = clock();
    fuerza_bruta_rec(arr, n, 0, presupuesto, grafo, seleccion_actual, 0, 0, &res);
    clock_t fin = clock();

    res.metricas.tiempo_ms = ((double)(fin - inicio) / (double)CLOCKS_PER_SEC) * 1000.0;
    free(seleccion_actual);
    return res;
}

static int prerrequisitos_anteriores_cumplidos(const GrafoDependencias *grafo, const int *seleccion_actual, int idx) {
    if (grafo == NULL || grafo->num_vertices <= 0) {
        return 1;
    }
    for (int u = 0; u < idx; u++) {
        NodoAdy *actual = grafo->listas[u];
        while (actual != NULL) {
            if (actual->destino == idx && !seleccion_actual[u]) {
                return 0;
            }
            actual = actual->siguiente;
        }
    }
    return 1;
}

static void backtracking_rec(
    const Medicamento *arr,
    int n,
    int idx,
    int presupuesto,
    const GrafoDependencias *grafo,
    const int *beneficio_restante,
    int *seleccion_actual,
    int costo_actual,
    int beneficio_actual,
    ResultadoOptimizacion *mejor
) {
    if (mejor->metricas.estados_explorados >= LIMITE_ESTADOS_EXHAUSTIVO) {
        mejor->completado = 0;
        return;
    }

    mejor->metricas.estados_explorados++;

    if (costo_actual > presupuesto) {
        return;
    }

    mejor->metricas.comparaciones++;
    if (beneficio_actual + beneficio_restante[idx] <= mejor->beneficio_total) {
        return;
    }

    if (idx == n) {
        if (beneficio_actual > mejor->beneficio_total) {
            if (grafo_validar_seleccion(grafo, seleccion_actual, n)) {
                guardar_mejor_seleccion(mejor, arr, seleccion_actual, n, costo_actual, beneficio_actual);
            }
        }
        return;
    }

    if (costo_actual + arr[idx].costo <= presupuesto &&
        prerrequisitos_anteriores_cumplidos(grafo, seleccion_actual, idx)) {
        seleccion_actual[idx] = 1;
        backtracking_rec(arr, n, idx + 1, presupuesto, grafo, beneficio_restante, seleccion_actual,
                         costo_actual + arr[idx].costo, beneficio_actual + arr[idx].beneficio, mejor);
    }

    if (!mejor->completado) {
        return;
    }

    seleccion_actual[idx] = 0;
    backtracking_rec(arr, n, idx + 1, presupuesto, grafo, beneficio_restante, seleccion_actual,
                     costo_actual, beneficio_actual, mejor);
}

ResultadoOptimizacion optimizar_backtracking(const Medicamento *arr, int n, int presupuesto, const GrafoDependencias *grafo) {
    ResultadoOptimizacion res = crear_resultado_vacio(n, presupuesto);
    if (arr == NULL || n <= 0 || presupuesto < 0 || res.indices_seleccionados == NULL) {
        return res;
    }

    int *seleccion_actual = (int *)calloc((size_t)n, sizeof(int));
    int *beneficio_restante = (int *)calloc((size_t)(n + 1), sizeof(int));
    if (seleccion_actual == NULL || beneficio_restante == NULL) {
        free(seleccion_actual);
        free(beneficio_restante);
        return res;
    }

    for (int i = n - 1; i >= 0; i--) {
        beneficio_restante[i] = beneficio_restante[i + 1] + arr[i].beneficio;
    }

    clock_t inicio = clock();
    backtracking_rec(arr, n, 0, presupuesto, grafo, beneficio_restante, seleccion_actual, 0, 0, &res);
    clock_t fin = clock();

    res.metricas.tiempo_ms = ((double)(fin - inicio) / (double)CLOCKS_PER_SEC) * 1000.0;
    free(seleccion_actual);
    free(beneficio_restante);
    return res;
}

ResultadoOptimizacion optimizar_mochila_dp(const Medicamento *arr, int n, int presupuesto) {
    ResultadoOptimizacion res = crear_resultado_vacio(n, presupuesto);
    if (arr == NULL || n <= 0 || presupuesto <= 0 || res.indices_seleccionados == NULL) {
        return res;
    }

    size_t cols = (size_t)(presupuesto + 1);
    size_t total_celdas = (size_t)(n + 1) * cols;
    int *dp = (int *)calloc(total_celdas, sizeof(int));
    if (dp == NULL) {
        res.completado = 0;
        return res;
    }

    clock_t inicio = clock();

    for (int i = 1; i <= n; i++) {
        int costo_i = arr[i - 1].costo;
        int ben_i = arr[i - 1].beneficio;
        size_t fila_act = (size_t)i * cols;
        size_t fila_ant = (size_t)(i - 1) * cols;

        for (int w = 0; w <= presupuesto; w++) {
            res.metricas.estados_explorados++;
            int sin_incluir = dp[fila_ant + (size_t)w];

            if (costo_i <= w) {
                res.metricas.comparaciones++;
                int con_incluir = ben_i + dp[fila_ant + (size_t)(w - costo_i)];
                dp[fila_act + (size_t)w] = (con_incluir > sin_incluir) ? con_incluir : sin_incluir;
            } else {
                dp[fila_act + (size_t)w] = sin_incluir;
            }
        }
    }

    res.beneficio_total = dp[(size_t)n * cols + (size_t)presupuesto];

    int w_restante = presupuesto;
    int *temp_indices = (int *)malloc(sizeof(int) * (size_t)n);
    int count = 0;

    if (temp_indices != NULL) {
        for (int i = n; i >= 1; i--) {
            size_t fila_act = (size_t)i * cols;
            size_t fila_ant = (size_t)(i - 1) * cols;

            if (dp[fila_act + (size_t)w_restante] != dp[fila_ant + (size_t)w_restante]) {
                temp_indices[count++] = i - 1;
                res.costo_total += arr[i - 1].costo;
                w_restante -= arr[i - 1].costo;
            }
        }

        for (int i = 0; i < count; i++) {
            res.indices_seleccionados[i] = temp_indices[count - 1 - i];
        }
        res.cantidad_seleccionada = count;
        free(temp_indices);
    }

    clock_t fin = clock();
    res.metricas.tiempo_ms = ((double)(fin - inicio) / (double)CLOCKS_PER_SEC) * 1000.0;

    free(dp);
    return res;
}

void resultado_liberar(ResultadoOptimizacion *res) {
    if (res == NULL) {
        return;
    }
    free(res->indices_seleccionados);
    res->indices_seleccionados = NULL;
    res->cantidad_seleccionada = 0;
}