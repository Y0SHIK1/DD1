#pragma once
#include "gestion.h"

namespace formulario3 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Globalization;

	public ref class FormMontoPorEntidad : public System::Windows::Forms::Form
	{
	public:
		FormMontoPorEntidad(Tipo tipo)
		{
			InitializeComponent();
			this->tipo = tipo;
			ConfigurarTitulo();
		}

		void setGestion(Gestion* gestion) {
			this->gestion = gestion;
		}

	protected:
		~FormMontoPorEntidad()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::DataGridView^ dgvReporte;
		System::Windows::Forms::Label^ lblTotalGeneral;
		System::ComponentModel::Container^ components;

		Gestion* gestion;
		Tipo tipo;

		void ConfigurarTitulo() {
			switch (tipo) {
			case Tipo::PorCliente:
				this->Text = "Monto Vendido por Cliente";
				break;
			case Tipo::PorProducto:
				this->Text = "Monto Vendido por Producto";
				break;
			}
		}

		void CargarReporte() {
			try {
				DataTable^ dt = gestion->reporteMonto(tipo);
				dgvReporte->DataSource = dt;

				// Calcular total general
				double totalGeneral = 0.0;

				if (dt != nullptr && dt->Rows->Count > 0) {
					if (tipo == Tipo::PorCliente) {
						for (int i = 0; i < dt->Rows->Count; i++) {
							DataRow^ row = dt->Rows[i];
							Object^ montoObj = row->default["monto"];
							if (montoObj != nullptr && montoObj != DBNull::Value) {
								String^ montoStr = montoObj->ToString();
								// Quitar el símbolo de moneda y convertir
								double monto = Double::Parse(montoStr->Replace("S/ ", ""), NumberStyles::Currency);
								totalGeneral += monto;
							}
						}
						lblTotalGeneral->Text = "Total General: " + totalGeneral.ToString("C");
					}
					else { // PorProducto
						for (int i = 0; i < dt->Rows->Count; i++) {
							DataRow^ row = dt->Rows[i];
							Object^ totalObj = row->default["total"];
							if (totalObj != nullptr && totalObj != DBNull::Value) {
								String^ totalStr = totalObj->ToString();
								// Quitar el símbolo de moneda y convertir
								double total = Double::Parse(totalStr->Replace("S/ ", ""), NumberStyles::Currency);
								totalGeneral += total;
							}
						}
						lblTotalGeneral->Text = "Total General: " + totalGeneral.ToString("C");
					}
				}

				// Configurar formato de columnas
				ConfigurarColumnas();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error al cargar el reporte: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void ConfigurarColumnas() {
			if (dgvReporte->Columns->Count > 0) {
				if (tipo == Tipo::PorCliente) {
					if (dgvReporte->Columns["codigo"] != nullptr)
						dgvReporte->Columns["codigo"]->HeaderText = "Código";
					if (dgvReporte->Columns["nombre"] != nullptr)
						dgvReporte->Columns["nombre"]->HeaderText = "Cliente";
					if (dgvReporte->Columns["monto"] != nullptr) {
						dgvReporte->Columns["monto"]->HeaderText = "Monto";
						dgvReporte->Columns["monto"]->DefaultCellStyle->Format = "C2";
						dgvReporte->Columns["monto"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
					}
					if (dgvReporte->Columns["cantidad_facturas"] != nullptr) {
						dgvReporte->Columns["cantidad_facturas"]->HeaderText = "N° Facturas";
						dgvReporte->Columns["cantidad_facturas"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
					}
				}
				else { // PorProducto
					if (dgvReporte->Columns["codigo"] != nullptr)
						dgvReporte->Columns["codigo"]->HeaderText = "Código";
					if (dgvReporte->Columns["nombre"] != nullptr)
						dgvReporte->Columns["nombre"]->HeaderText = "Producto";
					if (dgvReporte->Columns["cantidad"] != nullptr) {
						dgvReporte->Columns["cantidad"]->HeaderText = "Cantidad";
						dgvReporte->Columns["cantidad"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
					}
					if (dgvReporte->Columns["precio_unitario"] != nullptr) {
						dgvReporte->Columns["precio_unitario"]->HeaderText = "P. Unitario";
						dgvReporte->Columns["precio_unitario"]->DefaultCellStyle->Format = "C2";
						dgvReporte->Columns["precio_unitario"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
					}
					if (dgvReporte->Columns["total"] != nullptr) {
						dgvReporte->Columns["total"]->HeaderText = "Total Vendido";
						dgvReporte->Columns["total"]->DefaultCellStyle->Format = "C2";
						dgvReporte->Columns["total"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
					}
					if (dgvReporte->Columns["veces_vendido"] != nullptr) {
						dgvReporte->Columns["veces_vendido"]->HeaderText = "Veces Vendido";
						dgvReporte->Columns["veces_vendido"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
					}
				}
			}
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->dgvReporte = (gcnew System::Windows::Forms::DataGridView());
			this->lblTotalGeneral = (gcnew System::Windows::Forms::Label());

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvReporte))->BeginInit();
			this->SuspendLayout();

			// dgvReporte
			this->dgvReporte->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvReporte->Location = System::Drawing::Point(20, 20);
			this->dgvReporte->Name = L"dgvReporte";
			this->dgvReporte->ReadOnly = true;
			this->dgvReporte->RowHeadersWidth = 51;
			this->dgvReporte->RowTemplate->Height = 24;
			this->dgvReporte->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvReporte->Size = System::Drawing::Size(760, 380);
			this->dgvReporte->TabIndex = 0;
			this->dgvReporte->AllowUserToAddRows = false;
			this->dgvReporte->AllowUserToDeleteRows = false;

			// lblTotalGeneral - CORREGIDO: Usando System::Drawing::Font explícitamente
			this->lblTotalGeneral->AutoSize = true;
			this->lblTotalGeneral->Font = gcnew System::Drawing::Font("Arial", 12, System::Drawing::FontStyle::Bold);
			this->lblTotalGeneral->Location = System::Drawing::Point(20, 420);
			this->lblTotalGeneral->Name = L"lblTotalGeneral";
			this->lblTotalGeneral->Size = System::Drawing::Size(120, 20);
			this->lblTotalGeneral->TabIndex = 1;
			this->lblTotalGeneral->Text = "Total General: S/ 0.00";
			this->lblTotalGeneral->ForeColor = System::Drawing::Color::Blue;

			// FormMontoPorEntidad
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(800, 460);
			this->Controls->Add(this->lblTotalGeneral);
			this->Controls->Add(this->dgvReporte);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormMontoPorEntidad";
			this->StartPosition = FormStartPosition::CenterParent;
			this->Load += gcnew System::EventHandler(this, &FormMontoPorEntidad::FormMontoPorEntidad_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvReporte))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		System::Void FormMontoPorEntidad_Load(System::Object^ sender, System::EventArgs^ e) {
			CargarReporte();
		}
	};
}