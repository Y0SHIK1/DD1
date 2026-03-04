#include <string>
#include <iostream>
#include <cstdlib>
#include "gestion.h"
#include "mantenimiento.h"
#include "reporte.h"
#include "listado.h"
#include "menu.h"
// Al inicio del archivo, después de los includes
#include "ListaEnlazada.cpp"  // Incluir la implementación

using namespace std;

// Funciones auxiliares para obtener códigos
int obtenerCodigoCliente(Cliente* c) { return c->getCodigo(); }
int obtenerCodigoProducto(Producto* p) { return p->getCodigo(); }
int obtenerCodigoFactura(Factura* f) { return f->getCodigo(); }

// Getters para elementos individuales
Cliente* Gestion::getCliente(int indice) {
    if (indice >= 0 && indice < clientes.getCantidad()) {
        return clientes.obtener(indice);
    }
    return nullptr;
}

Producto* Gestion::getProducto(int indice) {
    if (indice >= 0 && indice < productos.getCantidad()) {
        return productos.obtener(indice);
    }
    return nullptr;
}

Factura* Gestion::getFactura(int indice) {
    if (indice >= 0 && indice < facturas.getCantidad()) {
        return facturas.obtener(indice);
    }
    return nullptr;
}

Gestion::Gestion() {
    // Ya no es necesario inicializar arreglos
    cout << "Sistema de Facturacion Iniciado" << endl;
}

Gestion::~Gestion() {
    eliminarEntidades();
    cout << "Gestion destruido." << endl;
}

int Gestion::buscar(int codigo, string titulo) {
    if (titulo.compare("Clientes") == 0) {
        return clientes.buscarIndice(codigo, obtenerCodigoCliente);
    }
    if (titulo.compare("Productos") == 0) {
        return productos.buscarIndice(codigo, obtenerCodigoProducto);
    }
    if (titulo.compare("Facturas") == 0) {
        return facturas.buscarIndice(codigo, obtenerCodigoFactura);
    }
    return -1;
}

int Gestion::cantidad(string titulo) {
    if (titulo == "Clientes")  return clientes.getCantidad();
    if (titulo == "Productos") return productos.getCantidad();
    if (titulo == "Facturas")  return facturas.getCantidad();
    return 0;
}

bool Gestion::pregunta(string titulo) {
    char r = ' ';

    cout << "Esta seguro de " << titulo << " los datos?\n";
    do {
        cout << "[S = Si, N = No]: "; cin >> r;
        if (r == 'N' || r == 'n')
            return true;
        if (r == 'S' || r == 's')
            return false;
    } while (r != 'N' && r != 'n' && r != 'S' && r != 's');
    return false;
}

void Gestion::inicializar() {
    if (pregunta("inicializar"))
        return;

    // Eliminar datos existentes si los hay
    eliminarEntidades();

    // Crear clientes
    clientes.insertar(new Cliente(1111, "Juan"));
    clientes.insertar(new Cliente(2222, "Jose"));
    clientes.insertar(new Cliente(3333, "Luis"));

    // Crear productos
    productos.insertar(new Producto(101, "Mouse", 20, 0.3));
    productos.insertar(new Producto(102, "Teclado", 40, 0.2));
    productos.insertar(new Producto(103, "Screen", 300, 0.25));
    productos.insertar(new Producto(104, "C.P.U.", 1000, 0.15));

    // Obtener índices
    int idxCliente2 = clientes.buscarIndice(3333, obtenerCodigoCliente); // Luis
    int idxCliente1 = clientes.buscarIndice(2222, obtenerCodigoCliente); // Jose
    int idxCliente0 = clientes.buscarIndice(1111, obtenerCodigoCliente); // Juan

    int idxProducto3 = productos.buscarIndice(104, obtenerCodigoProducto); // C.P.U.
    int idxProducto2 = productos.buscarIndice(103, obtenerCodigoProducto); // Screen
    int idxProducto1 = productos.buscarIndice(102, obtenerCodigoProducto); // Teclado
    int idxProducto0 = productos.buscarIndice(101, obtenerCodigoProducto); // Mouse

    // Crear factura 901 con ListaEnlazada de detalles
    ListaEnlazada<Detalle*> detallesFact1;
    detallesFact1.insertar(new Detalle(getProducto(idxProducto3), 1));
    detallesFact1.insertar(new Detalle(getProducto(idxProducto2), 2));
    detallesFact1.insertar(new Detalle(getProducto(idxProducto1), 3));
    detallesFact1.insertar(new Detalle(getProducto(idxProducto0), 4));
    facturas.insertar(new Factura(901, getCliente(idxCliente2), detallesFact1));

    // Crear factura 902
    ListaEnlazada<Detalle*> detallesFact2;
    detallesFact2.insertar(new Detalle(getProducto(idxProducto3), 4));
    detallesFact2.insertar(new Detalle(getProducto(idxProducto2), 3));
    detallesFact2.insertar(new Detalle(getProducto(idxProducto1), 2));
    detallesFact2.insertar(new Detalle(getProducto(idxProducto0), 1));
    facturas.insertar(new Factura(902, getCliente(idxCliente1), detallesFact2));

    // Crear factura 903
    ListaEnlazada<Detalle*> detallesFact3;
    detallesFact3.insertar(new Detalle(getProducto(idxProducto0), 2));
    detallesFact3.insertar(new Detalle(getProducto(idxProducto2), 4));
    detallesFact3.insertar(new Detalle(getProducto(idxProducto3), 1));
    detallesFact3.insertar(new Detalle(getProducto(idxProducto1), 3));
    facturas.insertar(new Factura(903, getCliente(idxCliente0), detallesFact3));

    cout << "\nDatos inicializados" << "\n\n";
}

void Gestion::eliminarEntidades() {
    // Eliminar facturas
    while (facturas.getCantidad() > 0) {
        delete facturas.obtener(0);
        facturas.eliminar(0);
    }

    // Eliminar productos
    while (productos.getCantidad() > 0) {
        delete productos.obtener(0);
        productos.eliminar(0);
    }

    // Eliminar clientes
    while (clientes.getCantidad() > 0) {
        delete clientes.obtener(0);
        clientes.eliminar(0);
    }
}

void Gestion::resetear() {
    if (pregunta("resetear"))
        return;

    eliminarEntidades();
    cout << "\nDatos reseteados" << "\n\n";
}

void Gestion::operaciones(string titulo) {
    int opcion;
    do {
        system("cls");
        Menu::operaciones(titulo);
        cin >> opcion;
        switch (opcion) {
        case 1: Mantenimiento::ingresar(titulo); break;
        case 2: Mantenimiento::eliminar(titulo); break;
        case 3: Mantenimiento::editar(titulo); break;
        case 4: Listado::listar(titulo); break;
        case 5: Mantenimiento::mostrar(titulo); break;
        case 6: cout << "Volviendo al menu principal...\n"; break;
        default: cout << "Opcion invalida...\n"; break;
        }
        if (opcion != 6) system("pause");
    } while (opcion != 6);
}

void Gestion::reportes() {
    int opcion;
    do {
        system("cls");
        Menu::reportes();
        cin >> opcion;
        switch (opcion) {
        case 1: Reportes::facturasPorCliente(); break;
        case 2: Reportes::facturasPorProducto(); break;
        case 3: Reportes::montoVendidoPorProducto(); break;
        case 4: Reportes::montoVendidoPorCliente(); break;
        case 5: cout << "Volviendo al menu principal...\n"; break;
        default: cout << "Opcion invalida...\n"; break;
        }
        if (opcion != 5) system("pause");
    } while (opcion != 5);
}