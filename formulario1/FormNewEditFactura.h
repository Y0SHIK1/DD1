#pragma once
#include <msclr\marshal.h>
#include <msclr\marshal_cppstd.h>
#include "gestion.h"
#include "factura.h"

namespace formulario1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de FormNewEditFactura
	/// </summary>
	public ref class FormNewEditFactura : public System::Windows::Forms::Form
	{
	public:
		FormNewEditFactura(void)
		{
			InitializeComponent();
			facturaEditada = nullptr;
			//
			//TODO: agregar código de constructor aquí
			//
		}
		FormNewEditFactura(Factura* factura)
		{
			InitializeComponent();
			facturaEditada = factura;
			this->txtCodigo->Text = factura->getCodigo().ToString();
			//
			//TODO: agregar código de constructor aquí
			//
		}
		void setGestion(Gestion* gestion) {
			this->gestion = gestion;
		}

		Factura* getNuevaFactura() {
			DataTable^ dt = (DataTable^)this->dgvDetalle->DataSource;
			int n = dgvDetalle->Rows->Count;
			Detalle** detalles = new Detalle * [n - 1];
			for (int i = 0; i < n - 1; i++) {
				DataRow^ row = dt->Rows[i];
				int codigo = Convert::ToInt32(row["codigo"]);
				int cantidad = Convert::ToInt32(row["cantidad"]);
				Producto* producto = gestion->getProductos()[gestion->buscar(codigo, Tipo::PorProducto)];
				detalles[i] = new Detalle(producto, cantidad);
			}
			return new Factura(Convert::ToInt32(txtCodigo->Text), gestion->getClientes()[cmbClientes->SelectedIndex], n - 1, detalles);
		}
	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~FormNewEditFactura()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		/// <summary>
		/// Variable del diseñador necesaria.
		/// </summary>
		System::ComponentModel::Container^ components;
		Gestion* gestion;
	private: System::Windows::Forms::ComboBox^ cmbClientes;
	private: System::Windows::Forms::ComboBox^ cmbProductos;
	private: System::Windows::Forms::TextBox^ txtCantidad;
	private: System::Windows::Forms::Button^ btnAgregar;




	private: System::Windows::Forms::TextBox^ txtCodigo;
	private: System::Windows::Forms::DataGridView^ dgvDetalle;
	private: System::Windows::Forms::Button^ btnGuardar;
	private: System::Windows::Forms::Button^ btnSalir;
	private: System::Windows::Forms::Label^ lblPrecio;
	private: System::Windows::Forms::Label^ lblImpuesto;
	private: System::Windows::Forms::Label^ lblTotal;







		   Factura* facturaEditada;

#pragma region Windows Form Designer generated code
		   /// <summary>
		   /// Método necesario para admitir el Diseñador. No se puede modificar
		   /// el contenido de este método con el editor de código.
		   /// </summary>
		   void InitializeComponent(void)
		   {
			   this->cmbClientes = (gcnew System::Windows::Forms::ComboBox());
			   this->cmbProductos = (gcnew System::Windows::Forms::ComboBox());
			   this->txtCantidad = (gcnew System::Windows::Forms::TextBox());
			   this->btnAgregar = (gcnew System::Windows::Forms::Button());
			   this->txtCodigo = (gcnew System::Windows::Forms::TextBox());
			   this->dgvDetalle = (gcnew System::Windows::Forms::DataGridView());
			   this->btnGuardar = (gcnew System::Windows::Forms::Button());
			   this->btnSalir = (gcnew System::Windows::Forms::Button());
			   this->lblPrecio = (gcnew System::Windows::Forms::Label());
			   this->lblImpuesto = (gcnew System::Windows::Forms::Label());
			   this->lblTotal = (gcnew System::Windows::Forms::Label());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDetalle))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // cmbClientes
			   // 
			   this->cmbClientes->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cmbClientes->FormattingEnabled = true;
			   this->cmbClientes->Location = System::Drawing::Point(173, 49);
			   this->cmbClientes->Name = L"cmbClientes";
			   this->cmbClientes->Size = System::Drawing::Size(268, 24);
			   this->cmbClientes->TabIndex = 0;
			   // 
			   // cmbProductos
			   // 
			   this->cmbProductos->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cmbProductos->FormattingEnabled = true;
			   this->cmbProductos->Location = System::Drawing::Point(173, 94);
			   this->cmbProductos->Name = L"cmbProductos";
			   this->cmbProductos->Size = System::Drawing::Size(268, 24);
			   this->cmbProductos->TabIndex = 1;
			   // 
			   // txtCantidad
			   // 
			   this->txtCantidad->Location = System::Drawing::Point(484, 94);
			   this->txtCantidad->Name = L"txtCantidad";
			   this->txtCantidad->Size = System::Drawing::Size(100, 22);
			   this->txtCantidad->TabIndex = 2;
			   // 
			   // btnAgregar
			   // 
			   this->btnAgregar->Location = System::Drawing::Point(612, 87);
			   this->btnAgregar->Name = L"btnAgregar";
			   this->btnAgregar->Size = System::Drawing::Size(94, 31);
			   this->btnAgregar->TabIndex = 3;
			   this->btnAgregar->Text = L"Agregar";
			   this->btnAgregar->UseVisualStyleBackColor = true;
			   this->btnAgregar->Click += gcnew System::EventHandler(this, &FormNewEditFactura::btnAgregar_Click);
			   // 
			   // txtCodigo
			   // 
			   this->txtCodigo->Location = System::Drawing::Point(173, 12);
			   this->txtCodigo->Name = L"txtCodigo";
			   this->txtCodigo->Size = System::Drawing::Size(100, 22);
			   this->txtCodigo->TabIndex = 4;
			   // 
			   // dgvDetalle
			   // 
			   this->dgvDetalle->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvDetalle->Location = System::Drawing::Point(37, 135);
			   this->dgvDetalle->Name = L"dgvDetalle";
			   this->dgvDetalle->ReadOnly = true;
			   this->dgvDetalle->RowHeadersWidth = 51;
			   this->dgvDetalle->RowTemplate->Height = 24;
			   this->dgvDetalle->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvDetalle->Size = System::Drawing::Size(762, 258);
			   this->dgvDetalle->TabIndex = 5;
			   // 
			   // btnGuardar
			   // 
			   this->btnGuardar->Location = System::Drawing::Point(219, 449);
			   this->btnGuardar->Name = L"btnGuardar";
			   this->btnGuardar->Size = System::Drawing::Size(89, 36);
			   this->btnGuardar->TabIndex = 6;
			   this->btnGuardar->Text = L"Guardar";
			   this->btnGuardar->UseVisualStyleBackColor = true;
			   this->btnGuardar->Click += gcnew System::EventHandler(this, &FormNewEditFactura::btnGuardar_Click);
			   // 
			   // btnSalir
			   // 
			   this->btnSalir->Location = System::Drawing::Point(437, 449);
			   this->btnSalir->Name = L"btnSalir";
			   this->btnSalir->Size = System::Drawing::Size(91, 36);
			   this->btnSalir->TabIndex = 7;
			   this->btnSalir->Text = L"Salir";
			   this->btnSalir->UseVisualStyleBackColor = true;
			   this->btnSalir->Click += gcnew System::EventHandler(this, &FormNewEditFactura::btnSalir_Click);
			   // 
			   // lblPrecio
			   // 
			   this->lblPrecio->AutoSize = true;
			   this->lblPrecio->Location = System::Drawing::Point(721, 405);
			   this->lblPrecio->Name = L"lblPrecio";
			   this->lblPrecio->Size = System::Drawing::Size(31, 16);
			   this->lblPrecio->TabIndex = 8;
			   this->lblPrecio->Text = L"0.00";
			   // 
			   // lblImpuesto
			   // 
			   this->lblImpuesto->AutoSize = true;
			   this->lblImpuesto->Location = System::Drawing::Point(721, 434);
			   this->lblImpuesto->Name = L"lblImpuesto";
			   this->lblImpuesto->Size = System::Drawing::Size(31, 16);
			   this->lblImpuesto->TabIndex = 9;
			   this->lblImpuesto->Text = L"0.00";
			   // 
			   // lblTotal
			   // 
			   this->lblTotal->AutoSize = true;
			   this->lblTotal->Location = System::Drawing::Point(721, 462);
			   this->lblTotal->Name = L"lblTotal";
			   this->lblTotal->Size = System::Drawing::Size(31, 16);
			   this->lblTotal->TabIndex = 10;
			   this->lblTotal->Text = L"0.00";
			   // 
			   // FormNewEditFactura
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(835, 512);
			   this->Controls->Add(this->lblTotal);
			   this->Controls->Add(this->lblImpuesto);
			   this->Controls->Add(this->lblPrecio);
			   this->Controls->Add(this->btnSalir);
			   this->Controls->Add(this->btnGuardar);
			   this->Controls->Add(this->dgvDetalle);
			   this->Controls->Add(this->txtCodigo);
			   this->Controls->Add(this->btnAgregar);
			   this->Controls->Add(this->txtCantidad);
			   this->Controls->Add(this->cmbProductos);
			   this->Controls->Add(this->cmbClientes);
			   this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			   this->MaximizeBox = false;
			   this->MinimizeBox = false;
			   this->Name = L"FormNewEditFactura";
			   this->Text = L"FormNewEditFactura";
			   this->Load += gcnew System::EventHandler(this, &FormNewEditFactura::FormNewEditFactura_Load);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDetalle))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();

		   }
#pragma endregion
	private: System::Void FormNewEditFactura_Load(System::Object^ sender, System::EventArgs^ e) {
		this->cmbClientes->DisplayMember = "nombre";
		this->cmbClientes->ValueMember = "codigo";
		this->cmbClientes->DataSource = gestion->listar(Tipo::PorCliente);

		this->cmbProductos->DisplayMember = "nombre";
		this->cmbProductos->ValueMember = "codigo";
		this->cmbProductos->DataSource = gestion->listar(Tipo::PorProducto);

		System::Data::DataTable^ dt = gcnew System::Data::DataTable();
		dt->Columns->Add("codigo", System::String::typeid);
		dt->Columns->Add("nombre", System::String::typeid);
		dt->Columns->Add("cantidad", System::String::typeid);
		dt->Columns->Add("precio", System::String::typeid);
		dt->Columns->Add("venta", System::String::typeid);

		if (facturaEditada != nullptr) {
			this->cmbClientes->SelectedValue = facturaEditada->getCliente()->getCodigo();
			this->lblPrecio->Text = facturaEditada->getPrecioVenta().ToString("C");
			this->lblImpuesto->Text = facturaEditada->getImpuesto().ToString("C");
			this->lblTotal->Text = facturaEditada->getTotal().ToString("C");
			this->txtCodigo->Enabled = false;
			for (int i = 0; i < facturaEditada->getItems(); i++) {
				System::Data::DataRow^ row = dt->NewRow();
				row["codigo"] = System::Convert::ToString(facturaEditada->getDetalles()[i]->getProducto()->getCodigo());
				row["nombre"] = gcnew System::String(facturaEditada->getDetalles()[i]->getProducto()->getNombre().c_str());
				row["cantidad"] = System::Convert::ToString(facturaEditada->getDetalles()[i]->getCantidad());
				row["precio"] = facturaEditada->getDetalles()[i]->getProducto()->getPrecioVenta().ToString("C");
				row["venta"] = facturaEditada->getDetalles()[i]->getPrecioVenta().ToString("C");
				dt->Rows->Add(row);
			}
		}
		else {
			this->cmbClientes->SelectedIndex = -1;
			this->txtCodigo->Focus();
		}

		this->dgvDetalle->DataSource = dt;
		this->cmbProductos->SelectedIndex = -1;
	}
	private: System::Void btnAgregar_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtCantidad->Text)) {
			MessageBox::Show("Por favor ingrese una cantidad válida.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		int cantidad;
		if (!Int32::TryParse(this->txtCantidad->Text, cantidad) || cantidad <= 0) {
			MessageBox::Show("Por favor, ingrese una cantidad válida.");
			return;
		}

		if (this->cmbProductos->SelectedIndex == -1) {
			MessageBox::Show("Por favor, seleccione un producto.");
			return;
		}

		Producto* productoSeleccionado = gestion->getProductos()[cmbProductos->SelectedIndex];

		double precioVenta = productoSeleccionado->getPrecioVenta();
		double venta = precioVenta * cantidad;

		System::Data::DataTable^ dt = (System::Data::DataTable^)this->dgvDetalle->DataSource;

		if (dt == nullptr) {
			dt = gcnew System::Data::DataTable();
			dt->Columns->Add("codigo", System::String::typeid);
			dt->Columns->Add("nombre", System::String::typeid);
			dt->Columns->Add("cantidad", System::String::typeid);
			dt->Columns->Add("precio", System::String::typeid);
			dt->Columns->Add("venta", System::String::typeid);
			this->dgvDetalle->DataSource = dt;
		}

		System::Data::DataRow^ nuevaFila = dt->NewRow();
		nuevaFila["codigo"] = productoSeleccionado->getCodigo().ToString();
		nuevaFila["nombre"] = gcnew System::String(productoSeleccionado->getNombre().c_str());
		nuevaFila["cantidad"] = cantidad.ToString();
		nuevaFila["precio"] = precioVenta.ToString("C");
		nuevaFila["venta"] = venta.ToString("C");

		dt->Rows->Add(nuevaFila);

		ActualizarLabels();

		this->cmbProductos->SelectedIndex = -1;
		this->txtCantidad->Clear();
		this->cmbProductos->Focus();
	}
	private: void ActualizarLabels() {
		double precioTotal = 0.0;
		DataTable^ dt = (DataTable^)this->dgvDetalle->DataSource;
		int n = dgvDetalle->Rows->Count;
		for (int i = 0; i < n - 1; i++) {
			DataRow^ row = dt->Rows[i];
			int codigo = Convert::ToInt32(row["codigo"]);
			int cantidad = Convert::ToInt32(row["cantidad"]);
			Producto* producto = gestion->getProductos()[gestion->buscar(codigo, Tipo::PorProducto)];
			double precioVenta = producto->getPrecioVenta() * cantidad;
			precioTotal += precioVenta;
		}
		double impuesto = precioTotal * 0.18;
		double total = precioTotal + impuesto;

		this->lblPrecio->Text = precioTotal.ToString("C");
		this->lblImpuesto->Text = impuesto.ToString("C");
		this->lblTotal->Text = total.ToString("C");
	}
	private: System::Void btnGuardar_Click(System::Object^ sender, System::EventArgs^ e) {
		if (String::IsNullOrWhiteSpace(txtCodigo->Text)) {
			MessageBox::Show("Por favor ingrese un código válido.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		int codigoIngresado;
		if (!Int32::TryParse(txtCodigo->Text, codigoIngresado)) {
			MessageBox::Show("El código debe ser un número válido.", "Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		if (facturaEditada != nullptr) {
			DataTable^ dt = (DataTable^)this->dgvDetalle->DataSource;
			facturaEditada->setCodigo(Convert::ToInt32(txtCodigo->Text));
			facturaEditada->setCliente(gestion->getClientes()[gestion->buscar(Convert::ToInt32(cmbClientes->SelectedValue), Tipo::PorCliente)]);
			int n = dgvDetalle->Rows->Count;
			Detalle** detalles = new Detalle * [n - 1];
			for (int i = 0; i < n - 1; i++) {
				DataRow^ row = dt->Rows[i];
				int codigo = Convert::ToInt32(row["codigo"]);
				int cantidad = Convert::ToInt32(row["cantidad"]);
				Producto* producto = gestion->getProductos()[gestion->buscar(codigo, Tipo::PorProducto)];
				detalles[i] = new Detalle(producto, cantidad);
			}
			facturaEditada->setItems(n - 1);
			facturaEditada->setDetalles(detalles);
		}
		else
			Factura* nuevoFactura = getNuevaFactura();
		this->DialogResult = System::Windows::Forms::DialogResult::OK;
		this->Close();
	}
	private: System::Void btnSalir_Click(System::Object^ sender, System::EventArgs^ e) {
		this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
		this->Close();
	}
	};
}