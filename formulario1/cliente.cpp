#include "cliente.h"

Cliente::Cliente() {
	codigo = 0;
	nombre = "";
}

Cliente::Cliente(int codigo, string nombre) {
	this->codigo = codigo;
	this->nombre = nombre;
}

Cliente::~Cliente() {
	cout << "Cliente " << nombre << " destruido." << endl;
}

void Cliente::setCodigo(int codigo) {
	this->codigo = codigo;
}

int Cliente::getCodigo() {
	return codigo;
}

void Cliente::setNombre(string nombre) {
	this->nombre = nombre;
}

string Cliente::getNombre() {
	return nombre;
}