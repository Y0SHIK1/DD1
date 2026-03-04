// menu.cpp
#include <iostream>
#include "menu.h"
using namespace std;

void Menu::principal() {
    cout << "PROYECTO 2: Menu de Opciones\n\n";
    cout << "1. Mantenimiento de Clientes\n";
    cout << "2. Mantenimiento de Productos\n";
    cout << "3. Mantenimiento de Facturas\n";
    cout << "4. Reportes\n";
    cout << "5. Inicializar\n";
    cout << "6. Resetear\n";
    cout << "0. Salir\n\n";
    cout << "Elija la opcion: ";
}

void Menu::operaciones(const string& titulo) {
    cout << "Menu de " << titulo << "\n\n";
    cout << "1. Ingresar " << titulo << "\n";
    cout << "2. Eliminar " << titulo << "\n";
    cout << "3. Editar " << titulo << "\n";
    cout << "4. Listar " << titulo << "\n";
    cout << "5. Mostrar " << titulo << "\n";
    cout << "6. Salir\n\n";
    cout << "Elija la opcion: ";
}

void Menu::reportes() {
    cout << "Menu de Reportes\n\n";
    cout << "1. Facturas por Cliente\n";
    cout << "2. Facturas por Producto\n";
    cout << "3. Monto Vendido por Producto\n";
    cout << "4. Monto Vendido por Cliente\n";
    cout << "5. Salir\n\n";
    cout << "Elija la opcion: ";
}