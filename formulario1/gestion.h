#pragma once
#ifndef _GESTION_H_
#define _GESTION_H_

#include "factura.h"
#include "producto.h"
using namespace System::Data;

enum Tipo {
	PorCliente,
	PorProducto,
	PorFactura
};

class Gestion {
private:

	int numClientes = 0, numProductos = 0, numFacturas = 0;

	Cliente* clientes[100];
	Producto* productos[100];
	Factura* facturas[100];


public:
	Gestion();
	~Gestion();
	bool pregunta(System::String^);
	int buscar(int, Tipo);
	void inicializar();
	void eliminarEntidades();
	void resetear();
	void eliminar(Tipo, int);
	void ingresar(Cliente*);
	void ingresar(Producto*);
	void ingresar(Factura*);
	DataTable^ listar(Tipo);
	DataTable^ reporteFacturas(int, Tipo);
	DataTable^ reporteMonto(Tipo);
	Cliente** getClientes();
	Producto** getProductos();
	Factura** getFacturas();
};


#endif