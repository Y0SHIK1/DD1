#pragma once
#ifndef _DETALLE_H_
#define _DETALLE_H_

#include "producto.h"

class Detalle {
private:
	Producto* producto;
	int cantidad;
public:
	Detalle();
	Detalle(Producto*, int);
	~Detalle();

	void setProducto(Producto*);
	Producto* getProducto();

	void setCantidad(int);
	int getCantidad();

	double getPrecioVenta();
};

// Función auxiliar para obtener código (necesaria para ListaEnlazada)
int obtenerCodigoDetalle(Detalle* d);

#endif