// nodo.h
#pragma once
#ifndef _NODO_H_
#define _NODO_H_

template <typename T>
struct Nodo {
    T dato;
    Nodo<T>* siguiente;

    Nodo(T valor) : dato(valor), siguiente(nullptr) {}
};

#endif