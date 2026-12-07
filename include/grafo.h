#ifndef GRAFO_H
#define GRAFO_H

typedef struct NodoAdy {
    int destino;
    struct NodoAdy *siguiente;
} NodoAdy;

typedef struct {
    int num_vertices;
    int *ids_mapeados;
    NodoAdy **listas;
} GrafoDependencias;

GrafoDependencias *grafo_crear(int num_vertices, const int *ids);
int grafo_agregar_dependencia(GrafoDependencias *grafo, int id_requisito, int id_dependiente);
int grafo_eliminar_dependencia(GrafoDependencias *grafo, int id_requisito, int id_dependiente);
int grafo_orden_topologico(const GrafoDependencias *grafo, int *orden_salida);
int grafo_validar_seleccion(const GrafoDependencias *grafo, const int *seleccionados, int n);
void grafo_liberar(GrafoDependencias *grafo);

#endif