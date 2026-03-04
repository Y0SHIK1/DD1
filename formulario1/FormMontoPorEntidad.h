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
	/// Resumen de FormMontoPorEntidad
	/// </summary>
	public ref class FormMontoPorEntidad : public System::Windows::Forms::Form
	{
	public:
		FormMontoPorEntidad(Tipo tipo)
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
		~FormMontoPorEntidad()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ dgvProductos;
	protected:

	private:
		/// <summary>
		/// Variable del diseñador necesaria.
		/// </summary>
		System::ComponentModel::Container^ components;
		Gestion* gestion;
		Tipo tipo;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Método necesario para admitir el Diseñador. No se puede modificar
		/// el contenido de este método con el editor de código.
		/// </summary>
		void InitializeComponent(void)
		{
			this->dgvProductos = (gcnew System::Windows::Forms::DataGridView());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvProductos))->BeginInit();
			this->SuspendLayout();
			// 
			// dgvProductos
			// 
			this->dgvProductos->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvProductos->Location = System::Drawing::Point(16, 28);
			this->dgvProductos->Name = L"dgvProductos";
			this->dgvProductos->ReadOnly = true;
			this->dgvProductos->RowHeadersWidth = 51;
			this->dgvProductos->RowTemplate->Height = 24;
			this->dgvProductos->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvProductos->Size = System::Drawing::Size(788, 242);
			this->dgvProductos->TabIndex = 0;
			// 
			// FormMontoPorEntidad
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(821, 294);
			this->Controls->Add(this->dgvProductos);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormMontoPorEntidad";
			this->Text = L"FormMontoPorEntidad";
			this->Load += gcnew System::EventHandler(this, &FormMontoPorEntidad::FormMontoPorEntidad_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvProductos))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void FormMontoPorEntidad_Load(System::Object^ sender, System::EventArgs^ e) {
		this->dgvProductos->DataSource = gestion->reporteMonto(tipo);
	}
	};
}
