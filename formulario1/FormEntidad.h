#pragma once
#include "gestion.h"
#include "FormNewEditEntidad.h"
#include "FormNewEditFactura.h"

namespace formulario1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for FormEntidad
	/// </summary>
	public ref class FormEntidad : public System::Windows::Forms::Form
	{
	public:
		FormEntidad(Tipo tipo)
		{
			InitializeComponent();
			this->tipo = tipo;
			//
			//TODO: Add the constructor code here
			//
		}

		void setGestion(Gestion* gestion) {
			this->gestion = gestion;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~FormEntidad()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ dgvEntidad;
	protected:

	protected:



	private: System::Windows::Forms::Button^ btnIngresar;
	private: System::Windows::Forms::Button^ btnEditar;
	private: System::Windows::Forms::Button^ btnEliminar;
	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;
		Gestion* gestion;
		Tipo tipo;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->dgvEntidad = (gcnew System::Windows::Forms::DataGridView());
			this->btnIngresar = (gcnew System::Windows::Forms::Button());
			this->btnEditar = (gcnew System::Windows::Forms::Button());
			this->btnEliminar = (gcnew System::Windows::Forms::Button());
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
			this->dgvEntidad->Size = System::Drawing::Size(768, 194);
			this->dgvEntidad->TabIndex = 0;
			// 
			// btnIngresar
			// 
			this->btnIngresar->Location = System::Drawing::Point(20, 230);
			this->btnIngresar->Margin = System::Windows::Forms::Padding(4);
			this->btnIngresar->Name = L"btnIngresar";
			this->btnIngresar->Size = System::Drawing::Size(101, 36);
			this->btnIngresar->TabIndex = 1;
			this->btnIngresar->Text = L"Ingresar";
			this->btnIngresar->UseVisualStyleBackColor = true;
			this->btnIngresar->Click += gcnew System::EventHandler(this, &FormEntidad::btnIngresar_Click);
			// 
			// btnEditar
			// 
			this->btnEditar->Location = System::Drawing::Point(142, 230);
			this->btnEditar->Margin = System::Windows::Forms::Padding(4);
			this->btnEditar->Name = L"btnEditar";
			this->btnEditar->Size = System::Drawing::Size(103, 36);
			this->btnEditar->TabIndex = 2;
			this->btnEditar->Text = L"Editar";
			this->btnEditar->UseVisualStyleBackColor = true;
			this->btnEditar->Click += gcnew System::EventHandler(this, &FormEntidad::btnEditar_Click);
			// 
			// btnEliminar
			// 
			this->btnEliminar->Location = System::Drawing::Point(263, 230);
			this->btnEliminar->Margin = System::Windows::Forms::Padding(4);
			this->btnEliminar->Name = L"btnEliminar";
			this->btnEliminar->Size = System::Drawing::Size(100, 36);
			this->btnEliminar->TabIndex = 3;
			this->btnEliminar->Text = L"Eliminar";
			this->btnEliminar->UseVisualStyleBackColor = true;
			this->btnEliminar->Click += gcnew System::EventHandler(this, &FormEntidad::btnEliminar_Click);
			// 
			// FormEntidad
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(801, 277);
			this->Controls->Add(this->btnEliminar);
			this->Controls->Add(this->btnEditar);
			this->Controls->Add(this->btnIngresar);
			this->Controls->Add(this->dgvEntidad);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->Margin = System::Windows::Forms::Padding(4);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormEntidad";
			this->Text = L"FormEntidad";
			this->Load += gcnew System::EventHandler(this, &FormEntidad::FormEntidad_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEntidad))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void FormEntidad_Load(System::Object^ sender, System::EventArgs^ e) {
		switch (this->tipo) {
		case PorCliente:
			this->dgvEntidad->DataSource = gestion->listar(Tipo::PorCliente);
			break;
		case PorProducto:
			this->dgvEntidad->DataSource = gestion->listar(Tipo::PorProducto);
			break;
		case PorFactura:
			this->dgvEntidad->DataSource = gestion->listar(Tipo::PorFactura);
			break;
		}
	}
	private: System::Void btnIngresar_Click(System::Object^ sender, System::EventArgs^ e) {
		switch (tipo) {
		case PorCliente: {
			FormNewEditEntidad^ formCliente = gcnew FormNewEditEntidad(Tipo::PorCliente);
			formCliente->Text = "Cliente";
			if (formCliente->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
				gestion->ingresar(formCliente->getNuevoCliente());
			}
			break;
		}
		case PorProducto: {
			FormNewEditEntidad^ formProducto = gcnew FormNewEditEntidad(Tipo::PorProducto);
			formProducto->Text = "Producto";
			if (formProducto->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
				gestion->ingresar(formProducto->getNuevoProducto());
			}
			break;
		}
		case PorFactura: {
			FormNewEditFactura^ formFactura = gcnew FormNewEditFactura();
			formFactura->Text = "Factura";
			formFactura->setGestion(gestion);
			if (formFactura->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
				gestion->ingresar(formFactura->getNuevaFactura());
			}
			break;
		}
		}
		this->FormEntidad_Load(sender, e);
	}
	private: System::Void btnEditar_Click(System::Object^ sender, System::EventArgs^ e) {
		if (this->dgvEntidad->SelectedRows->Count > 0) {
			int rowIndex = this->dgvEntidad->SelectedRows[0]->Index;

			if (this->dgvEntidad->Rows[rowIndex]->Cells[0]->Value != nullptr &&
				this->dgvEntidad->Rows[rowIndex]->Cells[0]->Value->ToString() != "") {

				if (tipo == Tipo::PorFactura) {
					FormNewEditFactura^ formEditar = gcnew FormNewEditFactura(gestion->getFacturas()[rowIndex]);
					formEditar->Text = "Factura";
					formEditar->setGestion(gestion);
					if (formEditar->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
						this->FormEntidad_Load(sender, e);
					}
				}
				else {
					FormNewEditEntidad^ formEditar;
					switch (tipo) {
					case PorCliente:
						formEditar = gcnew FormNewEditEntidad(gestion->getClientes()[rowIndex]);
						formEditar->Text = "Cliente";
						break;
					case PorProducto:
						formEditar = gcnew FormNewEditEntidad(gestion->getProductos()[rowIndex]);
						formEditar->Text = "Producto";
						break;
					}
					if (formEditar->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
						this->FormEntidad_Load(sender, e);
					}
				}
			}
		}
	}
	private: System::Void btnEliminar_Click(System::Object^ sender, System::EventArgs^ e) {
		if (this->dgvEntidad->SelectedRows->Count > 0) {
			int rowIndex = this->dgvEntidad->SelectedRows[0]->Index;

			if (this->dgvEntidad->Rows[rowIndex]->Cells[0]->Value != nullptr &&
				this->dgvEntidad->Rows[rowIndex]->Cells[0]->Value->ToString() != "") {

				System::Windows::Forms::DialogResult result =
					MessageBox::Show("¿Estás seguro de que deseas eliminar este registro?",
						"Confirmación de eliminación",
						MessageBoxButtons::YesNo, MessageBoxIcon::Warning);

				if (result == System::Windows::Forms::DialogResult::Yes) {
					switch (this->tipo) {
					case PorCliente: {
						Cliente* clienteSeleccionado = gestion->getClientes()[rowIndex];
						gestion->eliminar(Tipo::PorCliente, clienteSeleccionado->getCodigo());
						break;
					}
					case PorProducto: {
						Producto* productoSeleccionado = gestion->getProductos()[rowIndex];
						gestion->eliminar(Tipo::PorProducto, productoSeleccionado->getCodigo());
						break;
					}
					case PorFactura: {
						Factura* facturaSeleccionado = gestion->getFacturas()[rowIndex];
						gestion->eliminar(Tipo::PorFactura, facturaSeleccionado->getCodigo());
						break;
					}
					}
					this->FormEntidad_Load(sender, e);
				}
			}
		}
	}
	};
}