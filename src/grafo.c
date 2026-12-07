#include <stdlib.h>
#include "grafo.h"

static int buscar_indice_id(const GrafoDependencias *grafo, int id) {
    if (grafo == NULL) {
        return -1;
    }
    for (int i = 0; i < grafo->num_vertices; i++) {
        if (grafo->ids_mapeados[i] == id) {
            return i;
        }
    }
    return -1;
}

GrafoDependencias *grafo_crear(int num_vertices, const int *ids) {
    if (num_vertices <= 0 || ids == NULL) {
        return NULL;
    }

    GrafoDependencias *grafo = (GrafoDependencias *)malloc(sizeof(GrafoDependencias));
    if (grafo == NULL) {
        return NULL;
    }

    grafo->ids_mapeados = (int *)malloc(sizeof(int) * (size_t)num_vertices);
    grafo->listas = (NodoAdy **)calloc((size_t)num_vertices, sizeof(NodoAdy *));

    if (grafo->ids_mapeados == NULL || grafo->listas == NULL) {
        free(grafo->ids_mapeados);
        free(grafo->listas);
        free(grafo);
        return NULL;
    }

    grafo->num_vertices = num_vertices;
    for (int i = 0; i < num_vertices; i++) {
        grafo->ids_mapeados[i] = ids[i];
    }

    return grafo;
}

int grafo_agregar_dependencia(GrafoDependencias *grafo, int id_requisito, int id_dependiente) {
    int u = buscar_indice_id(grafo, id_requisito);
    int v = buscar_indice_id(grafo, id_dependiente);

    if (u < 0 || v < 0 || u == v) {
        return 0;
    }

    NodoAdy *actual = grafo->listas[u];
    while (actual != NULL) {
        if (actual->destino == v) {
            return 0;
        }
        actual = actual->siguiente;
    }

    NodoAdy *nuevo = (NodoAdy *)malloc(sizeof(NodoAdy));
    if (nuevo == NULL) {
        return 0;
    }

    nuevo->destino = v;
    nuevo->siguiente = grafo->listas[u];
    grafo->listas[u] = nuevo;
    return 1;
}

int grafo_eliminar_dependencia(GrafoDependencias *grafo, int id_requisito, int id_dependiente) {
    int u = buscar_indice_id(grafo, id_requisito);
    int v = buscar_indice_id(grafo, id_dependiente);

    if (u < 0 || v < 0) {
        return 0;
    }

    NodoAdy *actual = grafo->listas[u];
    NodoAdy *anterior = NULL;

    while (actual != NULL) {
        if (actual->destino == v) {
            if (anterior == NULL) {
                grafo->listas[u] = actual->siguiente;
            } else {
                anterior->siguiente = actual->siguiente;
            }
            free(actual);
            return 1;
        }
        anterior = actual;
        actual = actual->siguiente;
    }

    return 0;
}

int grafo_orden_topologico(const GrafoDependencias *grafo, int *orden_salida) {
    if (grafo == NULL || grafo->num_vertices <= 0 || orden_salida == NULL) {
        return 0;
    }

    int n = grafo->num_vertices;
    int *grado_entrada = (int *)calloc((size_t)n, sizeof(int));
    int *cola = (int *)malloc(sizeof(int) * (size_t)n);

    if (grado_entrada == NULL || cola == NULL) {
        free(grado_entrada);
        free(cola);
        return 0;
    }

    for (int u = 0; u < n; u++) {
        NodoAdy *actual = grafo->listas[u];
        while (actual != NULL) {
            grado_entrada[actual->destino]++;
            actual = actual->siguiente;
        }
    }

    int frente = 0;
    int final = 0;
    for (int i = 0; i < n; i++) {
        if (grado_entrada[i] == 0) {
            cola[final++] = i;
        }
    }

    int procesados = 0;
    while (frente < final) {
        int u = cola[frente++];
        orden_salida[procesados++] = grafo->ids_mapeados[u];

        NodoAdy *actual = grafo->listas[u];
        while (actual != NULL) {
            int v = actual->destino;
            grado_entrada[v]--;
            if (grado_entrada[v] == 0) {
                cola[final++] = v;
            }
            actual = actual->siguiente;
        }
    }

    free(grado_entrada);
    free(cola);

    return (procesados == n) ? 1 : 0;
}

int grafo_validar_seleccion(const GrafoDependencias *grafo, const int *seleccionados, int n) {
    if (grafo == NULL || grafo->num_vertices <= 0) {
        return 1;
    }
    if (seleccionados == NULL || n != grafo->num_vertices) {
        return 0;
    }

    for (int u = 0; u < n; u++) {
        NodoAdy *actual = grafo->listas[u];
        while (actual != NULL) {
            int v = actual->destino;
            if (seleccionados[v] && !seleccionados[u]) {
                return 0;
            }
            actual = actual->siguiente;
        }
    }

    return 1;
}

void grafo_liberar(GrafoDependencias *grafo) {
    if (grafo == NULL) {
        return;
    }

    for (int i = 0; i < grafo->num_vertices; i++) {
        NodoAdy *actual = grafo->listas[i];
        while (actual != NULL) {
            NodoAdy *siguiente = actual->siguiente;
            free(actual);
            actual = siguiente;
        }
    }

    free(grafo->listas);
    free(grafo->ids_mapeados);
    free(grafo);
}