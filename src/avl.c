#include <stdlib.h>
#include "avl.h"

static int altura_nodo(NodoAVL *nodo) {
    return (nodo != NULL) ? nodo->altura : 0;
}

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static int factor_balance(NodoAVL *nodo) {
    if (nodo == NULL) {
        return 0;
    }
    return altura_nodo(nodo->izquierdo) - altura_nodo(nodo->derecho);
}

static NodoAVL *crear_nodo(Medicamento med) {
    NodoAVL *nuevo = (NodoAVL *)malloc(sizeof(NodoAVL));
    if (nuevo != NULL) {
        nuevo->dato = med;
        nuevo->altura = 1;
        nuevo->izquierdo = NULL;
        nuevo->derecho = NULL;
    }
    return nuevo;
}

static NodoAVL *rotacion_derecha(NodoAVL *y) {
    NodoAVL *x = y->izquierdo;
    NodoAVL *t2 = x->derecho;

    x->derecho = y;
    y->izquierdo = t2;

    y->altura = max_int(altura_nodo(y->izquierdo), altura_nodo(y->derecho)) + 1;
    x->altura = max_int(altura_nodo(x->izquierdo), altura_nodo(x->derecho)) + 1;

    return x;
}

static NodoAVL *rotacion_izquierda(NodoAVL *x) {
    NodoAVL *y = x->derecho;
    NodoAVL *t2 = y->izquierdo;

    y->izquierdo = x;
    x->derecho = t2;

    x->altura = max_int(altura_nodo(x->izquierdo), altura_nodo(x->derecho)) + 1;
    y->altura = max_int(altura_nodo(y->izquierdo), altura_nodo(y->derecho)) + 1;

    return y;
}

static NodoAVL *nodo_minimo(NodoAVL *nodo) {
    NodoAVL *actual = nodo;
    while (actual != NULL && actual->izquierdo != NULL) {
        actual = actual->izquierdo;
    }
    return actual;
}

NodoAVL *avl_insertar(NodoAVL *raiz, Medicamento med, int *insertado) {
    if (raiz == NULL) {
        NodoAVL *nuevo = crear_nodo(med);
        if (insertado != NULL) {
            *insertado = (nuevo != NULL) ? 1 : 0;
        }
        return nuevo;
    }

    if (med.id < raiz->dato.id) {
        raiz->izquierdo = avl_insertar(raiz->izquierdo, med, insertado);
    } else if (med.id > raiz->dato.id) {
        raiz->derecho = avl_insertar(raiz->derecho, med, insertado);
    } else {
        if (insertado != NULL) {
            *insertado = 0;
        }
        return raiz;
    }

    raiz->altura = 1 + max_int(altura_nodo(raiz->izquierdo), altura_nodo(raiz->derecho));
    int balance = factor_balance(raiz);

    if (balance > 1 && med.id < raiz->izquierdo->dato.id) {
        return rotacion_derecha(raiz);
    }
    if (balance < -1 && med.id > raiz->derecho->dato.id) {
        return rotacion_izquierda(raiz);
    }
    if (balance > 1 && med.id > raiz->izquierdo->dato.id) {
        raiz->izquierdo = rotacion_izquierda(raiz->izquierdo);
        return rotacion_derecha(raiz);
    }
    if (balance < -1 && med.id < raiz->derecho->dato.id) {
        raiz->derecho = rotacion_derecha(raiz->derecho);
        return rotacion_izquierda(raiz);
    }

    return raiz;
}

NodoAVL *avl_eliminar(NodoAVL *raiz, int id, int *eliminado) {
    if (raiz == NULL) {
        if (eliminado != NULL) {
            *eliminado = 0;
        }
        return NULL;
    }

    if (id < raiz->dato.id) {
        raiz->izquierdo = avl_eliminar(raiz->izquierdo, id, eliminado);
    } else if (id > raiz->dato.id) {
        raiz->derecho = avl_eliminar(raiz->derecho, id, eliminado);
    } else {
        if (eliminado != NULL) {
            *eliminado = 1;
        }

        if (raiz->izquierdo == NULL || raiz->derecho == NULL) {
            NodoAVL *temp = (raiz->izquierdo != NULL) ? raiz->izquierdo : raiz->derecho;
            if (temp == NULL) {
                free(raiz);
                return NULL;
            }
            *raiz = *temp;
            free(temp);
        } else {
            NodoAVL *sucesor = nodo_minimo(raiz->derecho);
            raiz->dato = sucesor->dato;
            raiz->derecho = avl_eliminar(raiz->derecho, sucesor->dato.id, NULL);
        }
    }

    raiz->altura = 1 + max_int(altura_nodo(raiz->izquierdo), altura_nodo(raiz->derecho));
    int balance = factor_balance(raiz);

    if (balance > 1 && factor_balance(raiz->izquierdo) >= 0) {
        return rotacion_derecha(raiz);
    }
    if (balance > 1 && factor_balance(raiz->izquierdo) < 0) {
        raiz->izquierdo = rotacion_izquierda(raiz->izquierdo);
        return rotacion_derecha(raiz);
    }
    if (balance < -1 && factor_balance(raiz->derecho) <= 0) {
        return rotacion_izquierda(raiz);
    }
    if (balance < -1 && factor_balance(raiz->derecho) > 0) {
        raiz->derecho = rotacion_derecha(raiz->derecho);
        return rotacion_izquierda(raiz);
    }

    return raiz;
}

Medicamento *avl_buscar(NodoAVL *raiz, int id) {
    NodoAVL *actual = raiz;
    while (actual != NULL) {
        if (id == actual->dato.id) {
            return &actual->dato;
        }
        actual = (id < actual->dato.id) ? actual->izquierdo : actual->derecho;
    }
    return NULL;
}

int avl_contar(NodoAVL *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + avl_contar(raiz->izquierdo) + avl_contar(raiz->derecho);
}

void avl_exportar_arreglo(NodoAVL *raiz, Medicamento *arreglo, int *indice) {
    if (raiz == NULL || arreglo == NULL || indice == NULL) {
        return;
    }
    avl_exportar_arreglo(raiz->izquierdo, arreglo, indice);
    arreglo[(*indice)++] = raiz->dato;
    avl_exportar_arreglo(raiz->derecho, arreglo, indice);
}

void avl_liberar(NodoAVL *raiz) {
    if (raiz == NULL) {
        return;
    }
    avl_liberar(raiz->izquierdo);
    avl_liberar(raiz->derecho);
    free(raiz);
}