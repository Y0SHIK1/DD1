#pragma once
#include "gestion.h"
#include "factura.h"

namespace formulario3 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Runtime::InteropServices;

	public ref class FormNewEditFactura : public System::Windows::Forms::Form
	{
	public:
		// Constructor para nueva factura
		FormNewEditFactura()
		{
			InitializeComponent();
			facturaEditada = nullptr;
			detallesTemp = gcnew DataTable();
			ConfigurarDataTableDetalles();
		}

		// Constructor para editar factura existente
		FormNewEditFactura(Factura* factura)
		{
			InitializeComponent();
			facturaEditada = factura;
			detallesTemp = gcnew DataTable();
			ConfigurarDataTableDetalles();
			CargarDatosFactura();
		}

		void setGestion(Gestion* gestion) {
			this->gestion = gestion;
		}

		Factura* getNuevaFactura() {
			ListaEnlazada<Detalle*> listaDetalles;

			for (int i = 0; i < detallesTemp->Rows->Count; i++) {
				DataRow^ row = detallesTemp->Rows[i];
				int codigo = Convert::ToInt32(row->default["codigo"]);
				int cantidad = Convert::ToInt32(row->default["cantidad"]);

				int pos = gestion->buscar(codigo, Tipo::PorProducto);
				if (pos >= 0) {
					Producto* producto = gestion->getProducto(pos);
					listaDetalles.insertar(new Detalle(producto, cantidad));
				}
			}

			int posCliente = cmbClientes->SelectedIndex;
			Cliente* cliente = gestion->getCliente(posCliente);

			return new Factura(Convert::ToInt32(txtCodigo->Text), cliente, listaDetalles);
		}

	protected:
		~FormNewEditFactura()
		{
			if (components)
			{
				delete components;
			}
			delete detallesTemp;
		}

	private:
		Gestion* gestion;
		Factura* facturaEditada;
		DataTable^ detallesTemp;
		System::ComponentModel::Container^ components;

		// Controles del formulario
		System::Windows::Forms::ComboBox^ cmbClientes;
		System::Windows::Forms::ComboBox^ cmbProductos;
		System::Windows::Forms::TextBox^ txtCantidad;
		System::Windows::Forms::Button^ btnAgregar;
		System::Windows::Forms::Button^ btnQuitar;
		System::Windows::Forms::TextBox^ txtCodigo;
		System::Windows::Forms::DataGridView^ dgvDetalle;
		System::Windows::Forms::Button^ btnGuardar;
		System::Windows::Forms::Button^ btnSalir;
		System::Windows::Forms::Label^ lblPrecio;
		System::Windows::Forms::Label^ lblImpuesto;
		System::Windows::Forms::Label^ lblTotal;

		// Función auxiliar para convertir String^ a std::string
		std::string StringToStdString(String^ str) {
			if (str == nullptr) return "";
			IntPtr p = Marshal::StringToHGlobalAnsi(str);
			std::string result = static_cast<const char*>(p.ToPointer());
			Marshal::FreeHGlobal(p);
			return result;
		}

		void ConfigurarDataTableDetalles() {
			detallesTemp->Columns->Add("codigo", int::typeid);
			detallesTemp->Columns->Add("nombre", String::typeid);
			detallesTemp->Columns->Add("cantidad", int::typeid);
			detallesTemp->Columns->Add("precio_unitario", double::typeid);
			detallesTemp->Columns->Add("precio_total", double::typeid);
			dgvDetalle->DataSource = detallesTemp;

			// Configurar columnas
			dgvDetalle->Columns["codigo"]->HeaderText = "Código";
			dgvDetalle->Columns["nombre"]->HeaderText = "Producto";
			dgvDetalle->Columns["cantidad"]->HeaderText = "Cantidad";
			dgvDetalle->Columns["precio_unitario"]->HeaderText = "P. Unit.";
			dgvDetalle->Columns["precio_total"]->HeaderText = "Total";

			// Formato de moneda
			dgvDetalle->Columns["precio_unitario"]->DefaultCellStyle->Format = "C2";
			dgvDetalle->Columns["precio_total"]->DefaultCellStyle->Format = "C2";
		}

		void CargarDatosFactura() {
			if (facturaEditada != nullptr) {
				txtCodigo->Text = facturaEditada->getCodigo().ToString();
				txtCodigo->ReadOnly = true;

				// Cargar detalles existentes
				for (int i = 0; i < facturaEditada->getCantidadDetalles(); i++) {
					Detalle* d = facturaEditada->getDetalle(i);
					DataRow^ row = detallesTemp->NewRow();
					row->default["codigo"] = d->getProducto()->getCodigo();
					row->default["nombre"] = gcnew String(d->getProducto()->getNombre().c_str());
					row->default["cantidad"] = d->getCantidad();
					row->default["precio_unitario"] = d->getProducto()->getPrecioVenta();
					row->default["precio_total"] = d->getPrecioVenta();
					detallesTemp->Rows->Add(row);
				}

				ActualizarLabels();
			}
		}

		void CargarClientes() {
			DataTable^ dt = gestion->listar(Tipo::PorCliente);
			cmbClientes->DataSource = dt;
			cmbClientes->DisplayMember = "nombre_completo";
			cmbClientes->ValueMember = "codigo";

			if (facturaEditada != nullptr) {
				// Seleccionar el cliente de la factura
				for (int i = 0; i < dt->Rows->Count; i++) {
					if (Convert::ToInt32(dt->Rows[i]->default["codigo"]) == facturaEditada->getCliente()->getCodigo()) {
						cmbClientes->SelectedIndex = i;
						break;
					}
				}
			}
		}

		void CargarProductos() {
			DataTable^ dt = gestion->listar(Tipo::PorProducto);
			cmbProductos->DataSource = dt;
			cmbProductos->DisplayMember = "nombre_completo";
			cmbProductos->ValueMember = "codigo";
		}

		void ActualizarLabels() {
			double precioTotal = 0.0;

			for (int i = 0; i < detallesTemp->Rows->Count; i++) {
				precioTotal += Convert::ToDouble(detallesTemp->Rows[i]->default["precio_total"]);
			}

			double impuesto = precioTotal * 0.18;
			double total = precioTotal + impuesto;

			lblPrecio->Text = precioTotal.ToString("C");
			lblImpuesto->Text = impuesto.ToString("C");
			lblTotal->Text = total.ToString("C");
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->cmbClientes = (gcnew System::Windows::Forms::ComboBox());
			this->cmbProductos = (gcnew System::Windows::Forms::ComboBox());
			this->txtCantidad = (gcnew System::Windows::Forms::TextBox());
			this->btnAgregar = (gcnew System::Windows::Forms::Button());
			this->btnQuitar = (gcnew System::Windows::Forms::Button());
			this->txtCodigo = (gcnew System::Windows::Forms::TextBox());
			this->dgvDetalle = (gcnew System::Windows::Forms::DataGridView());
			this->btnGuardar = (gcnew System::Windows::Forms::Button());
			this->btnSalir = (gcnew System::Windows::Forms::Button());
			this->lblPrecio = (gcnew System::Windows::Forms::Label());
			this->lblImpuesto = (gcnew System::Windows::Forms::Label());
			this->lblTotal = (gcnew System::Windows::Forms::Label());

			Label^ lblCodigo = gcnew Label();
			Label^ lblCliente = gcnew Label();
			Label^ lblProducto = gcnew Label();
			Label^ lblCantidad = gcnew Label();
			Label^ lblPrecioLabel = gcnew Label();
			Label^ lblImpuestoLabel = gcnew Label();
			Label^ lblTotalLabel = gcnew Label();

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDetalle))->BeginInit();
			this->SuspendLayout();

			// lblCodigo
			lblCodigo->AutoSize = true;
			lblCodigo->Location = System::Drawing::Point(20, 20);
			lblCodigo->Size = System::Drawing::Size(50, 17);
			lblCodigo->Text = "Factura:";

			// txtCodigo
			this->txtCodigo->Location = System::Drawing::Point(120, 17);
			this->txtCodigo->Size = System::Drawing::Size(100, 22);

			// lblCliente
			lblCliente->AutoSize = true;
			lblCliente->Location = System::Drawing::Point(20, 55);
			lblCliente->Size = System::Drawing::Size(51, 17);
			lblCliente->Text = "Cliente:";

			// cmbClientes
			this->cmbClientes->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbClientes->Location = System::Drawing::Point(120, 52);
			this->cmbClientes->Size = System::Drawing::Size(300, 24);

			// lblProducto
			lblProducto->AutoSize = true;
			lblProducto->Location = System::Drawing::Point(20, 90);
			lblProducto->Size = System::Drawing::Size(62, 17);
			lblProducto->Text = "Producto:";

			// cmbProductos
			this->cmbProductos->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbProductos->Location = System::Drawing::Point(120, 87);
			this->cmbProductos->Size = System::Drawing::Size(300, 24);

			// lblCantidad
			lblCantidad->AutoSize = true;
			lblCantidad->Location = System::Drawing::Point(430, 90);
			lblCantidad->Size = System::Drawing::Size(61, 17);
			lblCantidad->Text = "Cantidad:";

			// txtCantidad
			this->txtCantidad->Location = System::Drawing::Point(500, 87);
			this->txtCantidad->Size = System::Drawing::Size(60, 22);

			// btnAgregar
			this->btnAgregar->Location = System::Drawing::Point(570, 86);
			this->btnAgregar->Size = System::Drawing::Size(80, 25);
			this->btnAgregar->Text = "Agregar";
			this->btnAgregar->Click += gcnew System::EventHandler(this, &FormNewEditFactura::btnAgregar_Click);

			// btnQuitar
			this->btnQuitar->Location = System::Drawing::Point(660, 86);
			this->btnQuitar->Size = System::Drawing::Size(80, 25);
			this->btnQuitar->Text = "Quitar";
			this->btnQuitar->Click += gcnew System::EventHandler(this, &FormNewEditFactura::btnQuitar_Click);

			// dgvDetalle
			this->dgvDetalle->Location = System::Drawing::Point(20, 130);
			this->dgvDetalle->Size = System::Drawing::Size(720, 250);
			this->dgvDetalle->ReadOnly = true;
			this->dgvDetalle->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
			this->dgvDetalle->AllowUserToAddRows = false;

			// lblPrecioLabel
			lblPrecioLabel->AutoSize = true;
			lblPrecioLabel->Location = System::Drawing::Point(450, 400);
			lblPrecioLabel->Size = System::Drawing::Size(73, 17);
			lblPrecioLabel->Text = "P. Venta:";

			// lblPrecio - CORREGIDO: Usando System::Drawing::Font explícitamente
			this->lblPrecio->AutoSize = true;
			this->lblPrecio->Location = System::Drawing::Point(550, 400);
			this->lblPrecio->Size = System::Drawing::Size(44, 17);
			this->lblPrecio->Text = "S/ 0.00";
			this->lblPrecio->Font = gcnew System::Drawing::Font("Arial", 8, System::Drawing::FontStyle::Bold);

			// lblImpuestoLabel
			lblImpuestoLabel->AutoSize = true;
			lblImpuestoLabel->Location = System::Drawing::Point(450, 430);
			lblImpuestoLabel->Size = System::Drawing::Size(38, 17);
			lblImpuestoLabel->Text = "IGV:";

			// lblImpuesto - CORREGIDO: Usando System::Drawing::Font explícitamente
			this->lblImpuesto->AutoSize = true;
			this->lblImpuesto->Location = System::Drawing::Point(550, 430);
			this->lblImpuesto->Size = System::Drawing::Size(44, 17);
			this->lblImpuesto->Text = "S/ 0.00";
			this->lblImpuesto->Font = gcnew System::Drawing::Font("Arial", 8, System::Drawing::FontStyle::Bold);

			// lblTotalLabel
			lblTotalLabel->AutoSize = true;
			lblTotalLabel->Location = System::Drawing::Point(450, 460);
			lblTotalLabel->Size = System::Drawing::Size(40, 17);
			lblTotalLabel->Text = "Total:";

			// lblTotal - CORREGIDO: Usando System::Drawing::Font explícitamente
			this->lblTotal->AutoSize = true;
			this->lblTotal->Location = System::Drawing::Point(550, 460);
			this->lblTotal->Size = System::Drawing::Size(44, 17);
			this->lblTotal->Text = "S/ 0.00";
			this->lblTotal->Font = gcnew System::Drawing::Font("Arial", 10, System::Drawing::FontStyle::Bold);

			// btnGuardar
			this->btnGuardar->Location = System::Drawing::Point(500, 500);
			this->btnGuardar->Size = System::Drawing::Size(100, 35);
			this->btnGuardar->Text = "Guardar";
			this->btnGuardar->Click += gcnew System::EventHandler(this, &FormNewEditFactura::btnGuardar_Click);

			// btnSalir
			this->btnSalir->Location = System::Drawing::Point(620, 500);
			this->btnSalir->Size = System::Drawing::Size(100, 35);
			this->btnSalir->Text = "Cancelar";
			this->btnSalir->Click += gcnew System::EventHandler(this, &FormNewEditFactura::btnSalir_Click);

			// FormNewEditFactura
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(760, 550);
			this->Controls->Add(this->btnSalir);
			this->Controls->Add(this->btnGuardar);
			this->Controls->Add(this->lblTotal);
			this->Controls->Add(this->lblImpuesto);
			this->Controls->Add(this->lblPrecio);
			this->Controls->Add(lblTotalLabel);
			this->Controls->Add(lblImpuestoLabel);
			this->Controls->Add(lblPrecioLabel);
			this->Controls->Add(this->dgvDetalle);
			this->Controls->Add(this->btnQuitar);
			this->Controls->Add(this->btnAgregar);
			this->Controls->Add(this->txtCantidad);
			this->Controls->Add(lblCantidad);
			this->Controls->Add(this->cmbProductos);
			this->Controls->Add(lblProducto);
			this->Controls->Add(this->cmbClientes);
			this->Controls->Add(lblCliente);
			this->Controls->Add(this->txtCodigo);
			this->Controls->Add(lblCodigo);

			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormNewEditFactura";
			this->StartPosition = FormStartPosition::CenterParent;
			this->Load += gcnew System::EventHandler(this, &FormNewEditFactura::FormNewEditFactura_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvDetalle))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		System::Void FormNewEditFactura_Load(System::Object^ sender, System::EventArgs^ e) {
			CargarClientes();
			CargarProductos();

			if (facturaEditada == nullptr) {
				this->Text = "Nueva Factura";
			}
			else {
				this->Text = "Editar Factura";
			}
		}

		System::Void btnAgregar_Click(System::Object^ sender, System::EventArgs^ e) {
			if (cmbProductos->SelectedIndex < 0) {
				MessageBox::Show("Seleccione un producto.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (String::IsNullOrWhiteSpace(txtCantidad->Text)) {
				MessageBox::Show("Ingrese una cantidad.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtCantidad->Focus();
				return;
			}

			int cantidad;
			if (!Int32::TryParse(txtCantidad->Text, cantidad) || cantidad <= 0) {
				MessageBox::Show("Ingrese una cantidad válida.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtCantidad->Focus();
				return;
			}

			DataRowView^ rowView = (DataRowView^)cmbProductos->SelectedItem;
			int codigo = Convert::ToInt32(rowView->default["codigo"]);
			String^ nombre = rowView->default["nombre"]->ToString();
			double precioUnitario = Convert::ToDouble(rowView->default["precio"]->ToString()->Replace("S/ ", ""));

			// Verificar si el producto ya está en la lista
			for (int i = 0; i < detallesTemp->Rows->Count; i++) {
				if (Convert::ToInt32(detallesTemp->Rows[i]->default["codigo"]) == codigo) {
					MessageBox::Show("El producto ya está en la factura.", "Validación",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
			}

			DataRow^ newRow = detallesTemp->NewRow();
			newRow->default["codigo"] = codigo;
			newRow->default["nombre"] = nombre;
			newRow->default["cantidad"] = cantidad;
			newRow->default["precio_unitario"] = precioUnitario;
			newRow->default["precio_total"] = precioUnitario * cantidad;
			detallesTemp->Rows->Add(newRow);

			ActualizarLabels();
			txtCantidad->Clear();
			cmbProductos->SelectedIndex = -1;
		}

		System::Void btnQuitar_Click(System::Object^ sender, System::EventArgs^ e) {
			if (dgvDetalle->SelectedRows->Count > 0) {
				int rowIndex = dgvDetalle->SelectedRows[0]->Index;
				if (rowIndex < detallesTemp->Rows->Count) {
					detallesTemp->Rows->RemoveAt(rowIndex);
					ActualizarLabels();
				}
			}
			else {
				MessageBox::Show("Seleccione un detalle para quitar.", "Información",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
		}

		System::Void btnGuardar_Click(System::Object^ sender, System::EventArgs^ e) {
			if (String::IsNullOrWhiteSpace(txtCodigo->Text)) {
				MessageBox::Show("Ingrese el número de factura.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtCodigo->Focus();
				return;
			}

			int codigoFactura;
			if (!Int32::TryParse(txtCodigo->Text, codigoFactura) || codigoFactura <= 0) {
				MessageBox::Show("El código de factura debe ser un número válido.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtCodigo->Focus();
				return;
			}

			if (cmbClientes->SelectedIndex < 0) {
				MessageBox::Show("Seleccione un cliente.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			if (detallesTemp->Rows->Count == 0) {
				MessageBox::Show("Agregue al menos un producto a la factura.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}

			// Verificar que el código no exista (solo para nuevas facturas)
			if (facturaEditada == nullptr) {
				if (gestion->buscar(codigoFactura, Tipo::PorFactura) >= 0) {
					MessageBox::Show("Ya existe una factura con ese código.", "Error",
						MessageBoxButtons::OK, MessageBoxIcon::Error);
					txtCodigo->Focus();
					return;
				}
			}

			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->Close();
		}

		System::Void btnSalir_Click(System::Object^ sender, System::EventArgs^ e) {
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Close();
		}
	};
}