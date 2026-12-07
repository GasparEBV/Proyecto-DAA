#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modelos.h"
#include "avl.h"
#include "heap.h"
#include "grafo.h"
#include "busqueda.h"
#include "ordenamiento.h"
#include "optimizacion.h"
#include "archivos.h"
#include "interfaz.h"

#define RUTA_MEDICAMENTOS "data/medicamentos.csv"
#define RUTA_DEPENDENCIAS "data/dependencias.csv"

typedef struct {
    NodoAVL *catalogo_avl;
    Medicamento *arreglo_actual;
    int total_medicamentos;
    GrafoDependencias *grafo;
    int criterio_orden_actual;
} SistemaFarmacia;

static void sincronizar_estructuras(SistemaFarmacia *sys) {
    int *req_previos = NULL;
    int *dep_previos = NULL;
    int total_aristas = 0;

    if (sys->grafo != NULL) {
        for (int i = 0; i < sys->grafo->num_vertices; i++) {
            NodoAdy *actual = sys->grafo->listas[i];
            while (actual != NULL) {
                total_aristas++;
                actual = actual->siguiente;
            }
        }

        if (total_aristas > 0) {
            req_previos = (int *)malloc(sizeof(int) * (size_t)total_aristas);
            dep_previos = (int *)malloc(sizeof(int) * (size_t)total_aristas);
            if (req_previos != NULL && dep_previos != NULL) {
                int k = 0;
                for (int i = 0; i < sys->grafo->num_vertices; i++) {
                    int id_u = sys->grafo->ids_mapeados[i];
                    NodoAdy *actual = sys->grafo->listas[i];
                    while (actual != NULL) {
                        req_previos[k] = id_u;
                        dep_previos[k] = sys->grafo->ids_mapeados[actual->destino];
                        k++;
                        actual = actual->siguiente;
                    }
                }
            } else {
                free(req_previos);
                free(dep_previos);
                req_previos = NULL;
                dep_previos = NULL;
                total_aristas = 0;
            }
        }

        grafo_liberar(sys->grafo);
        sys->grafo = NULL;
    }

    free(sys->arreglo_actual);
    sys->arreglo_actual = NULL;
    sys->total_medicamentos = avl_contar(sys->catalogo_avl);
    sys->criterio_orden_actual = CRITERIO_ID;

    if (sys->total_medicamentos > 0) {
        sys->arreglo_actual = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)sys->total_medicamentos);
        int *ids = (int *)malloc(sizeof(int) * (size_t)sys->total_medicamentos);

        if (sys->arreglo_actual != NULL && ids != NULL) {
            int idx = 0;
            avl_exportar_arreglo(sys->catalogo_avl, sys->arreglo_actual, &idx);

            for (int i = 0; i < sys->total_medicamentos; i++) {
                ids[i] = sys->arreglo_actual[i].id;
            }

            sys->grafo = grafo_crear(sys->total_medicamentos, ids);
            if (sys->grafo != NULL && req_previos != NULL && dep_previos != NULL) {
                for (int i = 0; i < total_aristas; i++) {
                    grafo_agregar_dependencia(sys->grafo, req_previos[i], dep_previos[i]);
                }
            }
        }
        free(ids);
    }

    free(req_previos);
    free(dep_previos);
}

static Medicamento *exportar_catalogo_alineado(NodoAVL *raiz, int *cantidad) {
    *cantidad = avl_contar(raiz);
    if (*cantidad <= 0) {
        return NULL;
    }

    Medicamento *copia = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)(*cantidad));
    if (copia == NULL) {
        *cantidad = 0;
        return NULL;
    }

    int idx = 0;
    avl_exportar_arreglo(raiz, copia, &idx);
    return copia;
}

static void inicializar_sistema(SistemaFarmacia *sys) {
    sys->catalogo_avl = NULL;
    sys->arreglo_actual = NULL;
    sys->total_medicamentos = 0;
    sys->grafo = NULL;
    sys->criterio_orden_actual = CRITERIO_ID;

    int cargados = cargar_medicamentos_csv(RUTA_MEDICAMENTOS, &sys->catalogo_avl);
    sincronizar_estructuras(sys);

    if (cargados > 0 && sys->grafo != NULL) {
        cargar_dependencias_csv(RUTA_DEPENDENCIAS, sys->grafo);
    }
}

static void liberar_sistema(SistemaFarmacia *sys) {
    grafo_liberar(sys->grafo);
    free(sys->arreglo_actual);
    avl_liberar(sys->catalogo_avl);
    sys->grafo = NULL;
    sys->arreglo_actual = NULL;
    sys->catalogo_avl = NULL;
    sys->total_medicamentos = 0;
}

static void menu_catalogo_avl(SistemaFarmacia *sys) {
    int opcion;
    do {
        limpiar_pantalla();
        mostrar_banner();
        printf("\n%s[1] GESTION DE CATALOGO E INDICE AVL%s\n", ANSI_NEGRITA, ANSI_RESET);
        printf("1. Listar catalogo actual\n");
        printf("2. Registrar nuevo medicamento\n");
        printf("3. Eliminar medicamento por ID\n");
        printf("4. Consultar medicamento directo en arbol AVL\n");
        printf("0. Volver al menu principal\n");

        opcion = leer_entero("\nSeleccione una opcion: ", 0, 4);

        if (opcion == 1) {
            mostrar_tabla_medicamentos(sys->arreglo_actual, sys->total_medicamentos);
            pausar_terminal();
        } else if (opcion == 2) {
            Medicamento nuevo;
            nuevo.id = leer_entero("ID del medicamento (1 - 99999): ", 1, 99999);

            if (avl_buscar(sys->catalogo_avl, nuevo.id) != NULL) {
                printf("%sError: ya existe un medicamento con el ID %d.%s\n",
                       ANSI_ROJO, nuevo.id, ANSI_RESET);
            } else {
                leer_cadena("Nombre del medicamento: ", nuevo.nombre, MAX_NOMBRE);
                leer_cadena("Categoria: ", nuevo.categoria, MAX_CATEGORIA);
                nuevo.costo = leer_entero("Costo unitario ($): ", 1, 1000000);
                nuevo.beneficio = leer_entero("Beneficio clinico/comercial (0 - 100): ", 0, MAX_BENEFICIO);

                int insertado = 0;
                sys->catalogo_avl = avl_insertar(sys->catalogo_avl, nuevo, &insertado);
                if (insertado) {
                    sincronizar_estructuras(sys);
                    printf("%sMedicamento registrado e indexado correctamente en el AVL.%s\n",
                           ANSI_VERDE, ANSI_RESET);
                } else {
                    printf("%sError: no se pudo insertar el registro.%s\n", ANSI_ROJO, ANSI_RESET);
                }
            }
            pausar_terminal();
        } else if (opcion == 3) {
            if (sys->total_medicamentos == 0) {
                printf("%sEl catalogo esta vacio.%s\n", ANSI_AMARILLO, ANSI_RESET);
            } else {
                int id = leer_entero("Ingrese el ID del medicamento a eliminar: ", 1, 99999);
                int eliminado = 0;
                sys->catalogo_avl = avl_eliminar(sys->catalogo_avl, id, &eliminado);
                if (eliminado) {
                    sincronizar_estructuras(sys);
                    printf("%sMedicamento eliminado y balanceo AVL actualizado.%s\n",
                           ANSI_VERDE, ANSI_RESET);
                } else {
                    printf("%sNo se encontro ningun medicamento con ID %d.%s\n",
                           ANSI_AMARILLO, id, ANSI_RESET);
                }
            }
            pausar_terminal();
        } else if (opcion == 4) {
            int id = leer_entero("Ingrese el ID a buscar en AVL: ", 1, 99999);
            Medicamento *encontrado = avl_buscar(sys->catalogo_avl, id);
            if (encontrado != NULL) {
                printf("\n%sRegistro localizado en O(log n):%s\n", ANSI_VERDE, ANSI_RESET);
                mostrar_tabla_medicamentos(encontrado, 1);
            } else {
                printf("%sMedicamento con ID %d no encontrado.%s\n", ANSI_AMARILLO, id, ANSI_RESET);
            }
            pausar_terminal();
        }
    } while (opcion != 0);
}

static void ejecutar_ordenamiento_catalogo(SistemaFarmacia *sys) {
    if (sys->total_medicamentos <= 0) {
        printf("%sNo hay datos para ordenar.%s\n", ANSI_AMARILLO, ANSI_RESET);
        return;
    }

    printf("\nCriterio de ordenamiento:\n");
    printf("1. ID\n");
    printf("2. Costo\n");
    printf("3. Beneficio\n");
    int crit = leer_entero("Seleccione criterio: ", 1, 3);
    CriterioOrden criterio = (CriterioOrden)crit;

    printf("\nAlgoritmo de ordenamiento:\n");
    printf("1. MergeSort\n");
    printf("2. QuickSort (Particion Lomuto)\n");
    printf("3. QuickSort (Particion Hoare)\n");
    printf("4. HeapSort\n");
    printf("5. CountingSort\n");
    printf("6. RadixSort\n");
    int alg = leer_entero("Seleccione algoritmo: ", 1, 6);

    Metricas m;
    const char *nombre_alg = "";

    if (alg == 1) {
        ordenar_mergesort(sys->arreglo_actual, sys->total_medicamentos, criterio, &m);
        nombre_alg = "MergeSort";
    } else if (alg == 2) {
        ordenar_quicksort_lomuto(sys->arreglo_actual, sys->total_medicamentos, criterio, &m);
        nombre_alg = "QuickSort Lomuto";
    } else if (alg == 3) {
        ordenar_quicksort_hoare(sys->arreglo_actual, sys->total_medicamentos, criterio, &m);
        nombre_alg = "QuickSort Hoare";
    } else if (alg == 4) {
        ordenar_heapsort(sys->arreglo_actual, sys->total_medicamentos, criterio, &m);
        nombre_alg = "HeapSort";
    } else if (alg == 5) {
        ordenar_countingsort(sys->arreglo_actual, sys->total_medicamentos, criterio, &m);
        nombre_alg = "CountingSort";
    } else {
        ordenar_radixsort(sys->arreglo_actual, sys->total_medicamentos, criterio, &m);
        nombre_alg = "RadixSort";
    }

    sys->criterio_orden_actual = crit;
    mostrar_tabla_medicamentos(sys->arreglo_actual, sys->total_medicamentos);
    printf("\n%s%s completado:%s Tiempo: %.4f ms | Comparaciones: %lld | Intercambios: %lld\n",
           ANSI_VERDE, nombre_alg, ANSI_RESET, m.tiempo_ms, m.comparaciones, m.intercambios);
}

static void menu_busqueda_ordenamiento(SistemaFarmacia *sys) {
    int opcion;
    do {
        limpiar_pantalla();
        mostrar_banner();
        printf("\n%s[2] BUSQUEDA Y ORDENAMIENTO%s\n", ANSI_NEGRITA, ANSI_RESET);
        printf("1. Ordenar catalogo (Divide y venceras / Espacio-tiempo)\n");
        printf("2. Busqueda secuencial por ID\n");
        printf("3. Busqueda secuencial por nombre parcial\n");
        printf("4. Busqueda binaria por ID (con preordenamiento)\n");
        printf("5. Busqueda binaria por costo (con preordenamiento)\n");
        printf("0. Volver al menu principal\n");

        opcion = leer_entero("\nSeleccione una opcion: ", 0, 5);

        if (opcion == 1) {
            ejecutar_ordenamiento_catalogo(sys);
            pausar_terminal();
        } else if (opcion == 2) {
            if (sys->total_medicamentos <= 0) {
                printf("%sCatalogo vacio.%s\n", ANSI_AMARILLO, ANSI_RESET);
            } else {
                int id = leer_entero("ID a buscar: ", 1, 99999);
                Metricas m;
                int pos = busqueda_secuencial_id(sys->arreglo_actual, sys->total_medicamentos, id, &m);
                if (pos >= 0) {
                    printf("%sEncontrado en posicion %d (Comparaciones: %lld, Tiempo: %.4f ms):%s\n",
                           ANSI_VERDE, pos, m.comparaciones, m.tiempo_ms, ANSI_RESET);
                    mostrar_tabla_medicamentos(&sys->arreglo_actual[pos], 1);
                } else {
                    printf("%sNo encontrado (Comparaciones: %lld, Tiempo: %.4f ms).%s\n",
                           ANSI_AMARILLO, m.comparaciones, m.tiempo_ms, ANSI_RESET);
                }
            }
            pausar_terminal();
        } else if (opcion == 3) {
            if (sys->total_medicamentos <= 0) {
                printf("%sCatalogo vacio.%s\n", ANSI_AMARILLO, ANSI_RESET);
            } else {
                char texto[MAX_NOMBRE];
                leer_cadena("Texto o nombre a buscar: ", texto, MAX_NOMBRE);
                int *indices = (int *)malloc(sizeof(int) * (size_t)sys->total_medicamentos);
                if (indices != NULL) {
                    Metricas m;
                    int hallados = busqueda_secuencial_nombre(sys->arreglo_actual, sys->total_medicamentos, texto, indices, &m);
                    if (hallados > 0) {
                        Medicamento *sub = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)hallados);
                        if (sub != NULL) {
                            for (int i = 0; i < hallados; i++) {
                                sub[i] = sys->arreglo_actual[indices[i]];
                            }
                            printf("%sCoincidencias: %d (Comparaciones: %lld, Tiempo: %.4f ms)%s\n",
                                   ANSI_VERDE, hallados, m.comparaciones, m.tiempo_ms, ANSI_RESET);
                            mostrar_tabla_medicamentos(sub, hallados);
                            free(sub);
                        }
                    } else {
                        printf("%sSin coincidencias (Comparaciones: %lld).%s\n",
                               ANSI_AMARILLO, m.comparaciones, ANSI_RESET);
                    }
                    free(indices);
                }
            }
            pausar_terminal();
        } else if (opcion == 4) {
            if (sys->total_medicamentos <= 0) {
                printf("%sCatalogo vacio.%s\n", ANSI_AMARILLO, ANSI_RESET);
            } else {
                if (!esta_ordenado(sys->arreglo_actual, sys->total_medicamentos, CRITERIO_ID)) {
                    Metricas m_ord;
                    printf("%sAplicando preordenamiento por ID (MergeSort)...%s\n", ANSI_CYAN, ANSI_RESET);
                    ordenar_mergesort(sys->arreglo_actual, sys->total_medicamentos, CRITERIO_ID, &m_ord);
                    sys->criterio_orden_actual = CRITERIO_ID;
                }
                int id = leer_entero("ID a buscar: ", 1, 99999);
                Metricas m;
                int pos = busqueda_binaria_id(sys->arreglo_actual, sys->total_medicamentos, id, &m);
                if (pos >= 0) {
                    printf("%sEncontrado en indice %d (Comparaciones: %lld, Tiempo: %.4f ms):%s\n",
                           ANSI_VERDE, pos, m.comparaciones, m.tiempo_ms, ANSI_RESET);
                    mostrar_tabla_medicamentos(&sys->arreglo_actual[pos], 1);
                } else {
                    printf("%sNo encontrado (Comparaciones: %lld, Tiempo: %.4f ms).%s\n",
                           ANSI_AMARILLO, m.comparaciones, m.tiempo_ms, ANSI_RESET);
                }
            }
            pausar_terminal();
        } else if (opcion == 5) {
            if (sys->total_medicamentos <= 0) {
                printf("%sCatalogo vacio.%s\n", ANSI_AMARILLO, ANSI_RESET);
            } else {
                if (!esta_ordenado(sys->arreglo_actual, sys->total_medicamentos, CRITERIO_COSTO)) {
                    Metricas m_ord;
                    printf("%sAplicando preordenamiento por Costo (QuickSort Hoare)...%s\n", ANSI_CYAN, ANSI_RESET);
                    ordenar_quicksort_hoare(sys->arreglo_actual, sys->total_medicamentos, CRITERIO_COSTO, &m_ord);
                    sys->criterio_orden_actual = CRITERIO_COSTO;
                }
                int costo = leer_entero("Costo exacto a buscar ($): ", 1, 1000000);
                Metricas m;
                int pos = busqueda_binaria_costo(sys->arreglo_actual, sys->total_medicamentos, costo, &m);
                if (pos >= 0) {
                    printf("%sPrimera coincidencia en indice %d (Comparaciones: %lld, Tiempo: %.4f ms):%s\n",
                           ANSI_VERDE, pos, m.comparaciones, m.tiempo_ms, ANSI_RESET);
                    mostrar_tabla_medicamentos(&sys->arreglo_actual[pos], 1);
                } else {
                    printf("%sNo se encontro medicamento con costo $%d (Comparaciones: %lld).%s\n",
                           ANSI_AMARILLO, costo, m.comparaciones, ANSI_RESET);
                }
            }
            pausar_terminal();
        }
    } while (opcion != 0);
}

static void mostrar_dependencias_actuales(const SistemaFarmacia *sys) {
    if (sys->grafo == NULL || sys->grafo->num_vertices == 0) {
        printf("%sNo hay nodos en el grafo de dependencias.%s\n", ANSI_AMARILLO, ANSI_RESET);
        return;
    }

    int total = 0;
    printf("\n%sDependencias registradas (Requisito -> Dependiente):%s\n", ANSI_CYAN, ANSI_RESET);
    for (int u = 0; u < sys->grafo->num_vertices; u++) {
        int id_req = sys->grafo->ids_mapeados[u];
        Medicamento *med_req = avl_buscar(sys->catalogo_avl, id_req);
        NodoAdy *actual = sys->grafo->listas[u];
        while (actual != NULL) {
            int id_dep = sys->grafo->ids_mapeados[actual->destino];
            Medicamento *med_dep = avl_buscar(sys->catalogo_avl, id_dep);
            printf("  [%d] %s  --->  [%d] %s\n",
                   id_req, med_req ? med_req->nombre : "Desconocido",
                   id_dep, med_dep ? med_dep->nombre : "Desconocido");
            total++;
            actual = actual->siguiente;
        }
    }

    if (total == 0) {
        printf("  Ninguna dependencia configurada actualmente.\n");
    }
}

static void menu_prioridades_dependencias(SistemaFarmacia *sys) {
    int opcion;
    do {
        limpiar_pantalla();
        mostrar_banner();
        printf("\n%s[3] PRIORIDADES (HEAP) Y DEPENDENCIAS (GRAFO / ORDEN TOPOLOGICO)%s\n",
               ANSI_NEGRITA, ANSI_RESET);
        printf("1. Extraer ranking de prioridad mediante Monticulo Maximo (Heap)\n");
        printf("2. Listar dependencias entre medicamentos\n");
        printf("3. Agregar dependencia (validar ausencia de ciclos)\n");
        printf("4. Eliminar dependencia\n");
        printf("5. Calcular Orden Topologico de adquisicion\n");
        printf("0. Volver al menu principal\n");

        opcion = leer_entero("\nSeleccione una opcion: ", 0, 5);

        if (opcion == 1) {
            if (sys->total_medicamentos <= 0) {
                printf("%sCatalogo vacio.%s\n", ANSI_AMARILLO, ANSI_RESET);
            } else {
                HeapMaximo *heap = heap_crear(sys->total_medicamentos);
                if (heap != NULL) {
                    for (int i = 0; i < sys->total_medicamentos; i++) {
                        heap_insertar(heap, sys->arreglo_actual[i]);
                    }
                    int k = leer_entero("Cuantos medicamentos prioritarios desea extraer?: ",
                                        1, sys->total_medicamentos);
                    Medicamento *extraidos = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)k);
                    if (extraidos != NULL) {
                        int count = 0;
                        while (count < k && heap_extraer_max(heap, &extraidos[count])) {
                            count++;
                        }
                        printf("\n%sTop %d medicamentos extraidos del Monticulo Maximo:%s\n",
                               ANSI_VERDE, count, ANSI_RESET);
                        mostrar_tabla_medicamentos(extraidos, count);
                        free(extraidos);
                    }
                    heap_liberar(heap);
                }
            }
            pausar_terminal();
        } else if (opcion == 2) {
            mostrar_dependencias_actuales(sys);
            pausar_terminal();
        } else if (opcion == 3) {
            if (sys->total_medicamentos < 2) {
                printf("%sSe requieren al menos 2 medicamentos en el catalogo.%s\n",
                       ANSI_AMARILLO, ANSI_RESET);
            } else {
                int id_req = leer_entero("ID del medicamento requisito: ", 1, 99999);
                int id_dep = leer_entero("ID del medicamento dependiente: ", 1, 99999);

                if (grafo_agregar_dependencia(sys->grafo, id_req, id_dep)) {
                    int *orden = (int *)malloc(sizeof(int) * (size_t)sys->total_medicamentos);
                    if (orden != NULL && !grafo_orden_topologico(sys->grafo, orden)) {
                        grafo_eliminar_dependencia(sys->grafo, id_req, id_dep);
                        printf("%sError: la dependencia (%d -> %d) genera un ciclo invalido y fue rechazada.%s\n",
                               ANSI_ROJO, id_req, id_dep, ANSI_RESET);
                    } else {
                        printf("%sDependencia (%d -> %d) registrada correctamente.%s\n",
                               ANSI_VERDE, id_req, id_dep, ANSI_RESET);
                    }
                    free(orden);
                } else {
                    printf("%sNo se pudo agregar la dependencia (IDs invalidos, iguales o ya existente).%s\n",
                           ANSI_AMARILLO, ANSI_RESET);
                }
            }
            pausar_terminal();
        } else if (opcion == 4) {
            int id_req = leer_entero("ID del medicamento requisito: ", 1, 99999);
            int id_dep = leer_entero("ID del medicamento dependiente: ", 1, 99999);
            if (grafo_eliminar_dependencia(sys->grafo, id_req, id_dep)) {
                printf("%sDependencia eliminada.%s\n", ANSI_VERDE, ANSI_RESET);
            } else {
                printf("%sNo existe esa dependencia.%s\n", ANSI_AMARILLO, ANSI_RESET);
            }
            pausar_terminal();
        } else if (opcion == 5) {
            if (sys->total_medicamentos <= 0 || sys->grafo == NULL) {
                printf("%sCatalogo vacio.%s\n", ANSI_AMARILLO, ANSI_RESET);
            } else {
                int *orden = (int *)malloc(sizeof(int) * (size_t)sys->total_medicamentos);
                if (orden != NULL) {
                    if (grafo_orden_topologico(sys->grafo, orden)) {
                        printf("\n%sOrden topologico valido de adquisicion (Kahn):%s\n", ANSI_VERDE, ANSI_RESET);
                        for (int i = 0; i < sys->total_medicamentos; i++) {
                            Medicamento *med = avl_buscar(sys->catalogo_avl, orden[i]);
                            printf("  %2d. [%d] %s\n", i + 1, orden[i], med ? med->nombre : "");
                        }
                    } else {
                        printf("%sEl grafo contiene un ciclo; no existe orden topologico.%s\n",
                               ANSI_ROJO, ANSI_RESET);
                    }
                    free(orden);
                }
            }
            pausar_terminal();
        }
    } while (opcion != 0);
}

static void menu_optimizacion(SistemaFarmacia *sys) {
    if (sys->total_medicamentos <= 0) {
        limpiar_pantalla();
        mostrar_banner();
        printf("\n%sEl catalogo esta vacio. Agregue medicamentos primero.%s\n",
               ANSI_AMARILLO, ANSI_RESET);
        pausar_terminal();
        return;
    }

    int opcion;
    do {
        limpiar_pantalla();
        mostrar_banner();
        printf("\n%s[4] OPTIMIZACION DE COMPRAS BAJO PRESUPUESTO%s\n", ANSI_NEGRITA, ANSI_RESET);
        printf("1. Fuerza Bruta (busqueda exhaustiva + dependencias)\n");
        printf("2. Backtracking con poda (presupuesto + cota superior + dependencias)\n");
        printf("3. Programacion Dinamica (Mochila 0/1 clasica)\n");
        printf("4. Ejecutar las 3 estrategias y comparar\n");
        printf("0. Volver al menu principal\n");

        opcion = leer_entero("\nSeleccione una opcion: ", 0, 4);
        if (opcion == 0) {
            break;
        }

        int presupuesto = leer_entero("Ingrese el presupuesto disponible ($): ", 1, 500000);
        int n = 0;
        Medicamento *datos = exportar_catalogo_alineado(sys->catalogo_avl, &n);
        if (datos == NULL) {
            break;
        }

        if (opcion == 1) {
            ResultadoOptimizacion res = optimizar_fuerza_bruta(datos, n, presupuesto, sys->grafo);
            mostrar_resultado_optimizacion(datos, &res, "Fuerza Bruta");
            resultado_liberar(&res);
        } else if (opcion == 2) {
            ResultadoOptimizacion res = optimizar_backtracking(datos, n, presupuesto, sys->grafo);
            mostrar_resultado_optimizacion(datos, &res, "Backtracking con Poda");
            resultado_liberar(&res);
        } else if (opcion == 3) {
            ResultadoOptimizacion res = optimizar_mochila_dp(datos, n, presupuesto);
            mostrar_resultado_optimizacion(datos, &res, "Programacion Dinamica (Mochila 0/1)");
            resultado_liberar(&res);
        } else if (opcion == 4) {
            ResultadoOptimizacion r_fb = optimizar_fuerza_bruta(datos, n, presupuesto, sys->grafo);
            ResultadoOptimizacion r_bt = optimizar_backtracking(datos, n, presupuesto, sys->grafo);
            ResultadoOptimizacion r_dp = optimizar_mochila_dp(datos, n, presupuesto);

            mostrar_resultado_optimizacion(datos, &r_bt, "Backtracking (Con Dependencias)");
            mostrar_resultado_optimizacion(datos, &r_dp, "Mochila 0/1 DP (Sin Dependencias)");

            const char *nombres[3] = {
                "Fuerza Bruta (Dep.)",
                "Backtracking (Dep.)",
                "Mochila 0/1 DP"
            };
            Metricas metricas[3] = {r_fb.metricas, r_bt.metricas, r_dp.metricas};
            mostrar_tabla_comparativa(nombres, metricas, 3);

            resultado_liberar(&r_fb);
            resultado_liberar(&r_bt);
            resultado_liberar(&r_dp);
        }

        free(datos);
        pausar_terminal();
    } while (opcion != 0);
}

static void benchmark_ordenamiento(void) {
    int n = leer_entero("Tamano del lote sintetico (50 - 50000): ", 50, 50000);
    unsigned int semilla = (unsigned int)leer_entero("Semilla aleatoria (1 - 99999): ", 1, 99999);

    printf("\nCriterio de prueba:\n1. ID\n2. Costo\n3. Beneficio\n");
    CriterioOrden criterio = (CriterioOrden)leer_entero("Seleccione criterio: ", 1, 3);

    Medicamento *base = generar_lote_sintetico(n, 5000, semilla);
    Medicamento *copia = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)n);
    if (base == NULL || copia == NULL) {
        free(base);
        free(copia);
        printf("%sError de asignacion de memoria.%s\n", ANSI_ROJO, ANSI_RESET);
        return;
    }

    const char *nombres[6] = {
        "MergeSort",
        "QuickSort (Lomuto)",
        "QuickSort (Hoare)",
        "HeapSort",
        "CountingSort",
        "RadixSort"
    };
    Metricas metricas[6];

    memcpy(copia, base, sizeof(Medicamento) * (size_t)n);
    ordenar_mergesort(copia, n, criterio, &metricas[0]);

    memcpy(copia, base, sizeof(Medicamento) * (size_t)n);
    ordenar_quicksort_lomuto(copia, n, criterio, &metricas[1]);

    memcpy(copia, base, sizeof(Medicamento) * (size_t)n);
    ordenar_quicksort_hoare(copia, n, criterio, &metricas[2]);

    memcpy(copia, base, sizeof(Medicamento) * (size_t)n);
    ordenar_heapsort(copia, n, criterio, &metricas[3]);

    memcpy(copia, base, sizeof(Medicamento) * (size_t)n);
    ordenar_countingsort(copia, n, criterio, &metricas[4]);

    memcpy(copia, base, sizeof(Medicamento) * (size_t)n);
    ordenar_radixsort(copia, n, criterio, &metricas[5]);

    printf("\n%sResultados experimentales de ordenamiento (N = %d, Semilla = %u):%s\n",
           ANSI_VERDE, n, semilla, ANSI_RESET);
    mostrar_tabla_comparativa(nombres, metricas, 6);

    free(base);
    free(copia);
}

static void benchmark_optimizacion(void) {
    int n = leer_entero("Cantidad de medicamentos sinteticos (5 - 30): ", 5, 30);
    int presupuesto = leer_entero("Presupuesto de prueba ($): ", 100, 100000);
    unsigned int semilla = (unsigned int)leer_entero("Semilla aleatoria (1 - 99999): ", 1, 99999);

    Medicamento *lote = generar_lote_sintetico(n, 1000, semilla);
    if (lote == NULL) {
        printf("%sError generando lote sintetico.%s\n", ANSI_ROJO, ANSI_RESET);
        return;
    }

    ResultadoOptimizacion r_fb = optimizar_fuerza_bruta(lote, n, presupuesto, NULL);
    ResultadoOptimizacion r_bt = optimizar_backtracking(lote, n, presupuesto, NULL);
    ResultadoOptimizacion r_dp = optimizar_mochila_dp(lote, n, presupuesto);

    printf("\n%sResultados experimentales de optimizacion (N = %d, W = $%d, Semilla = %u):%s\n",
           ANSI_VERDE, n, presupuesto, semilla, ANSI_RESET);
    printf("Beneficio obtenido -> Fuerza Bruta: %d %s | Backtracking: %d %s | Mochila DP: %d\n",
           r_fb.beneficio_total, r_fb.completado ? "(Completo)" : "(Truncado)",
           r_bt.beneficio_total, r_bt.completado ? "(Completo)" : "(Truncado)",
           r_dp.beneficio_total);

    const char *nombres[3] = {
        "Fuerza Bruta",
        "Backtracking (Poda)",
        "Mochila 0/1 (DP)"
    };
    Metricas metricas[3] = {r_fb.metricas, r_bt.metricas, r_dp.metricas};
    mostrar_tabla_comparativa(nombres, metricas, 3);

    resultado_liberar(&r_fb);
    resultado_liberar(&r_bt);
    resultado_liberar(&r_dp);
    free(lote);
}

static void menu_laboratorio(void) {
    int opcion;
    do {
        limpiar_pantalla();
        mostrar_banner();
        printf("\n%s[5] LABORATORIO EXPERIMENTAL (BENCHMARKS REPRODUCIBLES)%s\n",
               ANSI_NEGRITA, ANSI_RESET);
        printf("1. Comparar algoritmos de ordenamiento con lote sintetico\n");
        printf("2. Comparar estrategias de optimizacion (Fuerza Bruta vs Backtracking vs DP)\n");
        printf("0. Volver al menu principal\n");

        opcion = leer_entero("\nSeleccione una opcion: ", 0, 2);
        if (opcion == 1) {
            benchmark_ordenamiento();
            pausar_terminal();
        } else if (opcion == 2) {
            benchmark_optimizacion();
            pausar_terminal();
        }
    } while (opcion != 0);
}

static void menu_persistencia(SistemaFarmacia *sys) {
    int opcion;
    do {
        limpiar_pantalla();
        mostrar_banner();
        printf("\n%s[6] PERSISTENCIA DE DATOS (CSV)%s\n", ANSI_NEGRITA, ANSI_RESET);
        printf("1. Guardar catalogo y dependencias en archivos CSV\n");
        printf("2. Recargar datos desde archivos CSV\n");
        printf("0. Volver al menu principal\n");

        opcion = leer_entero("\nSeleccione una opcion: ", 0, 2);
        if (opcion == 1) {
            int ok_med = guardar_medicamentos_csv(RUTA_MEDICAMENTOS, sys->catalogo_avl);
            int ok_dep = guardar_dependencias_csv(RUTA_DEPENDENCIAS, sys->grafo);
            if (ok_med == 0 && ok_dep == 0) {
                printf("%sDatos guardados correctamente en %s y %s.%s\n",
                       ANSI_VERDE, RUTA_MEDICAMENTOS, RUTA_DEPENDENCIAS, ANSI_RESET);
            } else {
                printf("%sError al escribir en los archivos CSV.%s\n", ANSI_ROJO, ANSI_RESET);
            }
            pausar_terminal();
        } else if (opcion == 2) {
            liberar_sistema(sys);
            inicializar_sistema(sys);
            printf("%sDatos recargados: %d medicamentos en memoria.%s\n",
                   ANSI_VERDE, sys->total_medicamentos, ANSI_RESET);
            pausar_terminal();
        }
    } while (opcion != 0);
}

int main(void) {
    SistemaFarmacia sistema;
    inicializar_sistema(&sistema);

    int opcion;
    do {
        limpiar_pantalla();
        mostrar_banner();
        printf("Registros activos en AVL: %s%d%s\n",
               ANSI_VERDE, sistema.total_medicamentos, ANSI_RESET);
        printf("\n%sMENU PRINCIPAL%s\n", ANSI_NEGRITA, ANSI_RESET);
        printf("1. Gestion de catalogo e indice AVL\n");
        printf("2. Busqueda y ordenamiento de medicamentos\n");
        printf("3. Prioridades (Heap) y grafo de dependencias\n");
        printf("4. Optimizacion de compras bajo presupuesto\n");
        printf("5. Laboratorio experimental (comparacion de estrategias)\n");
        printf("6. Guardar / Recargar datos CSV\n");
        printf("0. Salir\n");

        opcion = leer_entero("\nSeleccione una opcion: ", 0, 6);

        switch (opcion) {
            case 1:
                menu_catalogo_avl(&sistema);
                break;
            case 2:
                menu_busqueda_ordenamiento(&sistema);
                break;
            case 3:
                menu_prioridades_dependencias(&sistema);
                break;
            case 4:
                menu_optimizacion(&sistema);
                break;
            case 5:
                menu_laboratorio();
                break;
            case 6:
                menu_persistencia(&sistema);
                break;
            case 0:
                printf("\nLiberando memoria y cerrando DecisionLab...\n");
                break;
            default:
                break;
        }
    } while (opcion != 0);

    liberar_sistema(&sistema);
    return 0;
}