#pragma once
#ifndef _CLIENTE_H_
#define _CLIENTE_H_

#include <iostream>
using namespace std;

class Cliente {
private:
	int codigo;
	string nombre;
public:
	Cliente();
	Cliente(int, string);
	~Cliente();

	void setCodigo(int);
	int getCodigo();

	void setNombre(string);
	string getNombre();
};

#endif