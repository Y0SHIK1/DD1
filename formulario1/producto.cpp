#include "producto.h"

Producto::Producto() {
	codigo = 0;
	nombre = "";
	costo = 0.0;
	margen = 0.0;
}

Producto::Producto(int codigo, string nombre, double costo, double margen) {
	this->codigo = codigo;
	this->nombre = nombre;
	this->costo = costo;
	this->margen = margen;
}

Producto::~Producto() {
	cout << "Producto " << nombre << " destruido." << endl;
}

void Producto::setCodigo(int codigo) {
	this->codigo = codigo;
}

int Producto::getCodigo() {
	return codigo;
}

void Producto::setNombre(string nombre) {
	this->nombre = nombre;
}

string Producto::getNombre() {
	return nombre;
}

void Producto::setCosto(double costo) {
	this->costo = costo;
}

double Producto::getCosto() {
	return costo;
}

void Producto::setMargen(double margen) {
	this->margen = margen;
}

double Producto::getMargen() {
	return margen;
}

double Producto::getPrecioVenta() {
	return costo * (1 + margen);
}
