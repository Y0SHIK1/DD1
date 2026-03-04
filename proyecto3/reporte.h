#pragma once
#ifndef _REPORTE_H_
#define _REPORTE_H_

#include "gestion.h"

class Reportes {
private:
    static Gestion* gestion;

public:
    static void setGestion(Gestion* g);

    static void facturasPorCliente();
    static void facturasPorProducto();
    static void montoVendidoPorProducto();
    static void montoVendidoPorCliente();
};

#endif