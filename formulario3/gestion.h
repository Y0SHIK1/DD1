#pragma once
#ifndef _GESTION_H_
#define _GESTION_H_

#include "factura.h"
#include "producto.h"
#include "ListaEnlazada.h"
using namespace System;
using namespace System::Data;

// Enumeración para identificar el tipo de entidad
public enum class Tipo {
    PorCliente,
    PorProducto,
    PorFactura
};

// Funciones auxiliares para obtener códigos (necesarias para ListaEnlazada)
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

    // Métodos de utilidad
    bool pregunta(System::String^ titulo);
    int buscar(int codigo, Tipo tipo);

    // Métodos de inicialización y limpieza
    void inicializar();
    void eliminarEntidades();
    void resetear();

    // Métodos CRUD
    void eliminar(Tipo tipo, int codigo);
    void ingresar(Cliente* cliente);
    void ingresar(Producto* producto);
    void ingresar(Factura* factura);

    // Métodos para listar (retornan DataTable para enlazar a controles)
    DataTable^ listar(Tipo tipo);
    DataTable^ reporteFacturas(int codigo, Tipo tipo);
    DataTable^ reporteMonto(Tipo tipo);

    // Métodos para acceder a elementos individuales
    Cliente* getCliente(int indice);
    Producto* getProducto(int indice);
    Factura* getFactura(int indice);

    // Getters para las listas completas (si se necesitan)
    ListaEnlazada<Cliente*>& getClientes() { return clientes; }
    ListaEnlazada<Producto*>& getProductos() { return productos; }
    ListaEnlazada<Factura*>& getFacturas() { return facturas; }
};

#endif