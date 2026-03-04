#pragma once
#ifndef _LISTADO_H_
#define _LISTADO_H_

#include <string>
#include "gestion.h"

using namespace std;

class Listado {
private:
    static Gestion* gestion;

public:
    static void setGestion(Gestion* g);
    static void listar(const string& titulo);
};

#endif