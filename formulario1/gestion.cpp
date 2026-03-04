#include <string>
#include "gestion.h"

Gestion::Gestion() {
	numClientes = 0;
	numProductos = 0;
	numFacturas = 0;

	for (int i = 0; i < 100; i++) {
		clientes[i] = nullptr;
		productos[i] = nullptr;
		facturas[i] = nullptr;
	}
}

Gestion::~Gestion() {
	eliminarEntidades();
	cout << "Gestion destruido." << endl;
}

int Gestion::buscar(int codigo, Tipo tipo) {
	switch (tipo) {
	case PorCliente:
		for (int i = 0; i < numClientes; i++)
			if (clientes[i]->getCodigo() == codigo)
				return i;
		break;
	case PorProducto:
		for (int i = 0; i < numProductos; i++)
			if (productos[i]->getCodigo() == codigo)
				return i;
		break;
	case PorFactura:
		for (int i = 0; i < numFacturas; i++)
			if (facturas[i]->getCodigo() == codigo)
				return i;
		break;
	}
	return -1;
}

bool Gestion::pregunta(System::String^ titulo) {
	return !(System::Windows::Forms::MessageBox::Show("Está seguro de " + titulo + " los datos?",
		"Confirmar Acción",
		System::Windows::Forms::MessageBoxButtons::YesNo,
		System::Windows::Forms::MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes);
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

	System::Windows::Forms::MessageBox::Show("Datos inicializados");
}

void Gestion::eliminarEntidades() {
	for (int i = 0; i < numFacturas; i++) {
		delete facturas[i];
	}

	for (int i = 0; i < numProductos; i++) {
		delete productos[i];
	}

	for (int i = 0; i < numClientes; i++) {
		delete clientes[i];
	}
}

void Gestion::resetear() {

	if (pregunta("resetear"))
		return;

	eliminarEntidades();

	numFacturas = 0;
	numProductos = 0;
	numClientes = 0;

	System::Windows::Forms::MessageBox::Show("Datos reseteados");
}

Cliente** Gestion::getClientes() {
	return clientes;
}

Producto** Gestion::getProductos() {
	return productos;
}

Factura** Gestion::getFacturas() {
	return facturas;
}

void Gestion::eliminar(Tipo tipo, int codigo) {
	int pos = buscar(codigo, tipo);

	switch (tipo) {
	case PorCliente:
		delete clientes[pos];
		for (int i = pos; i < numClientes - 1; i++) {
			clientes[i] = clientes[i + 1];
		}
		clientes[numClientes - 1] = nullptr;
		numClientes--;
		break;
	case PorProducto:
		delete productos[pos];
		for (int i = pos; i < numProductos - 1; i++) {
			productos[i] = productos[i + 1];
		}
		productos[numProductos - 1] = nullptr;
		numProductos--;
		break;
	case PorFactura:
		delete facturas[pos];
		for (int i = pos; i < numFacturas - 1; i++) {
			facturas[i] = facturas[i + 1];
		}
		facturas[numFacturas - 1] = nullptr;
		numFacturas--;
		break;
	}
}

DataTable^ Gestion::listar(Tipo tipo) {
	System::Data::DataTable^ dt = gcnew System::Data::DataTable();

	switch (tipo) {
	case PorCliente:
		dt->Columns->Add("codigo", System::String::typeid);
		dt->Columns->Add("nombre", System::String::typeid);

		for (int i = 0; i < 100; i++) {
			if (clientes[i] != nullptr) {
				System::Data::DataRow^ row = dt->NewRow();
				row["codigo"] = System::Convert::ToString(clientes[i]->getCodigo());
				row["nombre"] = gcnew System::String(clientes[i]->getNombre().c_str());
				dt->Rows->Add(row);
			}
			else
				break;
		}
		break;
	case PorProducto:
		dt->Columns->Add("codigo", System::String::typeid);
		dt->Columns->Add("nombre", System::String::typeid);
		dt->Columns->Add("costo", System::String::typeid);
		dt->Columns->Add("margen", System::String::typeid);
		dt->Columns->Add("precio", System::String::typeid);

		for (int i = 0; i < 100; i++) {
			if (productos[i] != nullptr) {
				System::Data::DataRow^ row = dt->NewRow();
				row["codigo"] = System::Convert::ToString(productos[i]->getCodigo());
				row["nombre"] = gcnew System::String(productos[i]->getNombre().c_str());
				row["costo"] = productos[i]->getCosto().ToString("C");
				row["margen"] = System::Convert::ToString(productos[i]->getMargen());
				row["precio"] = productos[i]->getPrecioVenta().ToString("C");
				dt->Rows->Add(row);
			}
			else
				break;
		}
		break;
	case PorFactura:
		dt->Columns->Add("codigo", System::String::typeid);
		dt->Columns->Add("cliente", System::String::typeid);
		dt->Columns->Add("precio", System::String::typeid);
		dt->Columns->Add("igv", System::String::typeid);
		dt->Columns->Add("total", System::String::typeid);

		for (int i = 0; i < 100; i++) {
			if (facturas[i] != nullptr) {
				System::Data::DataRow^ row = dt->NewRow();
				row["codigo"] = System::Convert::ToString(facturas[i]->getCodigo());
				row["cliente"] = gcnew System::String(facturas[i]->getCliente()->getNombre().c_str());
				row["precio"] = facturas[i]->getPrecioVenta().ToString("C");
				row["igv"] = facturas[i]->getImpuesto().ToString("C");
				row["total"] = facturas[i]->getTotal().ToString("C");
				dt->Rows->Add(row);
			}
			else
				break;
		}
		break;
	}
	return dt;
}

void Gestion::ingresar(Cliente* cliente) {
	clientes[numClientes] = cliente;
	numClientes++;
}

void Gestion::ingresar(Producto* producto) {
	productos[numProductos] = producto;
	numProductos++;
}

void Gestion::ingresar(Factura* factura) {
	facturas[numFacturas] = factura;
	numFacturas++;
}

DataTable^ Gestion::reporteFacturas(int codigo, Tipo tipo) {
	System::Data::DataTable^ dt = gcnew System::Data::DataTable();

	switch (tipo) {
	case PorCliente:
		dt->Columns->Add("factura", System::String::typeid);
		dt->Columns->Add("cliente", System::String::typeid);
		dt->Columns->Add("precio", System::String::typeid);
		dt->Columns->Add("impuesto", System::String::typeid);
		dt->Columns->Add("total", System::String::typeid);

		for (int i = 0; i < numFacturas; i++) {
			if (facturas[i]->getCliente()->getCodigo() == codigo) {
				System::Data::DataRow^ row = dt->NewRow();
				row["factura"] = System::Convert::ToString(facturas[i]->getCodigo());
				row["cliente"] = gcnew System::String(facturas[i]->getCliente()->getNombre().c_str());
				row["precio"] = facturas[i]->getPrecioVenta().ToString("C");
				row["impuesto"] = facturas[i]->getImpuesto().ToString("C");
				row["total"] = facturas[i]->getTotal().ToString("C");
				dt->Rows->Add(row);
			}
		}
		break;
	case PorProducto:
		dt->Columns->Add("factura", System::String::typeid);
		dt->Columns->Add("cliente", System::String::typeid);
		dt->Columns->Add("cantidad", System::String::typeid);
		dt->Columns->Add("precio", System::String::typeid);

		for (int i = 0; i < numFacturas; i++) {
			for (int j = 0; j < facturas[i]->getItems(); j++) {
				if (facturas[i]->getDetalles()[j]->getProducto()->getCodigo() == codigo) {
					System::Data::DataRow^ row = dt->NewRow();
					row["factura"] = System::Convert::ToString(facturas[i]->getCodigo());
					row["cliente"] = gcnew System::String(facturas[i]->getCliente()->getNombre().c_str());
					row["cantidad"] = System::Convert::ToString(facturas[i]->getDetalles()[j]->getCantidad());
					row["precio"] = facturas[i]->getDetalles()[j]->getPrecioVenta().ToString("C");
					dt->Rows->Add(row);
				}
			}
		}
		break;
	}
	return dt;
}

DataTable^ Gestion::reporteMonto(Tipo tipo) {
	int pos, * cantidad;
	double* acumulador, * total;
	System::Data::DataTable^ dt = gcnew System::Data::DataTable();

	switch (tipo) {
	case PorCliente:
		acumulador = new double[numClientes];

		for (int i = 0; i < numClientes; i++) {
			acumulador[i] = 0.0;
		}

		for (int i = 0; i < numFacturas; i++) {
			Factura* f = facturas[i];
			pos = buscar(f->getCliente()->getCodigo(), tipo);
			acumulador[pos] += f->getTotal();
		}
		dt->Columns->Add("codigo", System::String::typeid);
		dt->Columns->Add("nombre", System::String::typeid);
		dt->Columns->Add("monto", System::String::typeid);
		for (int i = 0; i < numClientes; i++) {
			System::Data::DataRow^ row = dt->NewRow();
			row["codigo"] = System::Convert::ToString(clientes[i]->getCodigo());
			row["nombre"] = gcnew System::String(clientes[i]->getNombre().c_str());
			row["monto"] = acumulador[i].ToString("C");
			dt->Rows->Add(row);
		}
		break;
	case PorProducto:
		cantidad = new int[numProductos];
		total = new double[numProductos];

		for (int i = 0; i < numProductos; i++) {
			cantidad[i] = 0;
			total[i] = 0.0;
		}

		for (int i = 0; i < numFacturas; i++) {
			for (int j = 0; j < facturas[i]->getItems(); j++) {
				Detalle* d = facturas[i]->getDetalles()[j];
				pos = buscar(d->getProducto()->getCodigo(), Tipo::PorProducto);
				cantidad[pos] += d->getCantidad();
				total[pos] += d->getPrecioVenta();
			}
		}
		dt->Columns->Add("codigo", System::String::typeid);
		dt->Columns->Add("nombre", System::String::typeid);
		dt->Columns->Add("cantidad", System::String::typeid);
		dt->Columns->Add("precio", System::String::typeid);
		dt->Columns->Add("total", System::String::typeid);
		for (int i = 0; i < numProductos; i++) {
			System::Data::DataRow^ row = dt->NewRow();
			row["codigo"] = System::Convert::ToString(productos[i]->getCodigo());
			row["nombre"] = gcnew System::String(productos[i]->getNombre().c_str());
			row["cantidad"] = System::Convert::ToString(cantidad[i]);
			row["precio"] = productos[i]->getPrecioVenta().ToString("C");
			row["total"] = total[i].ToString("C");
			dt->Rows->Add(row);
		}
		break;
	}
	return dt;
}