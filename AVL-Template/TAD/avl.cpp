#include <stdio.h>
#include <iostream>
using namespace std;

class AVL {
private:
    struct NodoAVL {
        int dato;
        NodoAVL *izq, *der;
        int altura;
        NodoAVL(int d) : dato(d), izq(NULL), der(NULL), altura(1) {}
    };

    NodoAVL *raiz;

    int max(int a, int b) { return a > b ? a : b; }

    int altura(NodoAVL *n) { return n ? n->altura : 0; }

    int balance(NodoAVL *n) {
        if (!n) return 0;
        return altura(n->izq) - altura(n->der);
    }

    NodoAVL* rotacionHoraria(NodoAVL *B) {
        NodoAVL *A = B->izq;
        NodoAVL *T2 = A->der;
        A->der = B;  
        B->izq = T2;
        B->altura = 1 + max(altura(B->izq), altura(B->der));
        A->altura = 1 + max(altura(A->izq), altura(A->der));
        return A;
    }

    NodoAVL* rotacionAntiHoraria(NodoAVL* A) {
        NodoAVL *B = A->der;
        NodoAVL *T2 = B->izq;
        B->izq = A;  
        A->der = T2;
        A->altura = 1 + max(altura(A->izq), altura(A->der));
        B->altura = 1 + max(altura(B->izq), altura(B->der));
        return B;
    }

    NodoAVL* insertarAux(NodoAVL *nodo, int dato) {
        cout << "Insertando " << dato << " en insertarAux" << endl;
        if (!nodo) return new NodoAVL(dato);

        if (dato < nodo->dato)
            nodo->izq = insertarAux(nodo->izq, dato);
        else if (dato > nodo->dato)
            nodo->der = insertarAux(nodo->der, dato);
        else
            return nodo; // duplicado: no inserta

        nodo->altura = 1 + max(altura(nodo->izq), altura(nodo->der));

        int balanceo = balance(nodo);
        bool desbalanceoIzq = balanceo > 1;
        bool desbalanceoDer = balanceo < -1;

        // Izquierda-Izquierda
        if (desbalanceoIzq && dato < nodo->izq->dato)
            return rotacionHoraria(nodo);

        // Derecha-Derecha
        if (desbalanceoDer && dato > nodo->der->dato)
            return rotacionAntiHoraria(nodo);

        // Izquierda-Derecha
        if (desbalanceoIzq && dato > nodo->izq->dato) {
            nodo->izq = rotacionAntiHoraria(nodo->izq);
            return rotacionHoraria(nodo);
        }

        // Derecha-Izquierda
        if (desbalanceoDer && dato < nodo->der->dato) {
            nodo->der = rotacionHoraria(nodo->der);
            return rotacionAntiHoraria(nodo);
        }

        return nodo;
    }

    void inOrdenAux(NodoAVL *nodo) {
        if (!nodo) return;
        inOrdenAux(nodo->izq);
        cout << nodo->dato << " ";
        inOrdenAux(nodo->der);
    }

    void destruir(NodoAVL* n) {
        if (!n) return;
        destruir(n->izq);
        destruir(n->der);
        delete n;
    }

public:
    AVL() : raiz(NULL) {}
    ~AVL() { destruir(raiz); }

    void insertar(int dato) {
        cout << "Insertando " << dato << endl;
        raiz = insertarAux(raiz, dato);
    }

    void inOrder() {
        cout << "InOrder: ";
        inOrdenAux(raiz);
        cout << "\n";
    }
};