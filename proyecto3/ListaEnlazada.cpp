// ListaEnlazada.cpp
#include "ListaEnlazada.h"
#include "cliente.h"
#include "producto.h"
#include "detalle.h"
#include "factura.h"

template <typename T>
ListaEnlazada<T>::ListaEnlazada() {
    cabeza = nullptr;
    cantidad = 0;
}

template <typename T>
ListaEnlazada<T>::~ListaEnlazada() {
    vaciar();
}

template <typename T>
void ListaEnlazada<T>::insertar(T valor) {
    Nodo<T>* nuevo = new Nodo<T>(valor);
    if (cabeza == nullptr) {
        cabeza = nuevo;
    }
    else {
        Nodo<T>* temp = cabeza;
        while (temp->siguiente != nullptr) {
            temp = temp->siguiente;
        }
        temp->siguiente = nuevo;
    }
    cantidad++;
}

template <typename T>
void ListaEnlazada<T>::insertarEnPosicion(T valor, int posicion) {
    if (posicion < 0 || posicion > cantidad) return;

    Nodo<T>* nuevo = new Nodo<T>(valor);
    if (posicion == 0) {
        nuevo->siguiente = cabeza;
        cabeza = nuevo;
    }
    else {
        Nodo<T>* temp = cabeza;
        for (int i = 0; i < posicion - 1; i++) {
            temp = temp->siguiente;
        }
        nuevo->siguiente = temp->siguiente;
        temp->siguiente = nuevo;
    }
    cantidad++;
}

template <typename T>
T ListaEnlazada<T>::obtener(int indice) {
    if (indice < 0 || indice >= cantidad) {
        throw out_of_range("Indice fuera de rango");
    }
    Nodo<T>* temp = cabeza;
    for (int i = 0; i < indice; i++) {
        temp = temp->siguiente;
    }
    return temp->dato;
}

template <typename T>
T ListaEnlazada<T>::buscar(int codigo, int (*obtenerCodigo)(T)) {
    Nodo<T>* temp = cabeza;
    while (temp != nullptr) {
        if (obtenerCodigo(temp->dato) == codigo) {
            return temp->dato;
        }
        temp = temp->siguiente;
    }
    return nullptr;
}

template <typename T>
int ListaEnlazada<T>::buscarIndice(int codigo, int (*obtenerCodigo)(T)) {
    Nodo<T>* temp = cabeza;
    int indice = 0;
    while (temp != nullptr) {
        if (obtenerCodigo(temp->dato) == codigo) {
            return indice;
        }
        temp = temp->siguiente;
        indice++;
    }
    return -1;
}

template <typename T>
void ListaEnlazada<T>::eliminar(int indice) {
    if (indice < 0 || indice >= cantidad || cabeza == nullptr) return;

    Nodo<T>* temp = cabeza;
    if (indice == 0) {
        cabeza = cabeza->siguiente;
        delete temp;
    }
    else {
        Nodo<T>* previo = nullptr;
        for (int i = 0; i < indice; i++) {
            previo = temp;
            temp = temp->siguiente;
        }
        previo->siguiente = temp->siguiente;
        delete temp;
    }
    cantidad--;
}

template <typename T>
void ListaEnlazada<T>::eliminarPorCodigo(int codigo, int (*obtenerCodigo)(T)) {
    int indice = buscarIndice(codigo, obtenerCodigo);
    if (indice != -1) {
        eliminar(indice);
    }
}

template <typename T>
int ListaEnlazada<T>::getCantidad() {
    return cantidad;
}

template <typename T>
bool ListaEnlazada<T>::estaVacia() {
    return cabeza == nullptr;
}

template <typename T>
void ListaEnlazada<T>::vaciar() {
    while (cabeza != nullptr) {
        Nodo<T>* temp = cabeza;
        cabeza = cabeza->siguiente;
        delete temp;
    }
    cantidad = 0;
}
// Al FINAL de ListaEnlazada.cpp, después de TODAS las implementaciones

// Instanciaciones explícitas para los tipos que usas
template class ListaEnlazada<Cliente*>;
template class ListaEnlazada<Producto*>;
//template class ListaEnlazada<Detalle*>;   // ← Esta es la que falta
template class ListaEnlazada<Factura*>;