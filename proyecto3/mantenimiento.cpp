// mantenimiento.cpp
#include <iostream>
#include <string>
#include <cstdlib>
#include "mantenimiento.h"
#include "listado.h"

using namespace std;

Gestion* Mantenimiento::gestion = nullptr;

void Mantenimiento::setGestion(Gestion* g) {
    gestion = g;
}

void Mantenimiento::ingresar(const string& titulo) {
    int codigo, pos;
    string nombre;
    int cantidad;
    double valor;

    system("cls");
    Listado::listar(titulo);
    cout << "\n\tIngresar " << titulo << "\n\n";
    cout << "Ingrese Codigo: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos >= 0) {
        cout << "Ya existe codigo" << endl;
        return;
    }

    if (titulo == "Clientes") {
        cin.ignore();
        cout << "Ingrese Nombre: ";
        getline(cin, nombre);

        gestion->getClientes().insertar(new Cliente(codigo, nombre));
        cout << "\nCliente ingresado correctamente.\n";
    }
    else if (titulo == "Productos") {
        cin.ignore();
        cout << "Ingrese Nombre: ";
        getline(cin, nombre);

        cout << "Ingrese Costo: ";
        cin >> valor;

        cout << "Ingrese Margen (ej: 0.3 para 30%): ";
        cin >> valor;

        gestion->getProductos().insertar(new Producto(codigo, nombre, valor, valor));
        cout << "\nProducto ingresado correctamente.\n";
    }
    else if (titulo == "Facturas") {
        Factura* factura = new Factura();
        factura->setCodigo(codigo);

        cout << "\n--- Seleccion de Cliente ---\n";
        Listado::listar("Clientes");
        if (gestion->cantidad("Clientes") == 0) {
            cout << "No hay clientes registrados.\n";
            delete factura;
            return;
        }

        cout << "Ingrese Codigo de Cliente: ";
        cin >> codigo;
        pos = gestion->buscar(codigo, "Clientes");
        if (pos < 0) {
            cout << "No existe codigo de cliente" << endl;
            delete factura;
            return;
        }
        factura->setCliente(gestion->getCliente(pos));

        int codigoProducto;
        int cant;

        do {
            system("cls");
            cout << "Factura #" << factura->getCodigo() << endl;
            cout << "Cliente: " << factura->getCliente()->getCodigo() << " - "
                << factura->getCliente()->getNombre() << endl;
            cout << "----------------------------------------\n";

            if (factura->getCantidadDetalles() > 0) {
                cout << "Detalles ingresados:\n";
                for (int i = 0; i < factura->getCantidadDetalles(); i++) {
                    Detalle* d = factura->getDetalle(i);
                    cout << "  - " << d->getProducto()->getNombre()
                        << " x " << d->getCantidad()
                        << " = S/ " << d->getPrecioVenta() << endl;
                }
                cout << "----------------------------------------\n";
            }

            Listado::listar("Productos");
            if (gestion->cantidad("Productos") == 0) {
                cout << "No hay productos registrados. No se puede continuar.\n";
                break;
            }

            cout << "Ingrese Codigo de Producto [0 para terminar]: ";
            cin >> codigoProducto;

            if (codigoProducto != 0) {
                int posProducto = gestion->buscar(codigoProducto, "Productos");
                if (posProducto < 0) {
                    cout << "No existe codigo de producto" << endl;
                    system("pause");
                    continue;
                }

                cout << "Ingrese Cantidad: ";
                cin >> cant;
                if (cant <= 0) {
                    cout << "Cantidad debe ser mayor a cero" << endl;
                    system("pause");
                    continue;
                }

                Detalle* nuevoDetalle = new Detalle(gestion->getProducto(posProducto), cant);
                factura->agregarDetalle(nuevoDetalle);
                cout << "Producto agregado.\n";
                system("pause");
            }
        } while (codigoProducto != 0);

        if (factura->getCantidadDetalles() > 0) {
            gestion->getFacturas().insertar(factura);
            cout << "\nFactura ingresada correctamente.\n";
            cout << "Total: S/ " << factura->getTotal() << endl;
        }
        else {
            cout << "Factura cancelada - sin detalles.\n";
            delete factura;
        }
    }
}

void Mantenimiento::mostrar(const string& titulo) {
    int codigo, pos;

    system("cls");
    Listado::listar(titulo);
    if (gestion->cantidad(titulo) == 0) return;

    cout << "\nIngrese codigo a mostrar: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos < 0) {
        cout << "Codigo no existe" << endl;
        return;
    }

    system("cls");
    if (titulo == "Clientes") {
        Cliente* c = gestion->getCliente(pos);
        cout << "\tDatos del Cliente\n\n";
        cout << "Codigo: " << c->getCodigo() << endl;
        cout << "Nombre: " << c->getNombre() << endl;
    }
    else if (titulo == "Productos") {
        Producto* p = gestion->getProducto(pos);
        cout << "\tDatos del Producto\n\n";
        cout << "Codigo: " << p->getCodigo() << endl;
        cout << "Nombre: " << p->getNombre() << endl;
        cout << "Costo: S/ " << p->getCosto() << endl;
        cout << "Margen: " << p->getMargen() * 100 << "%" << endl;
        cout << "Precio Venta: S/ " << p->getPrecioVenta() << endl;
    }
    else if (titulo == "Facturas") {
        Factura* f = gestion->getFactura(pos);
        cout << "\tDatos de la Factura\n\n";
        cout << "Factura: " << f->getCodigo() << "\t";
        cout << "Cliente: " << f->getCliente()->getCodigo()
            << " - " << f->getCliente()->getNombre() << "\n\n";

        cout << "Codigo\tNombre\t\tCant\tP.Unit\tP.Venta\n";
        cout << "----------------------------------------\n";

        for (int i = 0; i < f->getCantidadDetalles(); i++) {
            Detalle* d = f->getDetalle(i);
            printf("%d\t%-15s\t%d\t%.2f\t%.2f\n",
                d->getProducto()->getCodigo(),
                d->getProducto()->getNombre().c_str(),
                d->getCantidad(),
                d->getProducto()->getPrecioVenta(),
                d->getPrecioVenta());
        }
        cout << "----------------------------------------\n";
        printf("P. Venta: S/ %.2f\n", f->getPrecioVenta());
        printf("Impuesto: S/ %.2f\n", f->getImpuesto());
        printf("Total:    S/ %.2f\n", f->getTotal());
    }
}

void Mantenimiento::editar(const string& titulo) {
    int codigo, pos, opcion;
    string nombre;
    int entero;
    double real;

    system("cls");
    Listado::listar(titulo);
    if (gestion->cantidad(titulo) == 0) return;

    cout << "\nIngrese codigo a editar: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos < 0) {
        cout << "No existe codigo" << endl;
        return;
    }

    cout << "\n\tEditando " << titulo << "\n\n";

    if (titulo == "Clientes") {
        Cliente* c = gestion->getCliente(pos);
        cout << "1. Codigo: " << c->getCodigo() << endl;
        cout << "2. Nombre: " << c->getNombre() << endl;
        cout << "Ingrese opcion a editar: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
        case 1:
            cout << "Nuevo Codigo: ";
            cin >> entero;
            c->setCodigo(entero);
            break;
        case 2:
            cout << "Nuevo Nombre: ";
            getline(cin, nombre);
            c->setNombre(nombre);
            break;
        default:
            cout << "Opcion no valida\n";
        }
        cout << "Cliente actualizado.\n";
    }
    else if (titulo == "Productos") {
        Producto* p = gestion->getProducto(pos);
        cout << "1. Codigo: " << p->getCodigo() << endl;
        cout << "2. Nombre: " << p->getNombre() << endl;
        cout << "3. Costo: " << p->getCosto() << endl;
        cout << "4. Margen: " << p->getMargen() << endl;
        cout << "Ingrese opcion a editar: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
        case 1:
            cout << "Nuevo Codigo: ";
            cin >> entero;
            p->setCodigo(entero);
            break;
        case 2:
            cout << "Nuevo Nombre: ";
            getline(cin, nombre);
            p->setNombre(nombre);
            break;
        case 3:
            cout << "Nuevo Costo: ";
            cin >> real;
            p->setCosto(real);
            break;
        case 4:
            cout << "Nuevo Margen: ";
            cin >> real;
            p->setMargen(real);
            break;
        default:
            cout << "Opcion no valida\n";
        }
        cout << "Producto actualizado.\n";
    }
    else if (titulo == "Facturas") {
        Factura* f = gestion->getFactura(pos);
        cout << "1. Codigo de Factura: " << f->getCodigo() << endl;
        cout << "2. Cliente: " << f->getCliente()->getCodigo()
            << " - " << f->getCliente()->getNombre() << endl;
        cout << "Nota: Para editar detalles, elimine y cree una nueva factura.\n";
        cout << "Ingrese opcion a editar: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            cout << "Nuevo Codigo de Factura: ";
            cin >> entero;
            f->setCodigo(entero);
            break;
        case 2:
            Listado::listar("Clientes");
            if (gestion->cantidad("Clientes") == 0) return;

            cout << "Codigo de Cliente: ";
            cin >> codigo;
            pos = gestion->buscar(codigo, "Clientes");
            if (pos < 0) {
                cout << "No existe codigo" << endl;
                return;
            }
            f->setCliente(gestion->getCliente(pos));
            break;
        default:
            cout << "Opcion no valida\n";
        }
        cout << "Factura actualizada.\n";
    }
}

void Mantenimiento::eliminar(const string& titulo) {
    int codigo, pos;

    system("cls");
    Listado::listar(titulo);
    if (gestion->cantidad(titulo) == 0) return;

    cout << "\nIngrese codigo a eliminar: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos < 0) {
        cout << "No existe codigo" << endl;
        return;
    }

    char confirmacion;
    cout << "¿Esta seguro de eliminar? (S/N): ";
    cin >> confirmacion;

    if (confirmacion == 'S' || confirmacion == 's') {
        if (titulo == "Clientes") {
            delete gestion->getCliente(pos);
            gestion->getClientes().eliminar(pos);
            cout << "Cliente eliminado.\n";
        }
        else if (titulo == "Productos") {
            delete gestion->getProducto(pos);
            gestion->getProductos().eliminar(pos);
            cout << "Producto eliminado.\n";
        }
        else if (titulo == "Facturas") {
            delete gestion->getFactura(pos);
            gestion->getFacturas().eliminar(pos);
            cout << "Factura eliminada.\n";
        }
    }
    else {
        cout << "Eliminacion cancelada.\n";
    }
}