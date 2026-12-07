#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include "interfaz.h"

static void limpiar_buffer_entrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void limpiar_pantalla(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void pausar_terminal(void) {
    printf("\n%sPresione ENTER para continuar...%s", ANSI_CYAN, ANSI_RESET);
    fflush(stdout);
    limpiar_buffer_entrada();
}

int leer_entero(const char *mensaje, int min, int max) {
    char buffer[64];
    char *fin;
    long valor;

    while (1) {
        printf("%s", mensaje);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return min;
        }

        if (strchr(buffer, '\n') == NULL) {
            limpiar_buffer_entrada();
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (buffer[0] == '\0') {
            printf("%sError: la entrada no puede estar vacia.%s\n", ANSI_ROJO, ANSI_RESET);
            continue;
        }

        errno = 0;
        valor = strtol(buffer, &fin, 10);

        while (isspace((unsigned char)*fin)) {
            fin++;
        }

        if (*fin != '\0' || errno == ERANGE || valor < min || valor > max) {
            printf("%sError: ingrese un numero entero entre %d y %d.%s\n",
                   ANSI_ROJO, min, max, ANSI_RESET);
            continue;
        }

        return (int)valor;
    }
}

void leer_cadena(const char *mensaje, char *buffer, int tamano) {
    while (1) {
        printf("%s", mensaje);
        fflush(stdout);

        if (fgets(buffer, tamano, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }

        if (strchr(buffer, '\n') == NULL) {
            limpiar_buffer_entrada();
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';

        int solo_espacios = 1;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isspace((unsigned char)buffer[i])) {
                solo_espacios = 0;
                break;
            }
        }

        if (buffer[0] == '\0' || solo_espacios) {
            printf("%sError: el texto no puede estar vacio.%s\n", ANSI_ROJO, ANSI_RESET);
            continue;
        }

        return;
    }
}

void mostrar_banner(void) {
    printf("%s%s========================================================================%s\n",
           ANSI_NEGRITA, ANSI_CYAN, ANSI_RESET);
    printf("%s%s  DECISIONLAB | SISTEMA DE OPTIMIZACION DE COMPRAS FARMACEUTICAS        %s\n",
           ANSI_NEGRITA, ANSI_CYAN, ANSI_RESET);
    printf("%s%s========================================================================%s\n",
           ANSI_NEGRITA, ANSI_CYAN, ANSI_RESET);
}

void mostrar_tabla_medicamentos(const Medicamento *arr, int n) {
    if (arr == NULL || n <= 0) {
        printf("%sNo hay medicamentos registrados para mostrar.%s\n", ANSI_AMARILLO, ANSI_RESET);
        return;
    }

    printf("\n%s+------+--------------------------------+--------------------+----------+-----------+%s\n",
           ANSI_CYAN, ANSI_RESET);
    printf("%s| %-4s | %-30s | %-18s | %-8s | %-9s |%s\n",
           ANSI_NEGRITA, "ID", "Nombre", "Categoria", "Costo", "Beneficio", ANSI_RESET);
    printf("%s+------+--------------------------------+--------------------+----------+-----------+%s\n",
           ANSI_CYAN, ANSI_RESET);

    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-30.30s | %-18.18s | $%-7d | %6d/100 |\n",
               arr[i].id,
               arr[i].nombre,
               arr[i].categoria,
               arr[i].costo,
               arr[i].beneficio);
    }

    printf("%s+------+--------------------------------+--------------------+----------+-----------+%s\n",
           ANSI_CYAN, ANSI_RESET);
    printf("Total de registros: %d\n", n);
}

void mostrar_resultado_optimizacion(const Medicamento *arr, const ResultadoOptimizacion *res, const char *nombre_estrategia) {
    if (res == NULL) {
        return;
    }

    printf("\n%s%s--- RESULTADO DE OPTIMIZACION: %s ---%s\n",
           ANSI_NEGRITA, ANSI_CYAN, nombre_estrategia, ANSI_RESET);

    if (!res->completado) {
        printf("%sEstado: Ejecucion detenida por alcanzar el limite maximo de estados (%lld).%s\n",
               ANSI_AMARILLO, LIMITE_ESTADOS_EXHAUSTIVO, ANSI_RESET);
    } else {
        printf("%sEstado: Solucion optima encontrada.%s\n", ANSI_VERDE, ANSI_RESET);
    }

    int restante = res->presupuesto_disponible - res->costo_total;
    double porcentaje = 0.0;
    if (res->presupuesto_disponible > 0) {
        porcentaje = ((double)res->costo_total / (double)res->presupuesto_disponible) * 100.0;
    }

    int bloques = (int)(porcentaje / 5.0);
    if (bloques > 20) {
        bloques = 20;
    }

    printf("Presupuesto disponible : $%d\n", res->presupuesto_disponible);
    printf("Costo total asignado   : $%d\n", res->costo_total);
    printf("Presupuesto restante   : $%d\n", restante);
    printf("Beneficio acumulado    : %s%d pts%s\n", ANSI_VERDE, res->beneficio_total, ANSI_RESET);
    printf("Uso del presupuesto    : [");
    for (int i = 0; i < 20; i++) {
        if (i < bloques) {
            printf("%s#%s", ANSI_VERDE, ANSI_RESET);
        } else {
            printf("-");
        }
    }
    printf("] %.1f%%\n", porcentaje);

    if (res->cantidad_seleccionada > 0 && res->indices_seleccionados != NULL && arr != NULL) {
        printf("\n%sMedicamentos seleccionados (%d):%s\n",
               ANSI_NEGRITA, res->cantidad_seleccionada, ANSI_RESET);
        printf("+------+--------------------------------+--------------------+----------+-----------+\n");
        printf("| %-4s | %-30s | %-18s | %-8s | %-9s |\n",
               "ID", "Nombre", "Categoria", "Costo", "Beneficio");
        printf("+------+--------------------------------+--------------------+----------+-----------+\n");

        for (int i = 0; i < res->cantidad_seleccionada; i++) {
            int idx = res->indices_seleccionados[i];
            printf("| %-4d | %-30.30s | %-18.18s | $%-7d | %6d/100 |\n",
                   arr[idx].id,
                   arr[idx].nombre,
                   arr[idx].categoria,
                   arr[idx].costo,
                   arr[idx].beneficio);
        }
        printf("+------+--------------------------------+--------------------+----------+-----------+\n");
    } else {
        printf("\n%sNingun medicamento pudo seleccionarse dentro del presupuesto.%s\n",
               ANSI_AMARILLO, ANSI_RESET);
    }

    printf("\n%sMetricas de ejecucion:%s Tiempo: %.4f ms | Comparaciones: %lld | Estados: %lld\n",
           ANSI_CYAN, ANSI_RESET,
           res->metricas.tiempo_ms,
           res->metricas.comparaciones,
           res->metricas.estados_explorados);
}

void mostrar_tabla_comparativa(const char **nombres, const Metricas *metricas, int total) {
    if (nombres == NULL || metricas == NULL || total <= 0) {
        return;
    }

    printf("\n%s+--------------------------+--------------+-----------------+-----------------+-----------------+%s\n",
           ANSI_CYAN, ANSI_RESET);
    printf("%s| %-24s | %-12s | %-15s | %-15s | %-15s |%s\n",
           ANSI_NEGRITA, "Estrategia", "Tiempo (ms)", "Comparaciones", "Intercambios", "Estados", ANSI_RESET);
    printf("%s+--------------------------+--------------+-----------------+-----------------+-----------------+%s\n",
           ANSI_CYAN, ANSI_RESET);

    for (int i = 0; i < total; i++) {
        printf("| %-24.24s | %12.4f | %15lld | %15lld | %15lld |\n",
               nombres[i],
               metricas[i].tiempo_ms,
               metricas[i].comparaciones,
               metricas[i].intercambios,
               metricas[i].estados_explorados);
    }

    printf("%s+--------------------------+--------------+-----------------+-----------------+-----------------+%s\n",
           ANSI_CYAN, ANSI_RESET);
}