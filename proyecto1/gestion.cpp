#include <string>
#include "gestion.h"

Gestion::Gestion() {
	numClientes = 0;
	numProductos = 0;
	numFacturas = 0;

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

int Gestion::buscar(int codigo, string titulo) {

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

int Gestion::cantidad(string titulo) {
	if (titulo == "Clientes")  return numClientes;
	if (titulo == "Productos") return numProductos;
	if (titulo == "Facturas")  return numFacturas;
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

void Gestion::eliminarEntidades() {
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

void Gestion::ingresar(string titulo) {
	int codigo, pos;
	string cadena;
	int entero;
	double real;
	listar(titulo);
	cout << "\n\tIngresar " << titulo << "\n\n";

	cout << "Ingrese Codigo: "; cin >> codigo;
	pos = buscar(codigo, titulo);
	if (pos >= 0) {
		cout << "Ya existe codigo" << endl;
		return;
	}

	if (titulo.compare("Clientes") == 0) {
		getline(cin, cadena);
		cout << "Ingrese Nombre: "; getline(cin, cadena);
		clientes[numClientes] = new Cliente(codigo, cadena);
		numClientes++;
	}

	if (titulo.compare("Productos") == 0) {
		Producto* producto = productos[numProductos];
		producto->setCodigo(codigo);
		getline(cin, cadena);
		cout << "Ingrese Nombre: "; getline(cin, cadena);
		producto->setNombre(cadena);
		cout << "Ingrese Costo: "; cin >> real;
		producto->setCosto(real);
		cout << "Ingrese Margen: "; cin >> real;
		producto->setMargen(real);
		productos[numProductos] = producto;
		numProductos++;
	}

	if (titulo.compare("Facturas") == 0) {
		Factura* factura = facturas[numFacturas];
		factura->setCodigo(codigo);
		listar("Clientes");
		cout << "Ingrese Cliente: "; cin >> codigo;
		pos = buscar(codigo, "Clientes");
		if (pos < 0) {
			cout << "No existe codigo" << endl;
			return;
		}
		factura->setCliente(clientes[pos]);
		int contador = 0;
		do {
			system("cls");
			cout << "Cliente: " << factura->getCliente()->getCodigo() << " " << factura->getCliente()->getNombre() << endl;
			listar("Productos");
			cout << "Ingrese Producto [Para terminar ingrese 0]: "; cin >> codigo;
			if (codigo != 0) {
				pos = buscar(codigo, "Productos");
				if (pos < 0) {
					cout << "No existe codigo" << endl;
					break;
				}
				cout << "Ingrese Cantidad: "; cin >> entero;
				factura->getDetalles()[contador] = new Detalle(productos[pos], entero);
				contador++;
				factura->setItems(contador);
			}
		} while (codigo != 0);

		facturas[numFacturas] = factura;
		numFacturas++;
	}
}

void Gestion::mostrar(string titulo) {
	int codigo, pos;
	system("cls");
	listar(titulo);
	if (cantidad(titulo) == 0) return;
	cout << "Ingrese codigo: "; cin >> codigo;
	pos = buscar(codigo, titulo);
	if (pos < 0) {
		cout << "Codigo no existe" << endl;
		return;
	}
	system("cls");
	if (titulo.compare("Clientes") == 0) {
		cout << "\tDatos de " << titulo << "\n\n";
		cout << "Codigo: " << clientes[pos]->getCodigo() << endl;
		cout << "Nombre: " << clientes[pos]->getNombre() << endl;
	}
	if (titulo.compare("Productos") == 0) {
		cout << "\tDatos de " << titulo << "\n\n";
		cout << "Codigo: " << productos[pos]->getCodigo() << endl;
		cout << "Nombre: " << productos[pos]->getNombre() << endl;
		cout << "Costo: " << productos[pos]->getCosto() << endl;
		cout << "Margen: " << productos[pos]->getMargen() << endl;
		cout << "P. Vta: " << productos[pos]->getPrecioVenta() << endl;
	}
	if (titulo.compare("Facturas") == 0) {
		cout << "\tDatos de " << titulo << "\n\n";
		cout << "Factura: " << facturas[pos]->getCodigo() << "\t";
		cout << "Cliente: " << facturas[pos]->getCliente()->getCodigo()
			<< " " << facturas[pos]->getCliente()->getNombre() << "\n\n";

		cout << "Codigo\tNombre\tCant\tPrecio\tP.Venta\n";
		for (int i = 0; i < facturas[pos]->getItems(); i++) {
			cout << facturas[pos]->getDetalles()[i]->getProducto()->getCodigo() << "\t"
				<< facturas[pos]->getDetalles()[i]->getProducto()->getNombre() << "\t"
				<< facturas[pos]->getDetalles()[i]->getCantidad() << "\t"
				<< facturas[pos]->getDetalles()[i]->getProducto()->getPrecioVenta() << "\t"
				<< facturas[pos]->getDetalles()[i]->getPrecioVenta() << "\n";
		}
		cout << "P.Venta: " << facturas[pos]->getPrecioVenta() << endl;
		cout << "Impuesto: " << facturas[pos]->getImpuesto() << endl;
		cout << "Total: " << facturas[pos]->getTotal() << endl;
	}
}

void Gestion::editar(string titulo) {
	int codigo, pos, opcion;
	string cadena;
	int entero;
	double real;
	system("cls");
	listar(titulo);
	if (cantidad(titulo) == 0) return;
	cout << "Editar codigo: "; cin >> codigo;
	pos = buscar(codigo, titulo);

	if (pos < 0) {
		cout << "No existe codigo" << endl;
		return;
	}

	cout << "\n\tDatos de " << titulo << "\n\n";
	if (titulo.compare("Clientes") == 0) {
		cout << "1. Codigo: " << clientes[pos]->getCodigo() << endl;
		cout << "2. Nombre: " << clientes[pos]->getNombre() << endl;
		cout << "Ingrese opcion: "; cin >> opcion;
		switch (opcion) {
		case 1: cout << "Codigo: "; cin >> entero; clientes[pos]->setCodigo(entero); break;
		case 2: getline(cin, cadena);
			cout << "Nombre: "; getline(cin, cadena); clientes[pos]->setNombre(cadena); break;
		}
	}
	if (titulo.compare("Productos") == 0) {
		cout << "1. Codigo: " << productos[pos]->getCodigo() << endl;
		cout << "2. Nombre: " << productos[pos]->getNombre() << endl;
		cout << "3. Costo: " << productos[pos]->getCosto() << endl;
		cout << "4. Margen: " << productos[pos]->getMargen() << endl;
		cout << "Ingrese opcion: "; cin >> opcion;
		switch (opcion) {
		case 1: cout << "Codigo: "; cin >> entero; productos[pos]->setCodigo(entero); break;
		case 2: getline(cin, cadena);
			cout << "Nombre: "; getline(cin, cadena); productos[pos]->setNombre(cadena); break;
		case 3: cout << "Costo: "; cin >> real; productos[pos]->setCosto(real); break;
		case 4: cout << "Margen: "; cin >> real; productos[pos]->setMargen(real); break;
		}
	}
	if (titulo.compare("Facturas") == 0) {
		cout << "1. Codigo: " << facturas[pos]->getCodigo() << endl;
		cout << "2. Cliente: " << facturas[pos]->getCliente()->getCodigo() << " " << facturas[pos]->getCliente()->getNombre() << endl;
		cout << "Ingrese opcion: "; cin >> opcion;
		switch (opcion) {
		case 1: cout << "Codigo de Factura: "; cin >> entero;  facturas[pos]->setCodigo(entero); break;
		case 2: listar("Clientes");
			cout << "Codigo de Cliente: "; cin >> codigo;
			pos = buscar(codigo, "Clientes");
			if (pos < 0) {
				cout << "No existe codigo" << endl;
				return;
			}
			facturas[pos]->setCliente(clientes[pos]); break;
		}
	}
}

void Gestion::eliminar(string titulo) {
	int codigo, pos;

	listar(titulo);
	if (cantidad(titulo) == 0) return;
	cout << "Eliminar codigo: "; cin >> codigo;
	pos = buscar(codigo, titulo);

	if (pos < 0) {
		cout << "No existe codigo" << endl;
		return;
	}

	if (titulo.compare("Clientes") == 0) {
		delete clientes[pos];
		for (int i = pos; i < numClientes - 1; i++) {
			clientes[i] = clientes[i + 1];
		}
		clientes[numClientes - 1] = nullptr;
		numClientes--;
	}

	if (titulo.compare("Productos") == 0) {
		delete productos[pos];
		for (int i = pos; i < numProductos - 1; i++) {
			productos[i] = productos[i + 1];
		}
		productos[numProductos - 1] = nullptr;
		numProductos--;
	}

	if (titulo.compare("Facturas") == 0) {
		delete facturas[pos];
		for (int i = pos; i < numFacturas - 1; i++) {
			facturas[i] = facturas[i + 1];
		}
		facturas[numFacturas - 1] = nullptr;
		numFacturas--;
	}
}

void Gestion::operaciones(string titulo) {
	int opcion = 0;

	do {
		system("cls");
		menuOperaciones(titulo); cin >> opcion;
		switch (opcion) {
		case 1: ingresar(titulo); break;
		case 2: eliminar(titulo); break;
		case 3: editar(titulo); break;
		case 4: listar(titulo); break;
		case 5: mostrar(titulo); break;
		}
		if (opcion != 6) {
			system("pause");
		}
	} while (opcion != 6);
}

void Gestion::reportes() {
	int opcion = 0;

	do {
		system("cls");
		menuReportes(); cin >> opcion;
		switch (opcion) {
		case 1: facturasPorCliente(); break;
		case 2: facturasPorProducto(); break;
		case 3: montoVendidoPorProducto(); break;
		case 4: montoVendidoPorCliente(); break;
		}
		if (opcion != 5) {
			system("pause");
		}
	} while (opcion != 5);
}
void Gestion::listar(string titulo) {
	if (titulo.compare("Clientes") == 0) {
		cout << "DOC\tNOMBRE\n";
		for (int i = 0; i < numClientes; i++)
			cout << clientes[i]->getCodigo() << "\t"
				<< clientes[i]->getNombre() << "\n";
	}

	if (titulo.compare("Productos") == 0) {
		cout << "CODIGO\tNOMBRE\tCOSTO\tMARGEN\tP.VTA\n";
		for (int i = 0; i < numProductos; i++)
			cout << productos[i]->getCodigo() << "\t"
				<< productos[i]->getNombre() << "\t"
				<< productos[i]->getCosto() << "\t"
				<< productos[i]->getMargen() << "\t"
				<< productos[i]->getPrecioVenta() << "\n";
	}
	if (titulo.compare("Facturas") == 0) {
		cout << "CODIGO\tCLIENTE\t\tP.VTA\tIGV\tTOTAL\n";
		for (int i = 0; i < numFacturas; i++)
			cout << facturas[i]->getCodigo() << "\t"
				<< facturas[i]->getCliente()->getCodigo() << "\t"
				<< facturas[i]->getCliente()->getNombre() << "\t"
				<< facturas[i]->getPrecioVenta() << "\t"
				<< facturas[i]->getImpuesto() << "\t"
				<< facturas[i]->getTotal() << "\n";
	}
}

void Gestion::menuPrincipal() {
	cout << "PROYECTO 1: Menu de Opciones\n\n";
	cout << "1. Mantenimiento de Clientes\n";
	cout << "2. Mantenimiento de Productos\n";
	cout << "3. Mantenimiento de Facturas\n";
	cout << "4. Reportes\n";
	cout << "5. Inicializar\n";
	cout << "6. Resetear\n";
	cout << "0. Salir\n\n";
	cout << "Elija la opcion: ";
}

void Gestion::menuOperaciones(string titulo) {
	cout << "Menu de " << titulo << "\n\n";
	cout << "1. Ingresar " << titulo << "\n";
	cout << "2. Eliminar " << titulo << "\n";
	cout << "3. Editar " << titulo << "\n";
	cout << "4. Listar " << titulo << "\n";
	cout << "5. Mostrar " << titulo << "\n";
	cout << "6. Salir\n\n";
	cout << "Elija la opcion: ";
}

void Gestion::menuReportes() {
	cout << "Menu de Reportes\n\n";
	cout << "1. Facturas por Cliente\n";
	cout << "2. Facturas Por Producto\n";
	cout << "3. Monto Vendido Por Producto\n";
	cout << "4. Monto Vendido Por Cliente\n";
	cout << "5. Salir\n\n";
	cout << "Elija la opcion: ";
}
void Gestion::facturasPorCliente() {
	int codigo, pos;
	double total = 0.0;
	listar("Clientes");
	if (cantidad("Clientes") == 0) return;
	cout << "Ingrese codigo: "; cin >> codigo;
	pos = buscar(codigo, "Clientes");
	if (pos < 0) {
		cout << "Codigo no existe" << endl;
		return;
	}
	cout << "FACTURA\tCLIENTE\t\tP.VTA\tIGV\tTOTAL\n";
	for (int i = 0; i < numFacturas; i++) {
		if (facturas[i]->getCliente()->getCodigo() == codigo) {
			cout << facturas[i]->getCodigo() << "\t"
				<< facturas[i]->getCliente()->getCodigo() << "\t"
				<< facturas[i]->getCliente()->getNombre() << "\t"
				<< facturas[i]->getPrecioVenta() << "\t"
				<< facturas[i]->getImpuesto() << "\t"
				<< facturas[i]->getTotal() << "\n";
			total += facturas[i]->getTotal();
		}
	}
	cout << "Total Facturado: " << total << endl;
}

void Gestion::facturasPorProducto() {
	int codigo, pos;
	double total = 0.0;
	listar("Productos");
	if (cantidad("Productos") == 0) return;
	cout << "Ingrese codigo: "; cin >> codigo;
	pos = buscar(codigo, "Productos");
	if (pos < 0) {
		cout << "Codigo no existe" << endl;
		return;
	}
	system("cls");
	cout << "Producto: "
		<< productos[pos]->getCodigo() << " "
		<< productos[pos]->getNombre() << "\t"
		<< "P. Unit: "
		<< productos[pos]->getPrecioVenta() << "\n\n";
	cout << "FACTURA\tCLIENTE\tCANT\tP.VTA\n";
	for (int i = 0; i < numFacturas; i++) {
		for (int j = 0; j < facturas[i]->getItems(); j++) {
			if (facturas[i]->getDetalles()[j]->getProducto()->getCodigo() == codigo) {
				total += facturas[i]->getDetalles()[j]->getPrecioVenta();
				cout << facturas[i]->getCodigo() << "\t"
					<< facturas[i]->getCliente()->getNombre() << "\t"
					<< facturas[i]->getDetalles()[j]->getCantidad() << "\t"
					<< facturas[i]->getDetalles()[j]->getPrecioVenta() << "\n";
			}
		}
	}
	cout << "Total: " << total << "\n\n";
}

void Gestion::montoVendidoPorProducto() {
	int* cantidad = new int[numProductos], pos;
	double* total = new double[numProductos];

	for (int i = 0; i < numProductos; i++) {
		cantidad[i] = 0;
		total[i] = 0.0;
	}

	for (int i = 0; i < numFacturas; i++) {
		for (int j = 0; j < facturas[i]->getItems(); j++) {
			Detalle *d = facturas[i]->getDetalles()[j];
			pos = buscar(d->getProducto()->getCodigo(), "Productos");
			cantidad[pos] += d->getCantidad();
			total[pos] += d->getPrecioVenta();
		}
	}
	cout << "CODIGO\tNOMBRE\tCANT\tPRECIO\tTOTAL\n";
	for (int i = 0; i < numProductos; i++) {
		cout << productos[i]->getCodigo() << "\t"
			<< productos[i]->getNombre() << "\t"
			<< cantidad[i] << "\t"
			<< productos[i]->getPrecioVenta() << "\t"
			<< total[i] << "\n";
	}
}

void Gestion::montoVendidoPorCliente() {
	double* acumulador = new double[numClientes];
	int pos;

	for (int i = 0; i < numClientes; i++) {
		acumulador[i] = 0.0;
	}

	for (int i = 0; i < numFacturas; i++) {
		Factura *f = facturas[i];
		pos = buscar(f->getCliente()->getCodigo(), "Clientes");
		acumulador[pos] += f->getTotal();
	}
	cout << "CODIGO\tNOMBRE\tMONTO\n";
	for (int i = 0; i < numClientes; i++) {
		cout << clientes[i]->getCodigo() << "\t"
			<< clientes[i]->getNombre() << "\t"
			<< acumulador[i] << "\n";
	}
}