#include <iostream>
#include <cstdio>
#include "listado.h"

using namespace std;

Gestion* Listado::gestion = nullptr;

void Listado::setGestion(Gestion* g) {
    gestion = g;
}

void Listado::listar(const string& titulo) {
    if (titulo == "Clientes") {
        if (gestion->cantidad("Clientes") == 0) {
            cout << "No hay clientes registrados.\n";
            return;
        }
        cout << "\n=== LISTA DE CLIENTES ===\n";
        cout << "CODIGO\tNOMBRE\n";
        cout << "----------------\n";
        for (int i = 0; i < gestion->cantidad("Clientes"); i++) {
            Cliente* c = gestion->getCliente(i);
            cout << c->getCodigo() << "\t" << c->getNombre() << "\n";
        }
    }
    else if (titulo == "Productos") {
        if (gestion->cantidad("Productos") == 0) {
            cout << "No hay productos registrados.\n";
            return;
        }
        cout << "\n=== LISTA DE PRODUCTOS ===\n";
        cout << "CODIGO\tNOMBRE\t\tCOSTO\tMARGEN\tP.VTA\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < gestion->cantidad("Productos"); i++) {
            Producto* p = gestion->getProducto(i);
            printf("%d\t%-15s\t%.2f\t%.2f\t%.2f\n",
                p->getCodigo(),
                p->getNombre().c_str(),
                p->getCosto(),
                p->getMargen(),
                p->getPrecioVenta());
        }
    }
    else if (titulo == "Facturas") {
        if (gestion->cantidad("Facturas") == 0) {
            cout << "No hay facturas registradas.\n";
            return;
        }
        cout << "\n=== LISTA DE FACTURAS ===\n";
        cout << "CODIGO\tCLIENTE\t\tP.VTA\tIGV\tTOTAL\n";
        cout << "----------------------------------------\n";
        for (int i = 0; i < gestion->cantidad("Facturas"); i++) {
            Factura* f = gestion->getFactura(i);
            printf("%d\t%d-%-10s\t%.2f\t%.2f\t%.2f\n",
                f->getCodigo(),
                f->getCliente()->getCodigo(),
                f->getCliente()->getNombre().c_str(),
                f->getPrecioVenta(),
                f->getImpuesto(),
                f->getTotal());
        }
    }
}