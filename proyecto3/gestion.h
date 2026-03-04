#pragma once
#ifndef _GESTION_H_
#define _GESTION_H_

#include "factura.h"
#include "producto.h"
#include "ListaEnlazada.h"
#include <string>
using namespace std;

// Funciones auxiliares para obtener códigos
int obtenerCodigoCliente(Cliente* c);
int obtenerCodigoProducto(Producto* p);
int obtenerCodigoFactura(Factura* f);

class Gestion {
private:
    ListaEnlazada<Cliente*> clientes;
    ListaEnlazada<Producto*> productos;
    ListaEnlazada<Factura*> facturas;

public:
    Gestion();
    ~Gestion();
    int buscar(int, string);
    int cantidad(string);
    bool pregunta(string);

    void inicializar();
    void eliminarEntidades();
    void resetear();

    void operaciones(string);
    void reportes();
    void listar(string);

    // Getters para acceder a elementos individuales
    Cliente* getCliente(int indice);
    Producto* getProducto(int indice);
    Factura* getFactura(int indice);

    // Getters para las listas (si se necesitan)
    ListaEnlazada<Cliente*>& getClientes() { return clientes; }
    ListaEnlazada<Producto*>& getProductos() { return productos; }
    ListaEnlazada<Factura*>& getFacturas() { return facturas; }
};

#endif