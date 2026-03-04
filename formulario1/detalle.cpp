#include "detalle.h"

Detalle::Detalle() {
	producto = new Producto();
	cantidad = 0;
}

Detalle::Detalle(Producto* producto, int cantidad) {
	this->producto = producto;
	this->cantidad = cantidad;
}

Detalle::~Detalle() {
	cout << "detalle de producto " << producto->getNombre() << " destruido." << endl;
}

void Detalle::setProducto(Producto* producto) {
	this->producto = producto;
}

Producto* Detalle::getProducto() {
	return producto;
}

void Detalle::setCantidad(int cantidad) {
	this->cantidad = cantidad;
}

int Detalle::getCantidad() {
	return cantidad;
}

double Detalle::getPrecioVenta() {
	return producto->getPrecioVenta() * cantidad;
}