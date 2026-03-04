#include "factura.h"

Factura::Factura() {
	codigo = 0;
	cliente = new Cliente();
}

Factura::Factura(int codigo, Cliente* cliente, ListaEnlazada<Detalle*>& listaDetalles) {
	this->codigo = codigo;
	this->cliente = cliente;
	// Copiar los detalles de la lista recibida
	for (int i = 0; i < listaDetalles.getCantidad(); i++) {
		Detalle* d = listaDetalles.obtener(i);
		this->detalles.insertar(new Detalle(d->getProducto(), d->getCantidad()));
	}
}

Factura::~Factura() {
	// Liberar memoria de los detalles
	while (detalles.getCantidad() > 0) {
		delete detalles.obtener(0);
		detalles.eliminar(0);
	}
	cout << "Factura " << codigo << " destruido." << endl;
}

void Factura::setCodigo(int codigo) {
	this->codigo = codigo;
}

int Factura::getCodigo() {
	return codigo;
}

void Factura::setCliente(Cliente* cliente) {
	this->cliente = cliente;
}

Cliente* Factura::getCliente() {
	return cliente;
}

void Factura::agregarDetalle(Detalle* detalle) {
	detalles.insertar(detalle);
}

void Factura::eliminarDetalle(int indice) {
	if (indice >= 0 && indice < detalles.getCantidad()) {
		delete detalles.obtener(indice);
		detalles.eliminar(indice);
	}
}

void Factura::eliminarDetallePorProducto(int codigoProducto) {
	for (int i = detalles.getCantidad() - 1; i >= 0; i--) {
		Detalle* d = detalles.obtener(i);
		if (d->getProducto()->getCodigo() == codigoProducto) {
			delete d;
			detalles.eliminar(i);
		}
	}
}

Detalle* Factura::getDetalle(int indice) {
	if (indice >= 0 && indice < detalles.getCantidad()) {
		return detalles.obtener(indice);
	}
	return nullptr;
}

int Factura::getCantidadDetalles() {
	return detalles.getCantidad();
}

ListaEnlazada<Detalle*>& Factura::getDetalles() {
	return detalles;
}

double Factura::getPrecioVenta() {
	double precioVenta = 0.0;
	for (int i = 0; i < detalles.getCantidad(); i++) {
		precioVenta += detalles.obtener(i)->getPrecioVenta();
	}
	return precioVenta;
}

double Factura::getImpuesto() {
	return getPrecioVenta() * 0.18;
}

double Factura::getTotal() {
	return getPrecioVenta() + getImpuesto();
}