#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivos.h"

static void recortar_salto(char *linea) {
    linea[strcspn(linea, "\r\n")] = '\0';
}

static int parsear_linea_medicamento(char *linea, Medicamento *med) {
    char *campos[5];
    int count = 0;
    char *inicio = linea;

    for (char *p = linea; ; p++) {
        if (*p == ',' || *p == '\0') {
            if (count < 5) {
                campos[count++] = inicio;
            }
            if (*p == '\0') {
                break;
            }
            *p = '\0';
            inicio = p + 1;
        }
    }

    if (count != 5) {
        return 0;
    }

    med->id = (int)strtol(campos[0], NULL, 10);
    strncpy(med->nombre, campos[1], MAX_NOMBRE - 1);
    med->nombre[MAX_NOMBRE - 1] = '\0';
    strncpy(med->categoria, campos[2], MAX_CATEGORIA - 1);
    med->categoria[MAX_CATEGORIA - 1] = '\0';
    med->costo = (int)strtol(campos[3], NULL, 10);
    med->beneficio = (int)strtol(campos[4], NULL, 10);

    if (med->id <= 0 || med->costo <= 0 || med->beneficio < 0 || med->beneficio > MAX_BENEFICIO) {
        return 0;
    }

    return 1;
}

int cargar_medicamentos_csv(const char *ruta, NodoAVL **raiz) {
    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) {
        return -1;
    }

    char linea[256];
    int cargados = 0;
    int es_primera = 1;

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        recortar_salto(linea);
        if (linea[0] == '\0') {
            continue;
        }

        if (es_primera) {
            es_primera = 0;
            if (strncmp(linea, "id,", 3) == 0 || strncmp(linea, "ID,", 3) == 0) {
                continue;
            }
        }

        Medicamento med;
        if (parsear_linea_medicamento(linea, &med)) {
            int insertado = 0;
            *raiz = avl_insertar(*raiz, med, &insertado);
            if (insertado) {
                cargados++;
            }
        }
    }

    fclose(archivo);
    return cargados;
}

int guardar_medicamentos_csv(const char *ruta, NodoAVL *raiz) {
    FILE *archivo = fopen(ruta, "w");
    if (archivo == NULL) {
        return -1;
    }

    fprintf(archivo, "id,nombre,categoria,costo,beneficio\n");

    int total = avl_contar(raiz);
    if (total > 0) {
        Medicamento *arr = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)total);
        if (arr == NULL) {
            fclose(archivo);
            return -1;
        }

        int indice = 0;
        avl_exportar_arreglo(raiz, arr, &indice);

        for (int i = 0; i < total; i++) {
            fprintf(archivo, "%d,%s,%s,%d,%d\n",
                    arr[i].id,
                    arr[i].nombre,
                    arr[i].categoria,
                    arr[i].costo,
                    arr[i].beneficio);
        }

        free(arr);
    }

    fclose(archivo);
    return 0;
}

int cargar_dependencias_csv(const char *ruta, GrafoDependencias *grafo) {
    if (grafo == NULL) {
        return -1;
    }

    FILE *archivo = fopen(ruta, "r");
    if (archivo == NULL) {
        return -1;
    }

    char linea[128];
    int cargadas = 0;
    int es_primera = 1;

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        recortar_salto(linea);
        if (linea[0] == '\0') {
            continue;
        }

        if (es_primera) {
            es_primera = 0;
            if (strncmp(linea, "id_requisito", 12) == 0) {
                continue;
            }
        }

        char *coma = strchr(linea, ',');
        if (coma == NULL) {
            continue;
        }

        *coma = '\0';
        int id_req = (int)strtol(linea, NULL, 10);
        int id_dep = (int)strtol(coma + 1, NULL, 10);

        if (grafo_agregar_dependencia(grafo, id_req, id_dep)) {
            cargadas++;
        }
    }

    fclose(archivo);
    return cargadas;
}

int guardar_dependencias_csv(const char *ruta, const GrafoDependencias *grafo) {
    if (grafo == NULL) {
        return -1;
    }

    FILE *archivo = fopen(ruta, "w");
    if (archivo == NULL) {
        return -1;
    }

    fprintf(archivo, "id_requisito,id_dependiente\n");

    for (int i = 0; i < grafo->num_vertices; i++) {
        int id_origen = grafo->ids_mapeados[i];
        NodoAdy *actual = grafo->listas[i];
        while (actual != NULL) {
            int id_destino = grafo->ids_mapeados[actual->destino];
            fprintf(archivo, "%d,%d\n", id_origen, id_destino);
            actual = actual->siguiente;
        }
    }

    fclose(archivo);
    return 0;
}

Medicamento *generar_lote_sintetico(int cantidad, int costo_maximo, unsigned int semilla) {
    if (cantidad <= 0 || costo_maximo < 50) {
        return NULL;
    }

    const char *bases[] = {
        "Amoxicilina", "Ibuprofeno", "Paracetamol", "Omeprazol",
        "Insulina", "Losartan", "Metformina", "Ceftriaxona",
        "Solucion Salina", "Jeringa Esteril", "Salbutamol", "Loratadina"
    };
    const char *categorias[] = {
        "Antibiotico", "Analgesico", "Gastro", "Inyectable",
        "Cronico", "Curacion", "Respiratorio", "Antihistaminico"
    };

    int num_bases = (int)(sizeof(bases) / sizeof(bases[0]));
    int num_categorias = (int)(sizeof(categorias) / sizeof(categorias[0]));

    Medicamento *lote = (Medicamento *)malloc(sizeof(Medicamento) * (size_t)cantidad);
    if (lote == NULL) {
        return NULL;
    }

    srand(semilla);

    for (int i = 0; i < cantidad; i++) {
        lote[i].id = 1000 + i;
        snprintf(lote[i].nombre, MAX_NOMBRE, "%s Lote-%d",
                 bases[rand() % num_bases], i + 1);
        strncpy(lote[i].categoria, categorias[rand() % num_categorias], MAX_CATEGORIA - 1);
        lote[i].categoria[MAX_CATEGORIA - 1] = '\0';
        lote[i].costo = 50 + (rand() % (costo_maximo - 49));
        lote[i].beneficio = 10 + (rand() % (MAX_BENEFICIO - 9));
    }

    return lote;
}