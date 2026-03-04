#include "factura.h"

Factura::Factura() {
	codigo = 0;
	cliente = new Cliente();
	items = 0;
	*detalles = new Detalle();
}

Factura::Factura(int codigo, Cliente* cliente, int items, Detalle* detalles[]) {
	this->codigo = codigo;
	this->cliente = cliente;
	this->items = items;
	for (int i = 0; i < items; i++) {
		this->detalles[i] = detalles[i];
	}
}

Factura::~Factura() {
	for (int i = 0; i < items; i++) {
		delete this->detalles[i];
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

void Factura::setItems(int items) {
	this->items = items;
}

int Factura::getItems() {
	return items;
}

void Factura::setDetalles(Detalle* detalles[]) {
	for (int i = 0; i < items; i++) {
		this->detalles[i] = detalles[i];
	}
}

Detalle** Factura::getDetalles() {
	return detalles;
}

double Factura::getPrecioVenta() {
	double precioVenta = 0.0;
	for (int i = 0; i < items; i++) {
		precioVenta += detalles[i]->getPrecioVenta();
	}
	return precioVenta;
}

double Factura::getImpuesto() {
	return getPrecioVenta() * 0.18;
}

double Factura::getTotal() {
	return getPrecioVenta() + getImpuesto();
}