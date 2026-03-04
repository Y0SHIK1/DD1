#pragma once
#ifndef _PRODUCTO_H_
#define _PRODUCTO_H_

#include <iostream>
using namespace std;

class Producto {
private:
	int codigo;
	string nombre;
	double costo;
	double margen;
public:
	Producto();
	Producto(int, string, double, double);
	~Producto();

	void setCodigo(int);
	int getCodigo();

	void setNombre(string);
	string getNombre();

	void setCosto(double);
	double getCosto();

	void setMargen(double);
	double getMargen();

	double getPrecioVenta();
};

#endif