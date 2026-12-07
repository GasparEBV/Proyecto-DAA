#ifndef AVL_H
#define AVL_H

#include "modelos.h"

typedef struct NodoAVL {
    Medicamento dato;
    int altura;
    struct NodoAVL *izquierdo;
    struct NodoAVL *derecho;
} NodoAVL;

NodoAVL *avl_insertar(NodoAVL *raiz, Medicamento med, int *insertado);
NodoAVL *avl_eliminar(NodoAVL *raiz, int id, int *eliminado);
Medicamento *avl_buscar(NodoAVL *raiz, int id);
int avl_contar(NodoAVL *raiz);
void avl_exportar_arreglo(NodoAVL *raiz, Medicamento *arreglo, int *indice);
void avl_liberar(NodoAVL *raiz);

#endif