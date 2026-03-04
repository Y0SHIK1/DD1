#include <iostream>
#include "listado.h"

using namespace std;

Gestion* Listado::gestion = nullptr;

void Listado::setGestion(Gestion* g) {
    gestion = g;
}

void Listado::listar(string titulo) {

    if (gestion == nullptr) {
        cout << "ERROR: Gestion no inicializada en Listado\n";
        return;
    }

    if (titulo == "Clientes") {
        cout << "CODIGO\tNOMBRE\n";
        for (int i = 0; i < gestion->getNumClientes(); i++) {
            cout << gestion->getClientes()[i]->getCodigo() << "\t"
                << gestion->getClientes()[i]->getNombre() << "\n";
        }
    }

    if (titulo == "Productos") {
        cout << "CODIGO\tNOMBRE\tCOSTO\tMARGEN\tP.VTA\n";
        for (int i = 0; i < gestion->getNumProductos(); i++) {
            Producto* p = gestion->getProductos()[i];
            cout << p->getCodigo() << "\t"
                << p->getNombre() << "\t"
                << p->getCosto() << "\t"
                << p->getMargen() << "\t"
                << p->getPrecioVenta() << "\n";
        }
    }

    if (titulo == "Facturas") {
        cout << "CODIGO\tCLIENTE\tP.VTA\tIGV\tTOTAL\n";
        for (int i = 0; i < gestion->getNumFacturas(); i++) {
            Factura* f = gestion->getFacturas()[i];
            cout << f->getCodigo() << "\t"
                << f->getCliente()->getNombre() << "\t"
                << f->getPrecioVenta() << "\t"
                << f->getImpuesto() << "\t"
                << f->getTotal() << "\n";
        }
    }
}