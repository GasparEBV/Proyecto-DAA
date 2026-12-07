#ifndef MODELOS_H
#define MODELOS_H

#define MAX_NOMBRE 64
#define MAX_CATEGORIA 32
#define MAX_BENEFICIO 100
#define LIMITE_ESTADOS_EXHAUSTIVO 50000000LL

typedef enum {
    CRITERIO_ID = 1,
    CRITERIO_COSTO = 2,
    CRITERIO_BENEFICIO = 3
} CriterioOrden;

typedef struct {
    int id;
    char nombre[MAX_NOMBRE];
    char categoria[MAX_CATEGORIA];
    int costo;
    int beneficio;
} Medicamento;

typedef struct {
    double tiempo_ms;
    long long comparaciones;
    long long intercambios;
    long long estados_explorados;
} Metricas;

typedef struct {
    int *indices_seleccionados;
    int cantidad_seleccionada;
    int costo_total;
    int beneficio_total;
    int presupuesto_disponible;
    int completado;
    Metricas metricas;
} ResultadoOptimizacion;

#endif