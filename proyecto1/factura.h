#pragma once
#ifndef _FACTURA_H_
#define _FACTURA_H_

#include "cliente.h"
#include "detalle.h"

class Factura {
private:
	int codigo;
	Cliente* cliente;
	int items;
	Detalle* detalles[100];
public:
	Factura();
	Factura(int, Cliente*, int, Detalle* []);
	~Factura();

	void setCodigo(int);
	int getCodigo();
	void setCliente(Cliente*);
	Cliente* getCliente();
	void setItems(int);
	int getItems();
	void setDetalles(Detalle* []);
	Detalle** getDetalles();
	double getPrecioVenta();
	double getImpuesto();
	double getTotal();
};

#endif