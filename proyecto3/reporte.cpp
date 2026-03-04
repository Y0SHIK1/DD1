// reporte.cpp
#include <iostream>
#include <cstdio>
#include "reporte.h"
#include "listado.h"

using namespace std;

Gestion* Reportes::gestion = nullptr;

void Reportes::setGestion(Gestion* g) {
    gestion = g;
}

void Reportes::facturasPorCliente() {
    int codigo, pos;
    double total = 0.0;

    system("cls");
    Listado::listar("Clientes");
    if (gestion->cantidad("Clientes") == 0) return;

    cout << "\nIngrese codigo de cliente: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, "Clientes");
    if (pos < 0) {
        cout << "Codigo no existe" << endl;
        return;
    }

    Cliente* c = gestion->getCliente(pos);
    cout << "\n=== FACTURAS DEL CLIENTE: " << c->getNombre() << " ===\n\n";
    cout << "FACTURA\tFECHA\t\tP.VTA\tIGV\tTOTAL\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < gestion->cantidad("Facturas"); i++) {
        Factura* f = gestion->getFactura(i);
        if (f->getCliente()->getCodigo() == codigo) {
            printf("%d\t%s\t%.2f\t%.2f\t%.2f\n",
                f->getCodigo(),
                "dd/mm/aaaa",
                f->getPrecioVenta(),
                f->getImpuesto(),
                f->getTotal());
            total += f->getTotal();
        }
    }
    cout << "----------------------------------------\n";
    printf("TOTAL FACTURADO: S/ %.2f\n", total);
}

void Reportes::facturasPorProducto() {
    int codigo, pos;
    double total = 0.0;

    system("cls");
    Listado::listar("Productos");
    if (gestion->cantidad("Productos") == 0) return;

    cout << "\nIngrese codigo de producto: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, "Productos");
    if (pos < 0) {
        cout << "Codigo no existe" << endl;
        return;
    }

    Producto* p = gestion->getProducto(pos);
    system("cls");
    cout << "=== FACTURAS QUE INCLUYEN: " << p->getNombre() << " ===\n\n";
    cout << "Producto: " << p->getCodigo() << " - " << p->getNombre() << "\n";
    cout << "Precio Unitario: S/ " << p->getPrecioVenta() << "\n\n";

    cout << "FACTURA\tCLIENTE\t\tCANTIDAD\tP.VENTA\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < gestion->cantidad("Facturas"); i++) {
        Factura* f = gestion->getFactura(i);
        for (int j = 0; j < f->getCantidadDetalles(); j++) {
            Detalle* d = f->getDetalle(j);
            if (d->getProducto()->getCodigo() == codigo) {
                printf("%d\t%d-%-10s\t%d\t\t%.2f\n",
                    f->getCodigo(),
                    f->getCliente()->getCodigo(),
                    f->getCliente()->getNombre().c_str(),
                    d->getCantidad(),
                    d->getPrecioVenta());
                total += d->getPrecioVenta();
            }
        }
    }
    cout << "----------------------------------------\n";
    printf("TOTAL VENDIDO: S/ %.2f\n", total);
}

void Reportes::montoVendidoPorProducto() {
    int numProd = gestion->cantidad("Productos");
    if (numProd == 0) {
        cout << "No hay productos registrados.\n";
        return;
    }

    int* cantidad = new int[numProd];
    double* total = new double[numProd];

    for (int i = 0; i < numProd; i++) {
        cantidad[i] = 0;
        total[i] = 0.0;
    }

    for (int i = 0; i < gestion->cantidad("Facturas"); i++) {
        Factura* f = gestion->getFactura(i);
        for (int j = 0; j < f->getCantidadDetalles(); j++) {
            Detalle* d = f->getDetalle(j);
            int pos = gestion->buscar(d->getProducto()->getCodigo(), "Productos");
            if (pos >= 0 && pos < numProd) {
                cantidad[pos] += d->getCantidad();
                total[pos] += d->getPrecioVenta();
            }
        }
    }

    cout << "\n=== MONTO VENDIDO POR PRODUCTO ===\n\n";
    cout << "CODIGO\tNOMBRE\t\tCANT\tPRECIO\tTOTAL\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < numProd; i++) {
        Producto* p = gestion->getProducto(i);
        printf("%d\t%-15s\t%d\t%.2f\t%.2f\n",
            p->getCodigo(),
            p->getNombre().c_str(),
            cantidad[i],
            p->getPrecioVenta(),
            total[i]);
    }

    delete[] cantidad;
    delete[] total;
}

void Reportes::montoVendidoPorCliente() {
    int numCli = gestion->cantidad("Clientes");
    if (numCli == 0) {
        cout << "No hay clientes registrados.\n";
        return;
    }

    double* acumulador = new double[numCli];

    for (int i = 0; i < numCli; i++) {
        acumulador[i] = 0.0;
    }

    for (int i = 0; i < gestion->cantidad("Facturas"); i++) {
        Factura* f = gestion->getFactura(i);
        int pos = gestion->buscar(f->getCliente()->getCodigo(), "Clientes");
        if (pos >= 0 && pos < numCli) {
            acumulador[pos] += f->getTotal();
        }
    }

    cout << "\n=== MONTO VENDIDO POR CLIENTE ===\n\n";
    cout << "CODIGO\tNOMBRE\t\tMONTO\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < numCli; i++) {
        Cliente* c = gestion->getCliente(i);
        printf("%d\t%-15s\t%.2f\n",
            c->getCodigo(),
            c->getNombre().c_str(),
            acumulador[i]);
    }

    delete[] acumulador;
}