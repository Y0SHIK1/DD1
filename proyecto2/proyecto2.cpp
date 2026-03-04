#include "gestion.h"
#include "mantenimiento.h"
#include "reporte.h"
#include "menu.h"
#include "listado.h"

int main() {
    Gestion* gestion = new Gestion();

    Mantenimiento::setGestion(gestion);
    Reportes::setGestion(gestion);
    Listado::setGestion(gestion);

    int opcion;
    do {
        Menu::principal();
        cin >> opcion;
        switch (opcion) {
        case 1: gestion->operaciones("Clientes"); break;
        case 2: gestion->operaciones("Productos"); break;
        case 3: gestion->operaciones("Facturas"); break;
        case 4: gestion->reportes(); break;
        case 5: gestion->inicializar(); break;
        case 6: gestion->resetear(); break;
        }
        if (opcion != 0) {
            system("pause");
            system("cls");
        }
    } while (opcion != 0);

    delete gestion;
    return 0;
}
