#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "busqueda.h"

static void iniciar_metricas(Metricas *m) {
    if (m != NULL) {
        m->tiempo_ms = 0.0;
        m->comparaciones = 0;
        m->intercambios = 0;
        m->estados_explorados = 0;
    }
}

static double calcular_ms(clock_t inicio, clock_t fin) {
    return ((double)(fin - inicio) / (double)CLOCKS_PER_SEC) * 1000.0;
}

static int contiene_subcadena_ci(const char *texto, const char *patron) {
    if (texto == NULL || patron == NULL || patron[0] == '\0') {
        return 0;
    }

    size_t len_t = strlen(texto);
    size_t len_p = strlen(patron);
    if (len_p > len_t) {
        return 0;
    }

    for (size_t i = 0; i <= len_t - len_p; i++) {
        size_t j = 0;
        while (j < len_p &&
               tolower((unsigned char)texto[i + j]) == tolower((unsigned char)patron[j])) {
            j++;
        }
        if (j == len_p) {
            return 1;
        }
    }

    return 0;
}

int busqueda_secuencial_id(const Medicamento *arr, int n, int id, Metricas *m) {
    iniciar_metricas(m);
    if (arr == NULL || n <= 0) {
        return -1;
    }

    clock_t inicio = clock();
    int encontrado = -1;

    for (int i = 0; i < n; i++) {
        if (m != NULL) {
            m->comparaciones++;
            m->estados_explorados++;
        }
        if (arr[i].id == id) {
            encontrado = i;
            break;
        }
    }

    clock_t fin = clock();
    if (m != NULL) {
        m->tiempo_ms = calcular_ms(inicio, fin);
    }
    return encontrado;
}

int busqueda_secuencial_nombre(const Medicamento *arr, int n, const char *texto, int *indices_encontrados, Metricas *m) {
    iniciar_metricas(m);
    if (arr == NULL || n <= 0 || texto == NULL || indices_encontrados == NULL) {
        return 0;
    }

    clock_t inicio = clock();
    int total = 0;

    for (int i = 0; i < n; i++) {
        if (m != NULL) {
            m->comparaciones++;
            m->estados_explorados++;
        }
        if (contiene_subcadena_ci(arr[i].nombre, texto)) {
            indices_encontrados[total++] = i;
        }
    }

    clock_t fin = clock();
    if (m != NULL) {
        m->tiempo_ms = calcular_ms(inicio, fin);
    }
    return total;
}

int busqueda_binaria_id(const Medicamento *arr, int n, int id, Metricas *m) {
    iniciar_metricas(m);
    if (arr == NULL || n <= 0) {
        return -1;
    }

    clock_t inicio = clock();
    int izq = 0;
    int der = n - 1;
    int encontrado = -1;

    while (izq <= der) {
        int medio = izq + (der - izq) / 2;
        if (m != NULL) {
            m->comparaciones++;
            m->estados_explorados++;
        }

        if (arr[medio].id == id) {
            encontrado = medio;
            break;
        } else if (arr[medio].id < id) {
            izq = medio + 1;
        } else {
            der = medio - 1;
        }
    }

    clock_t fin = clock();
    if (m != NULL) {
        m->tiempo_ms = calcular_ms(inicio, fin);
    }
    return encontrado;
}

int busqueda_binaria_costo(const Medicamento *arr, int n, int costo, Metricas *m) {
    iniciar_metricas(m);
    if (arr == NULL || n <= 0) {
        return -1;
    }

    clock_t inicio = clock();
    int izq = 0;
    int der = n - 1;
    int encontrado = -1;

    while (izq <= der) {
        int medio = izq + (der - izq) / 2;
        if (m != NULL) {
            m->comparaciones++;
            m->estados_explorados++;
        }

        if (arr[medio].costo == costo) {
            encontrado = medio;
            der = medio - 1;
        } else if (arr[medio].costo < costo) {
            izq = medio + 1;
        } else {
            der = medio - 1;
        }
    }

    clock_t fin = clock();
    if (m != NULL) {
        m->tiempo_ms = calcular_ms(inicio, fin);
    }
    return encontrado;
}