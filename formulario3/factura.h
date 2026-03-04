#pragma once
#ifndef _FACTURA_H_
#define _FACTURA_H_

#include "cliente.h"
#include "detalle.h"
#include "ListaEnlazada.h"

class Factura {
private:
	int codigo;
	Cliente* cliente;
	ListaEnlazada<Detalle*> detalles;  // Ahora usa ListaEnlazada en lugar de arreglo
public:
	Factura();
	Factura(int, Cliente*, ListaEnlazada<Detalle*>&);
	~Factura();

	void setCodigo(int);
	int getCodigo();
	void setCliente(Cliente*);
	Cliente* getCliente();

	// Métodos para manejar detalles
	void agregarDetalle(Detalle* detalle);
	void eliminarDetalle(int indice);
	void eliminarDetallePorProducto(int codigoProducto);
	Detalle* getDetalle(int indice);
	int getCantidadDetalles();
	ListaEnlazada<Detalle*>& getDetalles();

	// Métodos de cálculo
	double getPrecioVenta();
	double getImpuesto();
	double getTotal();
};

// Función auxiliar para obtener código de factura
int obtenerCodigoFactura(Factura* f);

#endif