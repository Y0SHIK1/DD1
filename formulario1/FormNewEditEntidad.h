#pragma once
#include <msclr\marshal.h>
#include <msclr\marshal_cppstd.h>
#include "cliente.h"
#include "producto.h"
#include "gestion.h"

namespace formulario1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de FormNewEditEntidad
	/// </summary>
	public ref class FormNewEditEntidad : public System::Windows::Forms::Form
	{
	public:
		// Constructor para crear un nuevo cliente
		FormNewEditEntidad(Tipo tipo)
		{
			InitializeComponent();
			clienteEditado = nullptr;
			productoEditado = nullptr;
			this->tipo = tipo;
			if (tipo == Tipo::PorProducto)
				CrearControlesProducto();
		}

		FormNewEditEntidad(Cliente* cliente) {
			InitializeComponent();
			clienteEditado = cliente;
			this->txtCodigo->Text = cliente->getCodigo().ToString();
			this->txtNombre->Text = msclr::interop::marshal_as<System::String^>(cliente->getNombre());
		}

		FormNewEditEntidad(Producto* producto) {
			InitializeComponent();
			productoEditado = producto;
			this->txtCodigo->Text = producto->getCodigo().ToString();
			this->txtNombre->Text = msclr::interop::marshal_as<System::String^>(producto->getNombre());
			CrearControlesProducto();
			this->txtCosto->Text = producto->getCosto().ToString();
			this->txtMargen->Text = producto->getMargen().ToString();
		}

		Cliente* getNuevoCliente() {
			std::string nombre = msclr::interop::marshal_as<std::string>(txtNombre->Text);
			return new Cliente(Convert::ToInt32(txtCodigo->Text), nombre);
		}

		Producto* getNuevoProducto() {
			return new Producto(
				Convert::ToInt32(txtCodigo->Text),
				msclr::interop::marshal_as<std::string>(txtNombre->Text),
				Convert::ToDouble(txtCosto->Text),
				Convert::ToDouble(txtMargen->Text)
			);
		}

	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~FormNewEditEntidad()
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
		TextBox^ txtCodigo;
		TextBox^ txtNombre;
		TextBox^ txtCosto;
		TextBox^ txtMargen;
		Button^ btnGuardar;
		Button^ btnSalir;

		Cliente* clienteEditado;
		Producto* productoEditado;
		Tipo tipo;

		void CrearControlesProducto() {
			this->txtCosto = (gcnew System::Windows::Forms::TextBox());
			this->txtCosto->Location = System::Drawing::Point(82, 100);
			this->txtCosto->Size = System::Drawing::Size(100, 22);
			this->txtCosto->TabIndex = 2;
			this->txtCosto->Visible = true;
			this->Controls->Add(this->txtCosto);

			this->txtMargen = (gcnew System::Windows::Forms::TextBox());
			this->txtMargen->Location = System::Drawing::Point(82, 150);
			this->txtMargen->Size = System::Drawing::Size(100, 22);
			this->txtMargen->TabIndex = 3;
			this->txtMargen->Visible = true;
			this->Controls->Add(this->txtMargen);

			this->btnGuardar->Location = System::Drawing::Point(43, 200);
			this->btnSalir->Location = System::Drawing::Point(161, 200);
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
		}

		void btnGuardar_Click(System::Object^ sender, System::EventArgs^ e) {
			switch (tipo) {
			case PorCliente:
				if (clienteEditado != nullptr) {
					clienteEditado->setCodigo(Convert::ToInt32(txtCodigo->Text));
					clienteEditado->setNombre(msclr::interop::marshal_as<std::string>(txtNombre->Text));
				}
				else
					Cliente* nuevoCliente = getNuevoCliente();
				break;
			case PorProducto:
				if (productoEditado != nullptr) {
					productoEditado->setCodigo(Convert::ToInt32(txtCodigo->Text));
					productoEditado->setNombre(msclr::interop::marshal_as<std::string>(txtNombre->Text));
					productoEditado->setCosto(Convert::ToDouble(txtCosto->Text)); // Guardar costo
					productoEditado->setMargen(Convert::ToDouble(txtMargen->Text)); // Guardar margen
				}
				else
					Producto* nuevoproducto = getNuevoProducto();
				break;
			}
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->Close();
		}

		void btnSalir_Click(System::Object^ sender, System::EventArgs^ e) {
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Close();
		}

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Método necesario para admitir el Diseñador. No se puede modificar
		/// el contenido de este método con el editor de código.
		/// </summary>
		void InitializeComponent(void)
		{
			this->txtCodigo = (gcnew System::Windows::Forms::TextBox());
			this->txtNombre = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardar = (gcnew System::Windows::Forms::Button());
			this->btnSalir = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// txtCodigo
			// 
			this->txtCodigo->Location = System::Drawing::Point(82, 0);
			this->txtCodigo->Name = L"txtCodigo";
			this->txtCodigo->Size = System::Drawing::Size(100, 22);
			this->txtCodigo->TabIndex = 0;
			// 
			// txtNombre
			// 
			this->txtNombre->Location = System::Drawing::Point(82, 50);
			this->txtNombre->Name = L"txtNombre";
			this->txtNombre->Size = System::Drawing::Size(100, 22);
			this->txtNombre->TabIndex = 1;
			// 
			// btnGuardar
			// 
			this->btnGuardar->Location = System::Drawing::Point(43, 100);
			this->btnGuardar->Name = L"btnGuardar";
			this->btnGuardar->Size = System::Drawing::Size(88, 39);
			this->btnGuardar->TabIndex = 2;
			this->btnGuardar->Text = L"Guardar";
			this->btnGuardar->UseVisualStyleBackColor = true;
			this->btnGuardar->Click += gcnew System::EventHandler(this, &FormNewEditEntidad::btnGuardar_Click);
			// 
			// btnSalir
			// 
			this->btnSalir->Location = System::Drawing::Point(157, 100);
			this->btnSalir->Name = L"btnSalir";
			this->btnSalir->Size = System::Drawing::Size(79, 39);
			this->btnSalir->TabIndex = 3;
			this->btnSalir->Text = L"Salir";
			this->btnSalir->UseVisualStyleBackColor = true;
			this->btnSalir->Click += gcnew System::EventHandler(this, &FormNewEditEntidad::btnSalir_Click);
			// 
			// FormNewEditEntidad
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(309, 259);
			this->Controls->Add(this->btnSalir);
			this->Controls->Add(this->btnGuardar);
			this->Controls->Add(this->txtNombre);
			this->Controls->Add(this->txtCodigo);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormNewEditEntidad";
			this->Text = L"FormNewEditEntidad";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	};
}