#include "gestion.h"

int main()
{
	int opcion = 0;
	Gestion* gestion = new Gestion();

	do {
		gestion->menuPrincipal();
		cin >> opcion;
		switch (opcion) {
		case 1: gestion->operaciones("Clientes"); break;
		case 2: gestion->operaciones("Productos"); break;
		case 3: gestion->operaciones("Facturas"); break;
		case 4: gestion->reportes(); break;
		case 5: gestion->inicializar(); break;
		case 6: gestion->resetear(); break;
		case 0: delete gestion;
			cout << "Hasta Luego...\n"; break;
		default: cout << "Opcion invalida...\n"; break;
		}
		if (opcion != 0) {
			system("pause");
			system("cls");
		}
	} while (opcion != 0);

	return 0;
}