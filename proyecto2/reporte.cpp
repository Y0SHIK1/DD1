#include <iostream>
#include "reporte.h"
#include "listado.h"

using namespace std;

Gestion* Reportes::gestion = nullptr;

void Reportes::setGestion(Gestion* g) {
    gestion = g;
}

void Reportes::facturasPorCliente() {

    int codigo, pos;
    double precioVenta = 0.0, impuesto = 0.0, total = 0.0;
    Listado::listar("Clientes");
    if (gestion->cantidad("Clientes") == 0) return;
    cout << "Ingrese codigo de cliente: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, "Clientes");
    if (pos < 0) {
        cout << "Cliente no existe\n";
        return;
    }

    cout << "\nCODIGO\tCLIENTE\tP.VENTA\tIMP.18%\tTOTAL\n";
    for (int i = 0; i < gestion->getNumFacturas(); i++) {
        Factura* f = gestion->getFacturas()[i];
        if (f->getCliente()->getCodigo() == codigo) {
            cout << f->getCodigo() << "\t"
                << f->getCliente()->getNombre() << "\t"
                << f->getPrecioVenta() << "\t"
                << f->getImpuesto() << "\t"
                << f->getTotal() << "\n";
            precioVenta += f->getPrecioVenta();
            impuesto += f->getImpuesto();
            total += f->getTotal();
        }
    }

    cout << "\nP. VENTA: " << precioVenta << "\n";
    cout << "\nIMP. 18%: " << impuesto << "\n";
    cout << "\nTOTAL   : " << total << "\n";
}

void Reportes::facturasPorProducto() {

    int codigo, pos, cant = 0;
    double total = 0.0;
    Listado::listar("Productos");
    if (gestion->cantidad("Productos") == 0) return;
    cout << "Ingrese codigo de producto: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, "Productos");
    if (pos < 0) {
        cout << "Producto no existe\n";
        return;
    }

    cout << "\nCODIGO\tCLIENTE\tCANT.\tTOTAL\n";
    for (int i = 0; i < gestion->getNumFacturas(); i++) {
        Factura* f = gestion->getFacturas()[i];
        for (int j = 0; j < f->getItems(); j++) {
            Detalle* d = f->getDetalles()[j];
            if (d->getProducto()->getCodigo() == codigo) {
                cout << f->getCodigo() << "\t"
                    << f->getCliente()->getNombre() << "\t"
                    << d->getCantidad() << "\t"
                    << d->getPrecioVenta() << "\n";
                cant += d->getCantidad();
                total += d->getPrecioVenta();
            }
        }
    }

    cout << "\nCANT.: " << cant << "\n";
    cout << "TOTAL: " << total << "\n";
}

void Reportes::montoVendidoPorProducto() {

    cout << "\nCODIGO\tPRODUCT\tTOTAL\n";
    for (int i = 0; i < gestion->getNumProductos(); i++) {
        Producto* p = gestion->getProductos()[i];
        double total = 0.0;

        for (int j = 0; j < gestion->getNumFacturas(); j++) {
            Factura* f = gestion->getFacturas()[j];
            for (int k = 0; k < f->getItems(); k++) {
                Detalle* d = f->getDetalles()[k];
                if (d->getProducto()->getCodigo() == p->getCodigo()) {
                    total += d->getPrecioVenta();
                }
            }
        }

        cout << p->getCodigo() << "\t"
            << p->getNombre() << "\t"
            << total << "\n";
    }
}

void Reportes::montoVendidoPorCliente() {

    cout << "\nCODIGO\tCLIENTE\tTOTAL\n";
    for (int i = 0; i < gestion->getNumClientes(); i++) {
        Cliente* c = gestion->getClientes()[i];
        double total = 0.0;

        for (int j = 0; j < gestion->getNumFacturas(); j++) {
            Factura* f = gestion->getFacturas()[j];
            if (f->getCliente()->getCodigo() == c->getCodigo()) {
                total += f->getTotal();
            }
        }

        cout << c->getCodigo() << "\t"
            << c->getNombre() << "\t"
            << total << "\n";
    }
}