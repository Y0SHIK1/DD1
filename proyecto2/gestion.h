#pragma once
#include "cliente.h"
#include "producto.h"
#include "factura.h"

class Gestion {
private:
    Cliente* clientes[100];
    Producto* productos[100];
    Factura* facturas[100];

    int numClientes;
    int numProductos;
    int numFacturas;

public:
    Gestion();
    ~Gestion();

    Cliente** getClientes();
    Producto** getProductos();
    Factura** getFacturas();

    int& getNumClientes();
    int& getNumProductos();
    int& getNumFacturas();

    int buscar(int codigo, string titulo) const;
    int cantidad(string titulo) const;
    bool pregunta(string mensaje) const;

    void inicializar();
    void eliminarEntidades() const;
    void resetear();

    void operaciones(string titulo) const;
    void reportes() const;
};
