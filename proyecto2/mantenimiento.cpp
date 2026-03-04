#include <iostream>
#include <string>
#include "mantenimiento.h"
#include "listado.h"

using namespace std;

Gestion* Mantenimiento::gestion = nullptr;

void Mantenimiento::setGestion(Gestion* g) {
    gestion = g;
}

void Mantenimiento::ingresar(string titulo) {

    int codigo, pos;
    string nombre;
    int cantidad;
    double valor;

    Listado::listar(titulo);
    cout << "\nIngresar " << titulo << "\n\n";
    cout << "Ingrese codigo: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos >= 0) {
        cout << "Codigo ya existe\n";
        return;
    }

    if (titulo == "Clientes") {
        cin.ignore();
        cout << "Ingrese nombre: ";
        getline(cin, nombre);

        gestion->getClientes()[gestion->getNumClientes()] =
            new Cliente(codigo, nombre);
        gestion->getNumClientes()++;
    }

    if (titulo == "Productos") {
        Producto* p = new Producto();
        p->setCodigo(codigo);

        cin.ignore();
        cout << "Ingrese nombre: ";
        getline(cin, nombre);
        p->setNombre(nombre);

        cout << "Ingrese costo: ";
        cin >> valor;
        p->setCosto(valor);

        cout << "Ingrese margen: ";
        cin >> valor;
        p->setMargen(valor);

        gestion->getProductos()[gestion->getNumProductos()] = p;
        gestion->getNumProductos()++;
    }

    if (titulo == "Facturas") {
        Factura* f = new Factura();
        f->setCodigo(codigo);

        Listado::listar("Clientes");
        cout << "Ingrese codigo de cliente: ";
        cin >> codigo;
        pos = gestion->buscar(codigo, "Clientes");
        if (pos < 0) {
            cout << "Cliente no existe\n";
            delete f;
            return;
        }

        f->setCliente(gestion->getClientes()[pos]);

        int contador = 0;
        do {
            Listado::listar("Productos");
            cout << "Ingrese producto (0 termina): ";
            cin >> codigo;

            if (codigo != 0) {
                pos = gestion->buscar(codigo, "Productos");
                if (pos < 0) {
                    cout << "Producto no existe\n";
                    break;
                }

                cout << "Ingrese cantidad: ";
                cin >> cantidad;

                f->getDetalles()[contador] =
                    new Detalle(gestion->getProductos()[pos], cantidad);

                contador++;
                f->setItems(contador);
            }
        } while (codigo != 0);

        gestion->getFacturas()[gestion->getNumFacturas()] = f;
        gestion->getNumFacturas()++;
    }
}

void Mantenimiento::mostrar(string titulo) {

    int codigo, pos;
    Listado::listar(titulo);
    if (gestion->cantidad(titulo) == 0) return;

    cout << "Ingrese codigo: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos < 0) {
        cout << "Codigo no existe\n";
        return;
    }

    if (titulo == "Clientes") {
        Cliente* c = gestion->getClientes()[pos];
        cout << "Codigo: " << c->getCodigo() << "\n";
        cout << "Nombre: " << c->getNombre() << "\n";
    }

    if (titulo == "Productos") {
        Producto* p = gestion->getProductos()[pos];
        cout << "Codigo: " << p->getCodigo() << "\n";
        cout << "Nombre: " << p->getNombre() << "\n";
        cout << "Costo: " << p->getCosto() << "\n";
        cout << "Margen: " << p->getMargen() << "\n";
        cout << "Precio Venta: " << p->getPrecioVenta() << "\n";
    }

    if (titulo == "Facturas") {
        Factura* f = gestion->getFacturas()[pos];
        cout << "Factura: " << f->getCodigo() << "\n";
        cout << "Cliente: " << f->getCliente()->getNombre() << "\n\n";

        for (int i = 0; i < f->getItems(); i++) {
            Detalle* d = f->getDetalles()[i];
            cout << d->getProducto()->getNombre() << "\t"
                << d->getCantidad() << "\t"
                << d->getPrecioVenta() << "\n";
        }

        cout << "P. Venta: " << f->getPrecioVenta() << "\n";
        cout << "Impuesto: " << f->getImpuesto() << "\n";
        cout << "Total: " << f->getTotal() << "\n";
    }
}

void Mantenimiento::editar(string titulo) {

    int codigo, pos, opcion;
    string nombre;
    double valor;

    Listado::listar(titulo);
    if (gestion->cantidad(titulo) == 0) return;
    cout << "Editar codigo: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos < 0) {
        cout << "Codigo no existe\n";
        return;
    }

    if (titulo == "Clientes") {
        Cliente* c = gestion->getClientes()[pos];
        cout << "1. Codigo\n2. Nombre\nOpcion: ";
        cin >> opcion;

        if (opcion == 1) {
            cin >> codigo;
            c->setCodigo(codigo);
        }
        if (opcion == 2) {
            cin.ignore();
            getline(cin, nombre);
            c->setNombre(nombre);
        }
    }

    if (titulo == "Productos") {
        Producto* p = gestion->getProductos()[pos];
        cout << "1. Codigo\n2. Nombre\n3. Costo\n4. Margen\nOpcion: ";
        cin >> opcion;

        if (opcion == 1) cin >> codigo, p->setCodigo(codigo);
        if (opcion == 2) cin.ignore(), getline(cin, nombre), p->setNombre(nombre);
        if (opcion == 3) cin >> valor, p->setCosto(valor);
        if (opcion == 4) cin >> valor, p->setMargen(valor);
    }

    if (titulo == "Facturas") {
        Factura* f = gestion->getFacturas()[pos];
        cout << "1. Codigo: " << f->getCodigo() << "\n";
        cout << "2. Cliente: " << f->getCliente()->getNombre() << "\n";
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            cout << "Ingrese nuevo codigo de factura: ";
            cin.ignore();
            cin >> codigo;
            pos = gestion->buscar(codigo, "Facturas");
            if (pos >= 0) {
                cout << "Codigo de factura ya existe\n";
                return;
            }
            f->setCodigo(codigo);
        }
        if (opcion == 2) {
            int codigo, pos;
            Listado::listar("Clientes");
            if (gestion->cantidad("Clientes") == 0) return;

            cout << "Ingrese nuevo codigo de cliente: ";
            cin.ignore();
            cin >> codigo;

            pos = gestion->buscar(codigo, "Clientes");
            if (pos < 0) {
                cout << "Codigo no existe\n";
                return;
            }

            Cliente* c = gestion->getClientes()[pos];
            f->setCliente(c);
        }
    }
}

void Mantenimiento::eliminar(string titulo) {

    int codigo, pos;
    Listado::listar(titulo);
    if (gestion->cantidad(titulo) == 0) return;
    cout << "Eliminar codigo: ";
    cin >> codigo;

    pos = gestion->buscar(codigo, titulo);
    if (pos < 0) {
        cout << "Codigo no existe\n";
        return;
    }

    if (titulo == "Clientes") {
        delete gestion->getClientes()[pos];
        for (int i = pos; i < gestion->getNumClientes() - 1; i++)
            gestion->getClientes()[i] = gestion->getClientes()[i + 1];
        gestion->getNumClientes()--;
    }

    if (titulo == "Productos") {
        delete gestion->getProductos()[pos];
        for (int i = pos; i < gestion->getNumProductos() - 1; i++)
            gestion->getProductos()[i] = gestion->getProductos()[i + 1];
        gestion->getNumProductos()--;
    }

    if (titulo == "Facturas") {
        delete gestion->getFacturas()[pos];
        for (int i = pos; i < gestion->getNumFacturas() - 1; i++)
            gestion->getFacturas()[i] = gestion->getFacturas()[i + 1];
        gestion->getNumFacturas()--;
    }
}
