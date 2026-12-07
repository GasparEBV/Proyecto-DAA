#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ordenamiento.h"

static void reiniciar_metricas(Metricas *m) {
    if (m != NULL) {
        m->tiempo_ms = 0.0;
        m->comparaciones = 0;
        m->intercambios = 0;
        m->estados_explorados = 0;
    }
}

static double obtener_ms(clock_t inicio, clock_t fin) {
    return ((double)(fin - inicio) / (double)CLOCKS_PER_SEC) * 1000.0;
}

static int obtener_clave(Medicamento med, CriterioOrden criterio) {
    if (criterio == CRITERIO_COSTO) {
        return med.costo;
    }
    if (criterio == CRITERIO_BENEFICIO) {
        return med.beneficio;
    }
    return med.id;
}

static void intercambiar(Medicamento *a, Medicamento *b, Metricas *m) {
    Medicamento temp = *a;
    *a = *b;
    *b = temp;
    if (m != NULL) {
        m->intercambios++;
    }
}

int esta_ordenado(const Medicamento *arr, int n, CriterioOrden criterio) {
    if (arr == NULL || n <= 1) {
        return 1;
    }
    for (int i = 0; i < n - 1; i++) {
        if (obtener_clave(arr[i], criterio) > obtener_clave(arr[i + 1], criterio)) {
            return 0;
        }
    }
    return 1;
}

static void mezclar(Medicamento *arr, Medicamento *aux, int izq, int medio, int der, CriterioOrden criterio, Metricas *m) {
    int i = izq;
    int j = medio + 1;
    int k = izq;

    while (i <= medio && j <= der) {
        if (m != NULL) {
            m->comparaciones++;
        }
        if (obtener_clave(arr[i], criterio) <= obtener_clave(arr[j], criterio)) {
            aux[k++] = arr[i++];
        } else {
            aux[k++] = arr[j++];
        }
        if (m != NULL) {
            m->intercambios++;
        }
    }

    while (i <= medio) {
        aux[k++] = arr[i++];
        if (m != NULL) {
            m->intercambios++;
        }
    }

    while (j <= der) {
        aux[k++] = arr[j++];
        if (m != NULL) {
            m->intercambios++;
        }
    }

    for (int idx = izq; idx <= der; idx++) {
        arr[idx] = aux[idx];
    }
}

static void mergesort_rec(Medicamento *arr, Medicamento *aux, int izq, int der, CriterioOrden criterio, Metricas *m) {
    if (izq >= der) {
        return;
    }
    if (m != NULL) {
        m->estados_explorados++;
    }
    int medio = izq + (der - izq) / 2;
    mergesort_rec(arr, aux, izq, medio, criterio, m);
    mergesort_rec(arr, aux, medio + 1, der, criterio, m);
    mezclar(arr, aux, izq, medio, der, criterio, m);
}

void ordenar_mergesort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m) {
    reiniciar_metricas(m);
    if (arr == NULL || n <= 1) {
        return;
    }

    Medicamento *aux = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)n);
    if (aux == NULL) {
        return;
    }

    clock_t inicio = clock();
    mergesort_rec(arr, aux, 0, n - 1, criterio, m);
    clock_t fin = clock();

    free(aux);
    if (m != NULL) {
        m->tiempo_ms = obtener_ms(inicio, fin);
    }
}

static int particion_lomuto(Medicamento *arr, int bajo, int alto, CriterioOrden criterio, Metricas *m) {
    int pivote = obtener_clave(arr[alto], criterio);
    int i = bajo - 1;

    for (int j = bajo; j < alto; j++) {
        if (m != NULL) {
            m->comparaciones++;
        }
        if (obtener_clave(arr[j], criterio) <= pivote) {
            i++;
            if (i != j) {
                intercambiar(&arr[i], &arr[j], m);
            }
        }
    }

    if (i + 1 != alto) {
        intercambiar(&arr[i + 1], &arr[alto], m);
    }
    return i + 1;
}

static void quicksort_lomuto_rec(Medicamento *arr, int bajo, int alto, CriterioOrden criterio, Metricas *m) {
    if (bajo < alto) {
        if (m != NULL) {
            m->estados_explorados++;
        }
        int p = particion_lomuto(arr, bajo, alto, criterio, m);
        quicksort_lomuto_rec(arr, bajo, p - 1, criterio, m);
        quicksort_lomuto_rec(arr, p + 1, alto, criterio, m);
    }
}

void ordenar_quicksort_lomuto(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m) {
    reiniciar_metricas(m);
    if (arr == NULL || n <= 1) {
        return;
    }

    clock_t inicio = clock();
    quicksort_lomuto_rec(arr, 0, n - 1, criterio, m);
    clock_t fin = clock();

    if (m != NULL) {
        m->tiempo_ms = obtener_ms(inicio, fin);
    }
}

static int particion_hoare(Medicamento *arr, int bajo, int alto, CriterioOrden criterio, Metricas *m) {
    int pivote = obtener_clave(arr[bajo + (alto - bajo) / 2], criterio);
    int i = bajo - 1;
    int j = alto + 1;

    while (1) {
        do {
            i++;
            if (m != NULL) {
                m->comparaciones++;
            }
        } while (obtener_clave(arr[i], criterio) < pivote);

        do {
            j--;
            if (m != NULL) {
                m->comparaciones++;
            }
        } while (obtener_clave(arr[j], criterio) > pivote);

        if (i >= j) {
            return j;
        }

        intercambiar(&arr[i], &arr[j], m);
    }
}

static void quicksort_hoare_rec(Medicamento *arr, int bajo, int alto, CriterioOrden criterio, Metricas *m) {
    if (bajo < alto) {
        if (m != NULL) {
            m->estados_explorados++;
        }
        int p = particion_hoare(arr, bajo, alto, criterio, m);
        quicksort_hoare_rec(arr, bajo, p, criterio, m);
        quicksort_hoare_rec(arr, p + 1, alto, criterio, m);
    }
}

void ordenar_quicksort_hoare(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m) {
    reiniciar_metricas(m);
    if (arr == NULL || n <= 1) {
        return;
    }

    clock_t inicio = clock();
    quicksort_hoare_rec(arr, 0, n - 1, criterio, m);
    clock_t fin = clock();

    if (m != NULL) {
        m->tiempo_ms = obtener_ms(inicio, fin);
    }
}

static void heapify(Medicamento *arr, int n, int i, CriterioOrden criterio, Metricas *m) {
    int mayor = i;
    int izq = 2 * i + 1;
    int der = 2 * i + 2;

    if (izq < n) {
        if (m != NULL) {
            m->comparaciones++;
        }
        if (obtener_clave(arr[izq], criterio) > obtener_clave(arr[mayor], criterio)) {
            mayor = izq;
        }
    }

    if (der < n) {
        if (m != NULL) {
            m->comparaciones++;
        }
        if (obtener_clave(arr[der], criterio) > obtener_clave(arr[mayor], criterio)) {
            mayor = der;
        }
    }

    if (mayor != i) {
        intercambiar(&arr[i], &arr[mayor], m);
        heapify(arr, n, mayor, criterio, m);
    }
}

void ordenar_heapsort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m) {
    reiniciar_metricas(m);
    if (arr == NULL || n <= 1) {
        return;
    }

    clock_t inicio = clock();

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i, criterio, m);
    }

    for (int i = n - 1; i > 0; i--) {
        intercambiar(&arr[0], &arr[i], m);
        heapify(arr, i, 0, criterio, m);
    }

    clock_t fin = clock();
    if (m != NULL) {
        m->tiempo_ms = obtener_ms(inicio, fin);
    }
}

void ordenar_countingsort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m) {
    reiniciar_metricas(m);
    if (arr == NULL || n <= 1) {
        return;
    }

    clock_t inicio = clock();

    int min_val = obtener_clave(arr[0], criterio);
    int max_val = min_val;
    for (int i = 1; i < n; i++) {
        int val = obtener_clave(arr[i], criterio);
        if (val < min_val) {
            min_val = val;
        }
        if (val > max_val) {
            max_val = val;
        }
    }

    int rango = max_val - min_val + 1;
    if (rango <= 0 || rango > 2000000) {
        return;
    }

    int *conteo = (int *)calloc((size_t)rango, sizeof(int));
    Medicamento *salida = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)n);
    if (conteo == NULL || salida == NULL) {
        free(conteo);
        free(salida);
        return;
    }

    for (int i = 0; i < n; i++) {
        int idx = obtener_clave(arr[i], criterio) - min_val;
        conteo[idx]++;
        if (m != NULL) {
            m->estados_explorados++;
        }
    }

    for (int i = 1; i < rango; i++) {
        conteo[i] += conteo[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        int idx = obtener_clave(arr[i], criterio) - min_val;
        salida[conteo[idx] - 1] = arr[i];
        conteo[idx]--;
        if (m != NULL) {
            m->intercambios++;
        }
    }

    memcpy(arr, salida, sizeof(Medicamento) * (size_t)n);

    free(conteo);
    free(salida);

    clock_t fin = clock();
    if (m != NULL) {
        m->tiempo_ms = obtener_ms(inicio, fin);
    }
}

static void counting_por_digito(Medicamento *arr, Medicamento *salida, int n, int exp, CriterioOrden criterio, Metricas *m) {
    int conteo[10] = {0};

    for (int i = 0; i < n; i++) {
        int clave = obtener_clave(arr[i], criterio);
        int digito = (clave / exp) % 10;
        conteo[digito]++;
        if (m != NULL) {
            m->estados_explorados++;
        }
    }

    for (int i = 1; i < 10; i++) {
        conteo[i] += conteo[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        int clave = obtener_clave(arr[i], criterio);
        int digito = (clave / exp) % 10;
        salida[conteo[digito] - 1] = arr[i];
        conteo[digito]--;
        if (m != NULL) {
            m->intercambios++;
        }
    }

    memcpy(arr, salida, sizeof(Medicamento) * (size_t)n);
}

void ordenar_radixsort(Medicamento *arr, int n, CriterioOrden criterio, Metricas *m) {
    reiniciar_metricas(m);
    if (arr == NULL || n <= 1) {
        return;
    }

    clock_t inicio = clock();

    int max_val = obtener_clave(arr[0], criterio);
    for (int i = 1; i < n; i++) {
        int val = obtener_clave(arr[i], criterio);
        if (val < 0) {
            return;
        }
        if (val > max_val) {
            max_val = val;
        }
    }

    Medicamento *salida = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)n);
    if (salida == NULL) {
        return;
    }

    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        counting_por_digito(arr, salida, n, exp, criterio, m);
    }

    free(salida);

    clock_t fin = clock();
    if (m != NULL) {
        m->tiempo_ms = obtener_ms(inicio, fin);
    }
}