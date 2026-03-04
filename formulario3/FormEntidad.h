#pragma once
#include "gestion.h"
#include "FormNewEditEntidad.h"
#include "FormNewEditFactura.h"

namespace formulario3 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class FormEntidad : public System::Windows::Forms::Form
	{
	public:
		FormEntidad(Tipo tipo)
		{
			InitializeComponent();
			this->tipo = tipo;
			ConfigurarTitulo();
		}

		void setGestion(Gestion* gestion) {
			this->gestion = gestion;
		}

		void refrescarDatos() {
			CargarDatos();
		}

	protected:
		~FormEntidad()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::DataGridView^ dgvEntidad;
		System::Windows::Forms::Button^ btnIngresar;
		System::Windows::Forms::Button^ btnEditar;
		System::Windows::Forms::Button^ btnEliminar;
		System::Windows::Forms::Button^ btnRefrescar;
		System::ComponentModel::Container^ components;

		Gestion* gestion;
		Tipo tipo;

		void ConfigurarTitulo() {
			switch (tipo) {
			case Tipo::PorCliente:
				this->Text = "Mantenimiento de Clientes";
				break;
			case Tipo::PorProducto:
				this->Text = "Mantenimiento de Productos";
				break;
			case Tipo::PorFactura:
				this->Text = "Mantenimiento de Facturas";
				break;
			}
		}

		void CargarDatos() {
			try {
				dgvEntidad->DataSource = nullptr;
				dgvEntidad->DataSource = gestion->listar(tipo);

				// Configurar columnas según el tipo
				switch (tipo) {
				case Tipo::PorCliente:
					if (dgvEntidad->Columns->Count > 0) {
						dgvEntidad->Columns["codigo"]->HeaderText = "Código";
						dgvEntidad->Columns["nombre"]->HeaderText = "Nombre";
						dgvEntidad->Columns["nombre_completo"]->Visible = false;
					}
					break;
				case Tipo::PorProducto:
					if (dgvEntidad->Columns->Count > 0) {
						dgvEntidad->Columns["codigo"]->HeaderText = "Código";
						dgvEntidad->Columns["nombre"]->HeaderText = "Nombre";
						dgvEntidad->Columns["costo"]->HeaderText = "Costo";
						dgvEntidad->Columns["margen"]->HeaderText = "Margen";
						dgvEntidad->Columns["precio"]->HeaderText = "Precio Venta";
						dgvEntidad->Columns["nombre_completo"]->Visible = false;
					}
					break;
				case Tipo::PorFactura:
					if (dgvEntidad->Columns->Count > 0) {
						dgvEntidad->Columns["codigo"]->HeaderText = "Factura N°";
						dgvEntidad->Columns["cliente_codigo"]->HeaderText = "Cliente Cód.";
						dgvEntidad->Columns["cliente_nombre"]->HeaderText = "Cliente";
						dgvEntidad->Columns["precio"]->HeaderText = "P. Venta";
						dgvEntidad->Columns["igv"]->HeaderText = "IGV";
						dgvEntidad->Columns["total"]->HeaderText = "Total";
					}
					break;
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error al cargar datos: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->dgvEntidad = (gcnew System::Windows::Forms::DataGridView());
			this->btnIngresar = (gcnew System::Windows::Forms::Button());
			this->btnEditar = (gcnew System::Windows::Forms::Button());
			this->btnEliminar = (gcnew System::Windows::Forms::Button());
			this->btnRefrescar = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEntidad))->BeginInit();
			this->SuspendLayout();
			// 
			// dgvEntidad
			// 
			this->dgvEntidad->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvEntidad->Location = System::Drawing::Point(20, 13);
			this->dgvEntidad->Margin = System::Windows::Forms::Padding(4);
			this->dgvEntidad->Name = L"dgvEntidad";
			this->dgvEntidad->ReadOnly = true;
			this->dgvEntidad->RowHeadersWidth = 51;
			this->dgvEntidad->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvEntidad->Size = System::Drawing::Size(920, 350);
			this->dgvEntidad->TabIndex = 0;
			// 
			// btnIngresar
			// 
			this->btnIngresar->Location = System::Drawing::Point(20, 380);
			this->btnIngresar->Margin = System::Windows::Forms::Padding(4);
			this->btnIngresar->Name = L"btnIngresar";
			this->btnIngresar->Size = System::Drawing::Size(120, 40);
			this->btnIngresar->TabIndex = 1;
			this->btnIngresar->Text = L"Ingresar";
			this->btnIngresar->UseVisualStyleBackColor = true;
			this->btnIngresar->Click += gcnew System::EventHandler(this, &FormEntidad::btnIngresar_Click);
			// 
			// btnEditar
			// 
			this->btnEditar->Location = System::Drawing::Point(160, 380);
			this->btnEditar->Margin = System::Windows::Forms::Padding(4);
			this->btnEditar->Name = L"btnEditar";
			this->btnEditar->Size = System::Drawing::Size(120, 40);
			this->btnEditar->TabIndex = 2;
			this->btnEditar->Text = L"Editar";
			this->btnEditar->UseVisualStyleBackColor = true;
			this->btnEditar->Click += gcnew System::EventHandler(this, &FormEntidad::btnEditar_Click);
			// 
			// btnEliminar
			// 
			this->btnEliminar->Location = System::Drawing::Point(300, 380);
			this->btnEliminar->Margin = System::Windows::Forms::Padding(4);
			this->btnEliminar->Name = L"btnEliminar";
			this->btnEliminar->Size = System::Drawing::Size(120, 40);
			this->btnEliminar->TabIndex = 3;
			this->btnEliminar->Text = L"Eliminar";
			this->btnEliminar->UseVisualStyleBackColor = true;
			this->btnEliminar->Click += gcnew System::EventHandler(this, &FormEntidad::btnEliminar_Click);
			// 
			// btnRefrescar
			// 
			this->btnRefrescar->Location = System::Drawing::Point(440, 380);
			this->btnRefrescar->Margin = System::Windows::Forms::Padding(4);
			this->btnRefrescar->Name = L"btnRefrescar";
			this->btnRefrescar->Size = System::Drawing::Size(120, 40);
			this->btnRefrescar->TabIndex = 4;
			this->btnRefrescar->Text = L"Refrescar";
			this->btnRefrescar->UseVisualStyleBackColor = true;
			this->btnRefrescar->Click += gcnew System::EventHandler(this, &FormEntidad::btnRefrescar_Click);
			// 
			// FormEntidad
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(960, 440);
			this->Controls->Add(this->btnRefrescar);
			this->Controls->Add(this->btnEliminar);
			this->Controls->Add(this->btnEditar);
			this->Controls->Add(this->btnIngresar);
			this->Controls->Add(this->dgvEntidad);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->Margin = System::Windows::Forms::Padding(4);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormEntidad";
			this->Load += gcnew System::EventHandler(this, &FormEntidad::FormEntidad_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEntidad))->EndInit();
			this->ResumeLayout(false);
		}
#pragma endregion

	private:
		System::Void FormEntidad_Load(System::Object^ sender, System::EventArgs^ e) {
			CargarDatos();
		}

		System::Void btnIngresar_Click(System::Object^ sender, System::EventArgs^ e) {
			switch (tipo) {
			case Tipo::PorCliente: {
				FormNewEditEntidad^ formCliente = gcnew FormNewEditEntidad(Tipo::PorCliente);
				if (formCliente->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
					gestion->ingresar(formCliente->getNuevoCliente());
					CargarDatos();
				}
				break;
			}
			case Tipo::PorProducto: {
				FormNewEditEntidad^ formProducto = gcnew FormNewEditEntidad(Tipo::PorProducto);
				if (formProducto->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
					gestion->ingresar(formProducto->getNuevoProducto());
					CargarDatos();
				}
				break;
			}
			case Tipo::PorFactura: {
				FormNewEditFactura^ formFactura = gcnew FormNewEditFactura();
				formFactura->setGestion(gestion);
				if (formFactura->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
					gestion->ingresar(formFactura->getNuevaFactura());
					CargarDatos();
				}
				break;
			}
			}
		}

		System::Void btnEditar_Click(System::Object^ sender, System::EventArgs^ e) {
			if (this->dgvEntidad->SelectedRows->Count > 0) {
				int rowIndex = this->dgvEntidad->SelectedRows[0]->Index;

				if (rowIndex >= 0 && rowIndex < gestion->getClientes().getCantidad()) {

					if (tipo == Tipo::PorFactura) {
						Factura* facturaSeleccionada = gestion->getFactura(rowIndex);
						FormNewEditFactura^ formEditar = gcnew FormNewEditFactura(facturaSeleccionada);
						formEditar->setGestion(gestion);
						if (formEditar->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
							CargarDatos();
						}
					}
					else {
						FormNewEditEntidad^ formEditar;
						switch (tipo) {
						case Tipo::PorCliente: {
							Cliente* clienteSeleccionado = gestion->getCliente(rowIndex);
							formEditar = gcnew FormNewEditEntidad(clienteSeleccionado);
							break;
						}
						case Tipo::PorProducto: {
							Producto* productoSeleccionado = gestion->getProducto(rowIndex);
							formEditar = gcnew FormNewEditEntidad(productoSeleccionado);
							break;
						}
						}
						if (formEditar->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
							CargarDatos();
						}
					}
				}
			}
			else {
				MessageBox::Show("Por favor, seleccione un registro para editar.", "Información",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
		}

		System::Void btnEliminar_Click(System::Object^ sender, System::EventArgs^ e) {
			if (this->dgvEntidad->SelectedRows->Count > 0) {
				int rowIndex = this->dgvEntidad->SelectedRows[0]->Index;

				if (rowIndex >= 0) {

					System::Windows::Forms::DialogResult result = MessageBox::Show("¿Está seguro de eliminar este registro?",
						"Confirmar Eliminación", MessageBoxButtons::YesNo, MessageBoxIcon::Warning);

					if (result == System::Windows::Forms::DialogResult::Yes) {
						try {
							switch (this->tipo) {
							case Tipo::PorCliente: {
								Cliente* clienteSeleccionado = gestion->getCliente(rowIndex);
								gestion->eliminar(Tipo::PorCliente, clienteSeleccionado->getCodigo());
								break;
							}
							case Tipo::PorProducto: {
								Producto* productoSeleccionado = gestion->getProducto(rowIndex);
								gestion->eliminar(Tipo::PorProducto, productoSeleccionado->getCodigo());
								break;
							}
							case Tipo::PorFactura: {
								Factura* facturaSeleccionada = gestion->getFactura(rowIndex);
								gestion->eliminar(Tipo::PorFactura, facturaSeleccionada->getCodigo());
								break;
							}
							}
							CargarDatos();
							MessageBox::Show("Registro eliminado correctamente.", "Información",
								MessageBoxButtons::OK, MessageBoxIcon::Information);
						}
						catch (Exception^ ex) {
							MessageBox::Show("Error al eliminar: " + ex->Message, "Error",
								MessageBoxButtons::OK, MessageBoxIcon::Error);
						}
					}
				}
			}
			else {
				MessageBox::Show("Por favor, seleccione un registro para eliminar.", "Información",
					MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
		}

		System::Void btnRefrescar_Click(System::Object^ sender, System::EventArgs^ e) {
			CargarDatos();
		}
	};
}