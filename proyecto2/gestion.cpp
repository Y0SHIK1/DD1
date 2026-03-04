#include <string>
#include "gestion.h"
#include "mantenimiento.h"
#include "reporte.h"
#include "listado.h"
#include "menu.h"

Gestion::Gestion() {
	numClientes = numProductos = numFacturas = 0;

	for (int i = 0; i < 100; i++) {
		clientes[i] = new Cliente();
		productos[i] = new Producto();
		facturas[i] = new Factura();
	}
}

Gestion::~Gestion() {
	eliminarEntidades();
	cout << "Gestion destruido." << endl;
}

Cliente** Gestion::getClientes() { return clientes; }
Producto** Gestion::getProductos() { return productos; }
Factura** Gestion::getFacturas() { return facturas; }

int& Gestion::getNumClientes() { return numClientes; }
int& Gestion::getNumProductos() { return numProductos; }
int& Gestion::getNumFacturas() { return numFacturas; }

int Gestion::buscar(int codigo, string titulo) const {

	if (titulo.compare("Clientes") == 0) {
		for (int i = 0; i < numClientes; i++)
			if (clientes[i]->getCodigo() == codigo)
				return i;
	}

	if (titulo.compare("Productos") == 0) {
		for (int i = 0; i < numProductos; i++)
			if (productos[i]->getCodigo() == codigo)
				return i;
	}

	if (titulo.compare("Facturas") == 0) {
		for (int i = 0; i < numFacturas; i++)
			if (facturas[i]->getCodigo() == codigo)
				return i;
	}

	return -1;
}

int Gestion::cantidad(string titulo) const {
	if (titulo == "Clientes")  return numClientes;
	if (titulo == "Productos") return numProductos;
	if (titulo == "Facturas")  return numFacturas;
	return 0;
}

bool Gestion::pregunta(string titulo) const {
	char r = ' ';

	cout << "Esta seguro de " << titulo << " los datos?\n";
	do {
		cout << "[S = Si, N = No]: "; cin >> r;
		if (r == 'N' || r == 'n')
			return true;
		if (r == 'S' || r == 's')
			return false;
	} while (true);
	return false;
}

void Gestion::inicializar() {

	if (pregunta("inicializar"))
		return;

	clientes[0] = new Cliente(1111, "Juan");
	clientes[1] = new Cliente(2222, "Jose");
	clientes[2] = new Cliente(3333, "Luis");

	productos[0] = new Producto(101, "Mouse", 20, 0.3);
	productos[1] = new Producto(102, "Teclado", 40, 0.2);
	productos[2] = new Producto(103, "Screen", 300, 0.25);
	productos[3] = new Producto(104, "C.P.U.", 1000, 0.15);

	facturas[0] = new Factura(901, clientes[2], 4, new Detalle * [4] {
		new Detalle(productos[3], 1),
		new Detalle(productos[2], 2),
		new Detalle(productos[1], 3),
		new Detalle(productos[0], 4)
	});
	facturas[1] = new Factura(902, clientes[1], 4, new Detalle * [4] {
		new Detalle(productos[3], 4),
		new Detalle(productos[2], 3),
		new Detalle(productos[1], 2),
		new Detalle(productos[0], 1)
	});
	facturas[2] = new Factura(903, clientes[0], 4, new Detalle * [4] {
		new Detalle(productos[0], 2),
		new Detalle(productos[2], 4),
		new Detalle(productos[3], 1),
		new Detalle(productos[1], 3)
	});

	numClientes = 3;
	numProductos = 4;
	numFacturas = 3;

	cout << "\nDatos inicializados" << "\n\n";
}

void Gestion::eliminarEntidades() const {
	for (int i = 0; i < numFacturas; i++)
		delete facturas[i];

	for (int i = 0; i < numProductos; i++)
		delete productos[i];

	for (int i = 0; i < numClientes; i++)
		delete clientes[i];
}

void Gestion::resetear() {

    if (pregunta("resetear"))
        return;

	eliminarEntidades();

    numFacturas = 0;
    numProductos = 0;
    numClientes = 0;
    cout << "\nDatos reseteados" << "\n\n";
}


void Gestion::operaciones(string titulo) const {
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
		}
		if (opcion != 6) system("pause");
	} while (opcion != 6);
}


void Gestion::reportes() const {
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
		}
		if (opcion != 5) system("pause");
	} while (opcion != 5);
}