#pragma once
#include "gestion.h"

class Mantenimiento {
private:
    static Gestion* gestion;
public:
    static void setGestion(Gestion* g);

    static void ingresar(string titulo);
    static void eliminar(string titulo);
    static void editar(string titulo);
    static void mostrar(string titulo);
};
