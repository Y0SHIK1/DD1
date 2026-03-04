#pragma once
#ifndef _GESTION_H_
#define _GESTION_H_

#include "factura.h"
#include "producto.h"

class Gestion {
private:

	int numClientes = 0, numProductos = 0, numFacturas = 0;

	Cliente *clientes[100];
	Producto *productos[100];
	Factura *facturas[100];

public:
	Gestion();
	~Gestion();
	int buscar(int, string);
	int cantidad(string);
	bool pregunta(string);
	void inicializar();
	void eliminarEntidades();
	void resetear();
	void ingresar(string);
	void mostrar(string);
	void editar(string);
	void eliminar(string);
	void operaciones(string);
	void reportes();
	void listar(string);
	void menuPrincipal();
	void menuOperaciones(string);
	void menuReportes();
	void facturasPorCliente();
	void facturasPorProducto();
	void montoVendidoPorProducto();
	void montoVendidoPorCliente();
};


#endif