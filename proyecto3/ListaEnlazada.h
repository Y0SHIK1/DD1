// ListaEnlazada.h
#pragma once
#ifndef _LISTAENLAZADA_H_
#define _LISTAENLAZADA_H_

#include "nodo.h"
#include <iostream>
using namespace std;

template <typename T>
class ListaEnlazada {
private:
    Nodo<T>* cabeza;
    int cantidad;

public:
    ListaEnlazada();
    ~ListaEnlazada();

    void insertar(T valor);
    void insertarEnPosicion(T valor, int posicion);
    T obtener(int indice);
    T buscar(int codigo, int (*obtenerCodigo)(T));
    int buscarIndice(int codigo, int (*obtenerCodigo)(T));
    void eliminar(int indice);
    void eliminarPorCodigo(int codigo, int (*obtenerCodigo)(T));
    int getCantidad();
    bool estaVacia();
    void vaciar();
    Nodo<T>* getCabeza() { return cabeza; }
};

#endif