#pragma once
#include "gestion.h"

namespace formulario3 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Runtime::InteropServices;

	public ref class FormNewEditEntidad : public System::Windows::Forms::Form
	{
	public:
		// Constructor para nuevo cliente
		FormNewEditEntidad(Tipo tipo)
		{
			InitializeComponent();
			clienteEditado = nullptr;
			productoEditado = nullptr;
			this->tipo = tipo;
			this->esNuevo = true;
			ConfigurarFormulario();
		}

		// Constructor para editar cliente existente
		FormNewEditEntidad(Cliente* cliente) {
			InitializeComponent();
			clienteEditado = cliente;
			productoEditado = nullptr;
			this->tipo = Tipo::PorCliente;
			this->esNuevo = false;
			ConfigurarFormulario();
			CargarDatosCliente();
		}

		// Constructor para editar producto existente
		FormNewEditEntidad(Producto* producto) {
			InitializeComponent();
			productoEditado = producto;
			clienteEditado = nullptr;
			this->tipo = Tipo::PorProducto;
			this->esNuevo = false;
			ConfigurarFormulario();
			CargarDatosProducto();
		}

		Cliente* getNuevoCliente() {
			return new Cliente(
				Convert::ToInt32(txtCodigo->Text),
				StringToStdString(txtNombre->Text)
			);
		}

		Producto* getNuevoProducto() {
			return new Producto(
				Convert::ToInt32(txtCodigo->Text),
				StringToStdString(txtNombre->Text),
				Convert::ToDouble(txtCosto->Text),
				Convert::ToDouble(txtMargen->Text) / 100.0
			);
		}

	protected:
		~FormNewEditEntidad()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		TextBox^ txtCodigo;
		TextBox^ txtNombre;
		TextBox^ txtCosto;
		TextBox^ txtMargen;
		Label^ lblCosto;
		Label^ lblMargen;
		Button^ btnGuardar;
		Button^ btnCancelar;
		System::ComponentModel::Container^ components;

		Cliente* clienteEditado;
		Producto* productoEditado;
		Tipo tipo;
		bool esNuevo;

		// Función auxiliar para convertir String^ a std::string SIN marshal
		std::string StringToStdString(String^ str) {
			if (str == nullptr) return "";

			// Convertir String^ a const char* usando Marshal
			IntPtr p = Marshal::StringToHGlobalAnsi(str);
			std::string result = static_cast<const char*>(p.ToPointer());
			Marshal::FreeHGlobal(p);

			return result;
		}

		void ConfigurarFormulario() {
			if (tipo == Tipo::PorProducto) {
				this->Text = esNuevo ? "Nuevo Producto" : "Editar Producto";
				lblCosto->Visible = true;
				txtCosto->Visible = true;
				lblMargen->Visible = true;
				txtMargen->Visible = true;
				this->ClientSize = System::Drawing::Size(400, 280);
			}
			else {
				this->Text = esNuevo ? "Nuevo Cliente" : "Editar Cliente";
				lblCosto->Visible = false;
				txtCosto->Visible = false;
				lblMargen->Visible = false;
				txtMargen->Visible = false;
				this->ClientSize = System::Drawing::Size(400, 200);
			}
		}

		void CargarDatosCliente() {
			if (clienteEditado != nullptr) {
				txtCodigo->Text = clienteEditado->getCodigo().ToString();
				txtNombre->Text = gcnew String(clienteEditado->getNombre().c_str());
				txtCodigo->ReadOnly = true;
			}
		}

		void CargarDatosProducto() {
			if (productoEditado != nullptr) {
				txtCodigo->Text = productoEditado->getCodigo().ToString();
				txtNombre->Text = gcnew String(productoEditado->getNombre().c_str());
				txtCosto->Text = productoEditado->getCosto().ToString("F2");
				txtMargen->Text = (productoEditado->getMargen() * 100).ToString("F0");
				txtCodigo->ReadOnly = true;
			}
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->txtCodigo = (gcnew System::Windows::Forms::TextBox());
			this->txtNombre = (gcnew System::Windows::Forms::TextBox());
			this->txtCosto = (gcnew System::Windows::Forms::TextBox());
			this->txtMargen = (gcnew System::Windows::Forms::TextBox());
			this->btnGuardar = (gcnew System::Windows::Forms::Button());
			this->btnCancelar = (gcnew System::Windows::Forms::Button());

			Label^ lblCodigo = gcnew Label();
			Label^ lblNombre = gcnew Label();
			lblCosto = gcnew Label();
			lblMargen = gcnew Label();

			this->SuspendLayout();

			// lblCodigo
			lblCodigo->AutoSize = true;
			lblCodigo->Location = System::Drawing::Point(30, 30);
			lblCodigo->Name = L"lblCodigo";
			lblCodigo->Size = System::Drawing::Size(50, 17);
			lblCodigo->TabIndex = 0;
			lblCodigo->Text = L"Código:";

			// txtCodigo
			this->txtCodigo->Location = System::Drawing::Point(120, 27);
			this->txtCodigo->Name = L"txtCodigo";
			this->txtCodigo->Size = System::Drawing::Size(150, 22);
			this->txtCodigo->TabIndex = 1;

			// lblNombre
			lblNombre->AutoSize = true;
			lblNombre->Location = System::Drawing::Point(30, 70);
			lblNombre->Name = L"lblNombre";
			lblNombre->Size = System::Drawing::Size(58, 17);
			lblNombre->TabIndex = 2;
			lblNombre->Text = L"Nombre:";

			// txtNombre
			this->txtNombre->Location = System::Drawing::Point(120, 67);
			this->txtNombre->Name = L"txtNombre";
			this->txtNombre->Size = System::Drawing::Size(250, 22);
			this->txtNombre->TabIndex = 3;

			// lblCosto
			lblCosto->AutoSize = true;
			lblCosto->Location = System::Drawing::Point(30, 110);
			lblCosto->Name = L"lblCosto";
			lblCosto->Size = System::Drawing::Size(44, 17);
			lblCosto->TabIndex = 4;
			lblCosto->Text = L"Costo:";
			lblCosto->Visible = false;

			// txtCosto
			this->txtCosto->Location = System::Drawing::Point(120, 107);
			this->txtCosto->Name = L"txtCosto";
			this->txtCosto->Size = System::Drawing::Size(150, 22);
			this->txtCosto->TabIndex = 5;
			this->txtCosto->Visible = false;

			// lblMargen
			lblMargen->AutoSize = true;
			lblMargen->Location = System::Drawing::Point(30, 150);
			lblMargen->Name = L"lblMargen";
			lblMargen->Size = System::Drawing::Size(57, 17);
			lblMargen->TabIndex = 6;
			lblMargen->Text = L"Margen %:";
			lblMargen->Visible = false;

			// txtMargen
			this->txtMargen->Location = System::Drawing::Point(120, 147);
			this->txtMargen->Name = L"txtMargen";
			this->txtMargen->Size = System::Drawing::Size(150, 22);
			this->txtMargen->TabIndex = 7;
			this->txtMargen->Visible = false;

			// btnGuardar
			this->btnGuardar->Location = System::Drawing::Point(120, 200);
			this->btnGuardar->Name = L"btnGuardar";
			this->btnGuardar->Size = System::Drawing::Size(100, 35);
			this->btnGuardar->TabIndex = 8;
			this->btnGuardar->Text = L"Guardar";
			this->btnGuardar->UseVisualStyleBackColor = true;
			this->btnGuardar->Click += gcnew System::EventHandler(this, &FormNewEditEntidad::btnGuardar_Click);

			// btnCancelar
			this->btnCancelar->Location = System::Drawing::Point(240, 200);
			this->btnCancelar->Name = L"btnCancelar";
			this->btnCancelar->Size = System::Drawing::Size(100, 35);
			this->btnCancelar->TabIndex = 9;
			this->btnCancelar->Text = L"Cancelar";
			this->btnCancelar->UseVisualStyleBackColor = true;
			this->btnCancelar->Click += gcnew System::EventHandler(this, &FormNewEditEntidad::btnCancelar_Click);

			// FormNewEditEntidad
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(400, 260);
			this->Controls->Add(this->btnCancelar);
			this->Controls->Add(this->btnGuardar);
			this->Controls->Add(this->txtMargen);
			this->Controls->Add(lblMargen);
			this->Controls->Add(this->txtCosto);
			this->Controls->Add(lblCosto);
			this->Controls->Add(this->txtNombre);
			this->Controls->Add(lblNombre);
			this->Controls->Add(this->txtCodigo);
			this->Controls->Add(lblCodigo);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormNewEditEntidad";
			this->StartPosition = FormStartPosition::CenterParent;
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		void btnGuardar_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!ValidarCampos()) return;

			try {
				switch (tipo) {
				case Tipo::PorCliente:
					if (clienteEditado != nullptr) {
						clienteEditado->setNombre(StringToStdString(txtNombre->Text));
					}
					break;

				case Tipo::PorProducto:
					if (productoEditado != nullptr) {
						productoEditado->setNombre(StringToStdString(txtNombre->Text));
						productoEditado->setCosto(Convert::ToDouble(txtCosto->Text));
						productoEditado->setMargen(Convert::ToDouble(txtMargen->Text) / 100.0);
					}
					break;
				}

				this->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error al guardar: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void btnCancelar_Click(System::Object^ sender, System::EventArgs^ e) {
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Close();
		}

		bool ValidarCampos() {
			if (String::IsNullOrWhiteSpace(txtCodigo->Text)) {
				MessageBox::Show("El código es obligatorio.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtCodigo->Focus();
				return false;
			}

			if (String::IsNullOrWhiteSpace(txtNombre->Text)) {
				MessageBox::Show("El nombre es obligatorio.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtNombre->Focus();
				return false;
			}

			int codigo;
			if (!Int32::TryParse(txtCodigo->Text, codigo) || codigo <= 0) {
				MessageBox::Show("El código debe ser un número entero positivo.", "Validación",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtCodigo->Focus();
				return false;
			}

			if (tipo == Tipo::PorProducto) {
				if (String::IsNullOrWhiteSpace(txtCosto->Text)) {
					MessageBox::Show("El costo es obligatorio.", "Validación",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
					txtCosto->Focus();
					return false;
				}

				if (String::IsNullOrWhiteSpace(txtMargen->Text)) {
					MessageBox::Show("El margen es obligatorio.", "Validación",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
					txtMargen->Focus();
					return false;
				}

				double costo, margen;
				if (!Double::TryParse(txtCosto->Text, costo) || costo <= 0) {
					MessageBox::Show("El costo debe ser un número válido mayor a cero.", "Validación",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
					txtCosto->Focus();
					return false;
				}

				if (!Double::TryParse(txtMargen->Text, margen) || margen < 0) {
					MessageBox::Show("El margen debe ser un número válido.", "Validación",
						MessageBoxButtons::OK, MessageBoxIcon::Warning);
					txtMargen->Focus();
					return false;
				}
			}

			return true;
		}
	};
}