#pragma once
#ifndef _MANTENIMIENTO_H_
#define _MANTENIMIENTO_H_

#include "gestion.h"
#include <string>
using namespace std;

class Mantenimiento {
private:
    static Gestion* gestion;

public:
    static void setGestion(Gestion* g);

    static void ingresar(const string& titulo);
    static void eliminar(const string& titulo);
    static void editar(const string& titulo);
    static void mostrar(const string& titulo);
};

#endif