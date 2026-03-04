#include "gestion.h"

using namespace System;
using namespace System::Windows::Forms;

// Funciones auxiliares para obtener códigos
int obtenerCodigoCliente(Cliente* c) { return c->getCodigo(); }
int obtenerCodigoProducto(Producto* p) { return p->getCodigo(); }
int obtenerCodigoFactura(Factura* f) { return f->getCodigo(); }

// Constructor
Gestion::Gestion() {
    // Inicialización vacía - las listas se crean automáticamente
    Console::WriteLine("Sistema de Facturacion Iniciado");
}

// Destructor
Gestion::~Gestion() {
    eliminarEntidades();
    Console::WriteLine("Gestion destruido.");
}

// Getters para elementos individuales
Cliente* Gestion::getCliente(int indice) {
    return clientes.obtener(indice);
}

Producto* Gestion::getProducto(int indice) {
    return productos.obtener(indice);
}

Factura* Gestion::getFactura(int indice) {
    return facturas.obtener(indice);
}

// Método para mostrar cuadros de diálogo de confirmación
bool Gestion::pregunta(System::String^ titulo) {
    return !(MessageBox::Show("¿Está seguro de " + titulo + " los datos?",
        "Confirmar Acción",
        MessageBoxButtons::YesNo,
        MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes);
}

// Método de búsqueda por código
int Gestion::buscar(int codigo, Tipo tipo) {
    switch (tipo) {
    case Tipo::PorCliente:
        return clientes.buscarIndice(codigo, obtenerCodigoCliente);
    case Tipo::PorProducto:
        return productos.buscarIndice(codigo, obtenerCodigoProducto);
    case Tipo::PorFactura:
        return facturas.buscarIndice(codigo, obtenerCodigoFactura);
    }
    return -1;
}

// Método para inicializar datos de prueba
void Gestion::inicializar() {
    if (pregunta("inicializar"))
        return;

    // Eliminar datos existentes
    eliminarEntidades();

    // Crear clientes
    clientes.insertar(new Cliente(1111, "Juan"));
    clientes.insertar(new Cliente(2222, "Jose"));
    clientes.insertar(new Cliente(3333, "Luis"));

    // Crear productos
    productos.insertar(new Producto(101, "Mouse", 20, 0.3));
    productos.insertar(new Producto(102, "Teclado", 40, 0.2));
    productos.insertar(new Producto(103, "Screen", 300, 0.25));
    productos.insertar(new Producto(104, "C.P.U.", 1000, 0.15));

    // Obtener índices para las facturas
    int idxCliente2 = clientes.buscarIndice(3333, obtenerCodigoCliente); // Luis
    int idxCliente1 = clientes.buscarIndice(2222, obtenerCodigoCliente); // Jose
    int idxCliente0 = clientes.buscarIndice(1111, obtenerCodigoCliente); // Juan

    int idxProducto3 = productos.buscarIndice(104, obtenerCodigoProducto); // C.P.U.
    int idxProducto2 = productos.buscarIndice(103, obtenerCodigoProducto); // Screen
    int idxProducto1 = productos.buscarIndice(102, obtenerCodigoProducto); // Teclado
    int idxProducto0 = productos.buscarIndice(101, obtenerCodigoProducto); // Mouse

    // Crear factura 901
    ListaEnlazada<Detalle*> detallesFact1;
    detallesFact1.insertar(new Detalle(getProducto(idxProducto3), 1));
    detallesFact1.insertar(new Detalle(getProducto(idxProducto2), 2));
    detallesFact1.insertar(new Detalle(getProducto(idxProducto1), 3));
    detallesFact1.insertar(new Detalle(getProducto(idxProducto0), 4));
    facturas.insertar(new Factura(901, getCliente(idxCliente2), detallesFact1));

    // Crear factura 902
    ListaEnlazada<Detalle*> detallesFact2;
    detallesFact2.insertar(new Detalle(getProducto(idxProducto3), 4));
    detallesFact2.insertar(new Detalle(getProducto(idxProducto2), 3));
    detallesFact2.insertar(new Detalle(getProducto(idxProducto1), 2));
    detallesFact2.insertar(new Detalle(getProducto(idxProducto0), 1));
    facturas.insertar(new Factura(902, getCliente(idxCliente1), detallesFact2));

    // Crear factura 903
    ListaEnlazada<Detalle*> detallesFact3;
    detallesFact3.insertar(new Detalle(getProducto(idxProducto0), 2));
    detallesFact3.insertar(new Detalle(getProducto(idxProducto2), 4));
    detallesFact3.insertar(new Detalle(getProducto(idxProducto3), 1));
    detallesFact3.insertar(new Detalle(getProducto(idxProducto1), 3));
    facturas.insertar(new Factura(903, getCliente(idxCliente0), detallesFact3));

    MessageBox::Show("Datos inicializados correctamente.", "Información",
        MessageBoxButtons::OK, MessageBoxIcon::Information);
}

// Método para eliminar todas las entidades
void Gestion::eliminarEntidades() {
    // Eliminar facturas (ellas se encargan de eliminar sus detalles)
    while (facturas.getCantidad() > 0) {
        delete facturas.obtener(0);
        facturas.eliminar(0);
    }

    // Eliminar productos
    while (productos.getCantidad() > 0) {
        delete productos.obtener(0);
        productos.eliminar(0);
    }

    // Eliminar clientes
    while (clientes.getCantidad() > 0) {
        delete clientes.obtener(0);
        clientes.eliminar(0);
    }
}

// Método para resetear todos los datos
void Gestion::resetear() {
    if (pregunta("resetear"))
        return;

    eliminarEntidades();
    MessageBox::Show("Datos reseteados correctamente.", "Información",
        MessageBoxButtons::OK, MessageBoxIcon::Information);
}

// Método para eliminar una entidad específica
void Gestion::eliminar(Tipo tipo, int codigo) {
    int pos = buscar(codigo, tipo);

    switch (tipo) {
    case Tipo::PorCliente:
        if (pos >= 0) {
            delete clientes.obtener(pos);
            clientes.eliminar(pos);
        }
        break;
    case Tipo::PorProducto:
        if (pos >= 0) {
            delete productos.obtener(pos);
            productos.eliminar(pos);
        }
        break;
    case Tipo::PorFactura:
        if (pos >= 0) {
            delete facturas.obtener(pos);
            facturas.eliminar(pos);
        }
        break;
    }
}

// Métodos para ingresar nuevas entidades
void Gestion::ingresar(Cliente* cliente) {
    clientes.insertar(cliente);
}

void Gestion::ingresar(Producto* producto) {
    productos.insertar(producto);
}

void Gestion::ingresar(Factura* factura) {
    facturas.insertar(factura);
}

// Método para listar entidades en un DataTable
DataTable^ Gestion::listar(Tipo tipo) {
    DataTable^ dt = gcnew DataTable();

    switch (tipo) {
    case Tipo::PorCliente:
    {
        dt->Columns->Add("codigo", String::typeid);
        dt->Columns->Add("nombre", String::typeid);
        dt->Columns->Add("nombre_completo", String::typeid); // Para mostrar en ComboBox

        for (int i = 0; i < clientes.getCantidad(); i++) {
            Cliente* c = clientes.obtener(i);
            DataRow^ row = dt->NewRow();
            row["codigo"] = c->getCodigo().ToString();
            row["nombre"] = gcnew String(c->getNombre().c_str());
            row["nombre_completo"] = c->getCodigo().ToString() + " - " + gcnew String(c->getNombre().c_str());
            dt->Rows->Add(row);
        }
        break;
    }
    case Tipo::PorProducto:
    {
        dt->Columns->Add("codigo", String::typeid);
        dt->Columns->Add("nombre", String::typeid);
        dt->Columns->Add("costo", String::typeid);
        dt->Columns->Add("margen", String::typeid);
        dt->Columns->Add("precio", String::typeid);
        dt->Columns->Add("nombre_completo", String::typeid); // Para mostrar en ComboBox

        for (int i = 0; i < productos.getCantidad(); i++) {
            Producto* p = productos.obtener(i);
            DataRow^ row = dt->NewRow();
            row["codigo"] = p->getCodigo().ToString();
            row["nombre"] = gcnew String(p->getNombre().c_str());
            row["costo"] = p->getCosto().ToString("C");
            row["margen"] = p->getMargen().ToString("P0");
            row["precio"] = p->getPrecioVenta().ToString("C");
            row["nombre_completo"] = p->getCodigo().ToString() + " - " + gcnew String(p->getNombre().c_str()) +
                " - S/ " + p->getPrecioVenta().ToString();
            dt->Rows->Add(row);
        }
        break;
    }
    case Tipo::PorFactura:
    {
        dt->Columns->Add("codigo", String::typeid);
        dt->Columns->Add("cliente_codigo", String::typeid);
        dt->Columns->Add("cliente_nombre", String::typeid);
        dt->Columns->Add("precio", String::typeid);
        dt->Columns->Add("igv", String::typeid);
        dt->Columns->Add("total", String::typeid);

        for (int i = 0; i < facturas.getCantidad(); i++) {
            Factura* f = facturas.obtener(i);
            DataRow^ row = dt->NewRow();
            row["codigo"] = f->getCodigo().ToString();
            row["cliente_codigo"] = f->getCliente()->getCodigo().ToString();
            row["cliente_nombre"] = gcnew String(f->getCliente()->getNombre().c_str());
            row["precio"] = f->getPrecioVenta().ToString("C");
            row["igv"] = f->getImpuesto().ToString("C");
            row["total"] = f->getTotal().ToString("C");
            dt->Rows->Add(row);
        }
        break;
    }
    }
    return dt;
}

// Método para reporte de facturas por cliente o producto
DataTable^ Gestion::reporteFacturas(int codigo, Tipo tipo) {
    DataTable^ dt = gcnew DataTable();

    switch (tipo) {
    case Tipo::PorCliente:
    {
        dt->Columns->Add("factura", String::typeid);
        dt->Columns->Add("fecha", String::typeid);
        dt->Columns->Add("precio", String::typeid);
        dt->Columns->Add("impuesto", String::typeid);
        dt->Columns->Add("total", String::typeid);

        for (int i = 0; i < facturas.getCantidad(); i++) {
            Factura* f = facturas.obtener(i);
            if (f->getCliente()->getCodigo() == codigo) {
                DataRow^ row = dt->NewRow();
                row["factura"] = f->getCodigo().ToString();
                row["fecha"] = DateTime::Now.ToShortDateString(); // Simplificado
                row["precio"] = f->getPrecioVenta().ToString("C");
                row["impuesto"] = f->getImpuesto().ToString("C");
                row["total"] = f->getTotal().ToString("C");
                dt->Rows->Add(row);
            }
        }
        break;
    }
    case Tipo::PorProducto:
    {
        dt->Columns->Add("factura", String::typeid);
        dt->Columns->Add("cliente", String::typeid);
        dt->Columns->Add("cantidad", String::typeid);
        dt->Columns->Add("precio_unitario", String::typeid);
        dt->Columns->Add("precio_total", String::typeid);

        for (int i = 0; i < facturas.getCantidad(); i++) {
            Factura* f = facturas.obtener(i);
            for (int j = 0; j < f->getCantidadDetalles(); j++) {
                Detalle* d = f->getDetalle(j);
                if (d->getProducto()->getCodigo() == codigo) {
                    DataRow^ row = dt->NewRow();
                    row["factura"] = f->getCodigo().ToString();
                    row["cliente"] = gcnew String(f->getCliente()->getNombre().c_str());
                    row["cantidad"] = d->getCantidad().ToString();
                    row["precio_unitario"] = d->getProducto()->getPrecioVenta().ToString("C");
                    row["precio_total"] = d->getPrecioVenta().ToString("C");
                    dt->Rows->Add(row);
                }
            }
        }
        break;
    }
    }
    return dt;
}

// Método para reporte de montos por cliente o producto
DataTable^ Gestion::reporteMonto(Tipo tipo) {
    DataTable^ dt = gcnew DataTable();

    switch (tipo) {
    case Tipo::PorCliente:
    {
        dt->Columns->Add("codigo", String::typeid);
        dt->Columns->Add("nombre", String::typeid);
        dt->Columns->Add("monto", String::typeid);
        dt->Columns->Add("cantidad_facturas", String::typeid);

        // Inicializar arreglos para acumuladores
        double* acumulador = new double[clientes.getCantidad()];
        int* contadorFacturas = new int[clientes.getCantidad()];

        for (int i = 0; i < clientes.getCantidad(); i++) {
            acumulador[i] = 0.0;
            contadorFacturas[i] = 0;
        }

        // Calcular montos por cliente
        for (int i = 0; i < facturas.getCantidad(); i++) {
            Factura* f = facturas.obtener(i);
            int pos = buscar(f->getCliente()->getCodigo(), Tipo::PorCliente);
            if (pos >= 0) {
                acumulador[pos] += f->getTotal();
                contadorFacturas[pos]++;
            }
        }

        // Llenar DataTable
        for (int i = 0; i < clientes.getCantidad(); i++) {
            Cliente* c = clientes.obtener(i);
            DataRow^ row = dt->NewRow();
            row["codigo"] = c->getCodigo().ToString();
            row["nombre"] = gcnew String(c->getNombre().c_str());
            row["monto"] = acumulador[i].ToString("C");
            row["cantidad_facturas"] = contadorFacturas[i].ToString();
            dt->Rows->Add(row);
        }

        delete[] acumulador;
        delete[] contadorFacturas;
        break;
    }
    case Tipo::PorProducto:
    {
        dt->Columns->Add("codigo", String::typeid);
        dt->Columns->Add("nombre", String::typeid);
        dt->Columns->Add("cantidad", String::typeid);
        dt->Columns->Add("precio_unitario", String::typeid);
        dt->Columns->Add("total", String::typeid);
        dt->Columns->Add("veces_vendido", String::typeid);

        // Inicializar arreglos para acumuladores
        int* cantidadVendida = new int[productos.getCantidad()];
        double* totalVendido = new double[productos.getCantidad()];
        int* vecesVendido = new int[productos.getCantidad()];

        for (int i = 0; i < productos.getCantidad(); i++) {
            cantidadVendida[i] = 0;
            totalVendido[i] = 0.0;
            vecesVendido[i] = 0;
        }

        // Calcular ventas por producto
        for (int i = 0; i < facturas.getCantidad(); i++) {
            Factura* f = facturas.obtener(i);
            for (int j = 0; j < f->getCantidadDetalles(); j++) {
                Detalle* d = f->getDetalle(j);
                int pos = buscar(d->getProducto()->getCodigo(), Tipo::PorProducto);
                if (pos >= 0) {
                    cantidadVendida[pos] += d->getCantidad();
                    totalVendido[pos] += d->getPrecioVenta();
                    vecesVendido[pos]++;
                }
            }
        }

        // Llenar DataTable
        for (int i = 0; i < productos.getCantidad(); i++) {
            Producto* p = productos.obtener(i);
            DataRow^ row = dt->NewRow();
            row["codigo"] = p->getCodigo().ToString();
            row["nombre"] = gcnew String(p->getNombre().c_str());
            row["cantidad"] = cantidadVendida[i].ToString();
            row["precio_unitario"] = p->getPrecioVenta().ToString("C");
            row["total"] = totalVendido[i].ToString("C");
            row["veces_vendido"] = vecesVendido[i].ToString();
            dt->Rows->Add(row);
        }

        delete[] cantidadVendida;
        delete[] totalVendido;
        delete[] vecesVendido;
        break;
    }
    }
    return dt;
}