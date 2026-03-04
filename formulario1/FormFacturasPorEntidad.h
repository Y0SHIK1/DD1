#pragma once
#include "gestion.h"

namespace formulario1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Resumen de FormFacturasPorCliente
	/// </summary>
	public ref class FormFacturasPorEntidad : public System::Windows::Forms::Form
	{
	public:
		FormFacturasPorEntidad(Tipo tipo)
		{
			InitializeComponent();
			this->tipo = tipo;
			//
			//TODO: agregar código de constructor aquí
			//
		}

		void setGestion(Gestion* gestion) {
			this->gestion = gestion;
		}

	protected:
		/// <summary>
		/// Limpiar los recursos que se estén usando.
		/// </summary>
		~FormFacturasPorEntidad()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ dgvFacturas;
	protected:

	protected:



	private:
		/// <summary>
		/// Variable del diseñador necesaria.
		/// </summary>
		System::ComponentModel::Container^ components;
	private: System::Windows::Forms::DataGridView^ dgvEntidad;
		   Gestion* gestion;
		   Tipo tipo;

#pragma region Windows Form Designer generated code
		   /// <summary>
		   /// Método necesario para admitir el Diseñador. No se puede modificar
		   /// el contenido de este método con el editor de código.
		   /// </summary>
		   void InitializeComponent(void)
		   {
			   this->dgvFacturas = (gcnew System::Windows::Forms::DataGridView());
			   this->dgvEntidad = (gcnew System::Windows::Forms::DataGridView());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFacturas))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEntidad))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // dgvFacturas
			   // 
			   this->dgvFacturas->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvFacturas->Location = System::Drawing::Point(26, 248);
			   this->dgvFacturas->Name = L"dgvFacturas";
			   this->dgvFacturas->ReadOnly = true;
			   this->dgvFacturas->RowHeadersWidth = 51;
			   this->dgvFacturas->RowTemplate->Height = 24;
			   this->dgvFacturas->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvFacturas->Size = System::Drawing::Size(758, 202);
			   this->dgvFacturas->TabIndex = 0;
			   // 
			   // dgvEntidad
			   // 
			   this->dgvEntidad->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvEntidad->Location = System::Drawing::Point(26, 21);
			   this->dgvEntidad->Name = L"dgvEntidad";
			   this->dgvEntidad->ReadOnly = true;
			   this->dgvEntidad->RowHeadersWidth = 51;
			   this->dgvEntidad->RowTemplate->Height = 24;
			   this->dgvEntidad->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvEntidad->Size = System::Drawing::Size(758, 197);
			   this->dgvEntidad->TabIndex = 3;
			   this->dgvEntidad->SelectionChanged += gcnew System::EventHandler(this, &FormFacturasPorEntidad::dgvEntidad_SelectionChanged);
			   // 
			   // FormFacturasPorEntidad
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(810, 483);
			   this->Controls->Add(this->dgvEntidad);
			   this->Controls->Add(this->dgvFacturas);
			   this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			   this->MaximizeBox = false;
			   this->MinimizeBox = false;
			   this->Name = L"FormFacturasPorEntidad";
			   this->Text = L"FormFacturasPorEntidad";
			   this->Load += gcnew System::EventHandler(this, &FormFacturasPorEntidad::FormFacturasPorEntidad_Load);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFacturas))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEntidad))->EndInit();
			   this->ResumeLayout(false);

		   }
#pragma endregion
	private: System::Void FormFacturasPorEntidad_Load(System::Object^ sender, System::EventArgs^ e) {
		switch (this->tipo) {
		case PorCliente:
			this->dgvEntidad->DataSource = gestion->listar(Tipo::PorCliente);
			break;
		case PorProducto:
			this->dgvEntidad->DataSource = gestion->listar(Tipo::PorProducto);
			break;
		}
	}
	private: System::Void dgvEntidad_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
		if (this->dgvEntidad->SelectedRows->Count > 0 && this->dgvEntidad->RowCount > 1) {
			int rowIndex = this->dgvEntidad->SelectedRows[0]->Index;
			switch (this->tipo) {
			case PorCliente: {
				Cliente* clienteSeleccionado = gestion->getClientes()[rowIndex];
				this->dgvFacturas->DataSource = gestion->reporteFacturas(clienteSeleccionado->getCodigo(), tipo);
				break;
			}
			case PorProducto: {
				Producto* productoSeleccionado = gestion->getProductos()[rowIndex];
				this->dgvFacturas->DataSource = gestion->reporteFacturas(productoSeleccionado->getCodigo(), tipo);
				break;
			}
			}
		}
	}
	};
}
