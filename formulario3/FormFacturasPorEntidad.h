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

	public ref class FormFacturasPorEntidad : public System::Windows::Forms::Form
	{
	public:
		FormFacturasPorEntidad(Tipo tipo)
		{
			InitializeComponent();
			this->tipo = tipo;
			ConfigurarTitulo();
		}

		void setGestion(Gestion* gestion) {
			this->gestion = gestion;
		}

	protected:
		~FormFacturasPorEntidad()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		System::Windows::Forms::DataGridView^ dgvEntidad;
		System::Windows::Forms::DataGridView^ dgvFacturas;
		System::Windows::Forms::Label^ lblTotal;
		System::ComponentModel::Container^ components;

		Gestion* gestion;
		Tipo tipo;

		void ConfigurarTitulo() {
			switch (tipo) {
			case Tipo::PorCliente:
				this->Text = "Facturas por Cliente";
				break;
			case Tipo::PorProducto:
				this->Text = "Facturas por Producto";
				break;
			}
		}

		void CargarEntidades() {
			try {
				DataTable^ dt = gestion->listar(tipo);
				dgvEntidad->DataSource = dt;

				// Configurar columnas según el tipo
				if (tipo == Tipo::PorCliente) {
					if (dgvEntidad->Columns["codigo"] != nullptr) {
						dgvEntidad->Columns["codigo"]->HeaderText = "Código";
						dgvEntidad->Columns["codigo"]->Width = 80;
					}
					if (dgvEntidad->Columns["nombre"] != nullptr) {
						dgvEntidad->Columns["nombre"]->HeaderText = "Cliente";
						dgvEntidad->Columns["nombre"]->Width = 200;
					}
					if (dgvEntidad->Columns["nombre_completo"] != nullptr)
						dgvEntidad->Columns["nombre_completo"]->Visible = false;
				}
				else { // PorProducto
					if (dgvEntidad->Columns["codigo"] != nullptr) {
						dgvEntidad->Columns["codigo"]->HeaderText = "Código";
						dgvEntidad->Columns["codigo"]->Width = 80;
					}
					if (dgvEntidad->Columns["nombre"] != nullptr) {
						dgvEntidad->Columns["nombre"]->HeaderText = "Producto";
						dgvEntidad->Columns["nombre"]->Width = 150;
					}
					if (dgvEntidad->Columns["costo"] != nullptr) {
						dgvEntidad->Columns["costo"]->HeaderText = "Costo";
						dgvEntidad->Columns["costo"]->Width = 90;
						dgvEntidad->Columns["costo"]->DefaultCellStyle->Format = "C2";
						dgvEntidad->Columns["costo"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
					}
					if (dgvEntidad->Columns["margen"] != nullptr) {
						dgvEntidad->Columns["margen"]->HeaderText = "Margen";
						dgvEntidad->Columns["margen"]->Width = 80;
						dgvEntidad->Columns["margen"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
					}
					if (dgvEntidad->Columns["precio"] != nullptr) {
						dgvEntidad->Columns["precio"]->HeaderText = "Precio";
						dgvEntidad->Columns["precio"]->Width = 90;
						dgvEntidad->Columns["precio"]->DefaultCellStyle->Format = "C2";
						dgvEntidad->Columns["precio"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
					}
					if (dgvEntidad->Columns["nombre_completo"] != nullptr)
						dgvEntidad->Columns["nombre_completo"]->Visible = false;
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error al cargar entidades: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void CargarFacturas(int codigo) {
			try {
				DataTable^ dt = gestion->reporteFacturas(codigo, tipo);
				dgvFacturas->DataSource = dt;

				// Configurar columnas del detalle
				if (dt != nullptr && dt->Columns->Count > 0) {
					if (tipo == Tipo::PorCliente) {
						if (dgvFacturas->Columns["factura"] != nullptr) {
							dgvFacturas->Columns["factura"]->HeaderText = "Factura N°";
							dgvFacturas->Columns["factura"]->Width = 100;
						}
						if (dgvFacturas->Columns["fecha"] != nullptr) {
							dgvFacturas->Columns["fecha"]->HeaderText = "Fecha";
							dgvFacturas->Columns["fecha"]->Width = 100;
						}
						if (dgvFacturas->Columns["precio"] != nullptr) {
							dgvFacturas->Columns["precio"]->HeaderText = "P. Venta";
							dgvFacturas->Columns["precio"]->Width = 100;
							dgvFacturas->Columns["precio"]->DefaultCellStyle->Format = "C2";
							dgvFacturas->Columns["precio"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
						}
						if (dgvFacturas->Columns["impuesto"] != nullptr) {
							dgvFacturas->Columns["impuesto"]->HeaderText = "IGV";
							dgvFacturas->Columns["impuesto"]->Width = 100;
							dgvFacturas->Columns["impuesto"]->DefaultCellStyle->Format = "C2";
							dgvFacturas->Columns["impuesto"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
						}
						if (dgvFacturas->Columns["total"] != nullptr) {
							dgvFacturas->Columns["total"]->HeaderText = "Total";
							dgvFacturas->Columns["total"]->Width = 110;
							dgvFacturas->Columns["total"]->DefaultCellStyle->Format = "C2";
							dgvFacturas->Columns["total"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
							dgvFacturas->Columns["total"]->DefaultCellStyle->Font = gcnew System::Drawing::Font("Arial", 8, System::Drawing::FontStyle::Bold);
						}
					}
					else { // PorProducto
						if (dgvFacturas->Columns["factura"] != nullptr) {
							dgvFacturas->Columns["factura"]->HeaderText = "Factura N°";
							dgvFacturas->Columns["factura"]->Width = 100;
						}
						if (dgvFacturas->Columns["cliente"] != nullptr) {
							dgvFacturas->Columns["cliente"]->HeaderText = "Cliente";
							dgvFacturas->Columns["cliente"]->Width = 150;
						}
						if (dgvFacturas->Columns["cantidad"] != nullptr) {
							dgvFacturas->Columns["cantidad"]->HeaderText = "Cantidad";
							dgvFacturas->Columns["cantidad"]->Width = 80;
							dgvFacturas->Columns["cantidad"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
						}
						if (dgvFacturas->Columns["precio_unitario"] != nullptr) {
							dgvFacturas->Columns["precio_unitario"]->HeaderText = "P. Unit.";
							dgvFacturas->Columns["precio_unitario"]->Width = 90;
							dgvFacturas->Columns["precio_unitario"]->DefaultCellStyle->Format = "C2";
							dgvFacturas->Columns["precio_unitario"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
						}
						if (dgvFacturas->Columns["precio_total"] != nullptr) {
							dgvFacturas->Columns["precio_total"]->HeaderText = "Total";
							dgvFacturas->Columns["precio_total"]->Width = 100;
							dgvFacturas->Columns["precio_total"]->DefaultCellStyle->Format = "C2";
							dgvFacturas->Columns["precio_total"]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;
							dgvFacturas->Columns["precio_total"]->DefaultCellStyle->Font = gcnew System::Drawing::Font("Arial", 8, System::Drawing::FontStyle::Bold);
						}
					}
				}

				// Calcular y mostrar total
				CalcularTotal(dt);
			}
			catch (Exception^ ex) {
				MessageBox::Show("Error al cargar facturas: " + ex->Message, "Error",
					MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}

		void CalcularTotal(DataTable^ dt) {
			double total = 0.0;

			if (dt != nullptr && dt->Rows->Count > 0) {
				for (int i = 0; i < dt->Rows->Count; i++) {
					DataRow^ row = dt->Rows[i];

					if (tipo == Tipo::PorCliente) {
						Object^ totalObj = row->default["total"];
						if (totalObj != nullptr && totalObj != DBNull::Value) {
							String^ totalStr = totalObj->ToString();
							// Quitar el símbolo de moneda y convertir
							double valor = Double::Parse(totalStr->Replace("S/ ", ""), NumberStyles::Currency);
							total += valor;
						}
					}
					else { // PorProducto
						Object^ precioObj = row->default["precio_total"];
						if (precioObj != nullptr && precioObj != DBNull::Value) {
							String^ precioStr = precioObj->ToString();
							// Quitar el símbolo de moneda y convertir
							double valor = Double::Parse(precioStr->Replace("S/ ", ""), NumberStyles::Currency);
							total += valor;
						}
					}
				}
			}

			lblTotal->Text = "Total: " + total.ToString("C");
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->dgvEntidad = (gcnew System::Windows::Forms::DataGridView());
			this->dgvFacturas = (gcnew System::Windows::Forms::DataGridView());
			this->lblTotal = (gcnew System::Windows::Forms::Label());

			Label^ lblSeleccion = gcnew Label();
			Label^ lblDetalle = gcnew Label();

			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEntidad))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFacturas))->BeginInit();
			this->SuspendLayout();

			// lblSeleccion
			lblSeleccion->AutoSize = true;
			lblSeleccion->Font = gcnew System::Drawing::Font("Arial", 10, System::Drawing::FontStyle::Bold);
			lblSeleccion->Location = System::Drawing::Point(20, 10);
			lblSeleccion->Name = L"lblSeleccion";
			lblSeleccion->Size = System::Drawing::Size(140, 18);
			lblSeleccion->TabIndex = 0;
			lblSeleccion->Text = "Seleccione un item:";

			// dgvEntidad
			this->dgvEntidad->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvEntidad->Location = System::Drawing::Point(20, 35);
			this->dgvEntidad->Name = L"dgvEntidad";
			this->dgvEntidad->ReadOnly = true;
			this->dgvEntidad->RowHeadersWidth = 51;
			this->dgvEntidad->RowTemplate->Height = 24;
			this->dgvEntidad->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvEntidad->Size = System::Drawing::Size(760, 180);
			this->dgvEntidad->TabIndex = 1;
			this->dgvEntidad->SelectionChanged += gcnew System::EventHandler(this, &FormFacturasPorEntidad::dgvEntidad_SelectionChanged);

			// lblDetalle
			lblDetalle->AutoSize = true;
			lblDetalle->Font = gcnew System::Drawing::Font("Arial", 10, System::Drawing::FontStyle::Bold);
			lblDetalle->Location = System::Drawing::Point(20, 230);
			lblDetalle->Name = L"lblDetalle";
			lblDetalle->Size = System::Drawing::Size(120, 18);
			lblDetalle->TabIndex = 2;
			lblDetalle->Text = "Facturas:";

			// dgvFacturas
			this->dgvFacturas->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvFacturas->Location = System::Drawing::Point(20, 255);
			this->dgvFacturas->Name = L"dgvFacturas";
			this->dgvFacturas->ReadOnly = true;
			this->dgvFacturas->RowHeadersWidth = 51;
			this->dgvFacturas->RowTemplate->Height = 24;
			this->dgvFacturas->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvFacturas->Size = System::Drawing::Size(760, 180);
			this->dgvFacturas->TabIndex = 3;
			this->dgvFacturas->AllowUserToAddRows = false;
			this->dgvFacturas->AllowUserToDeleteRows = false;

			// lblTotal - CORREGIDO: Usando System::Drawing::Font explícitamente
			this->lblTotal->AutoSize = true;
			this->lblTotal->Font = gcnew System::Drawing::Font("Arial", 11, System::Drawing::FontStyle::Bold);
			this->lblTotal->Location = System::Drawing::Point(20, 450);
			this->lblTotal->Name = L"lblTotal";
			this->lblTotal->Size = System::Drawing::Size(80, 18);
			this->lblTotal->TabIndex = 4;
			this->lblTotal->Text = "Total: S/ 0.00";
			this->lblTotal->ForeColor = System::Drawing::Color::Blue;

			// FormFacturasPorEntidad
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(800, 490);
			this->Controls->Add(this->lblTotal);
			this->Controls->Add(this->dgvFacturas);
			this->Controls->Add(lblDetalle);
			this->Controls->Add(this->dgvEntidad);
			this->Controls->Add(lblSeleccion);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"FormFacturasPorEntidad";
			this->StartPosition = FormStartPosition::CenterParent;
			this->Load += gcnew System::EventHandler(this, &FormFacturasPorEntidad::FormFacturasPorEntidad_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvEntidad))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFacturas))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		System::Void FormFacturasPorEntidad_Load(System::Object^ sender, System::EventArgs^ e) {
			CargarEntidades();
		}

		System::Void dgvEntidad_SelectionChanged(System::Object^ sender, System::EventArgs^ e) {
			if (dgvEntidad->SelectedRows->Count > 0 && dgvEntidad->Rows->Count > 0) {
				int rowIndex = dgvEntidad->SelectedRows[0]->Index;
				if (rowIndex >= 0 && rowIndex < dgvEntidad->Rows->Count) {
					// Obtener el código de la fila seleccionada
					DataGridViewRow^ selectedRow = dgvEntidad->Rows[rowIndex];
					if (selectedRow->Cells["codigo"]->Value != nullptr) {
						int codigo = Convert::ToInt32(selectedRow->Cells["codigo"]->Value);
						CargarFacturas(codigo);
					}
				}
			}
		}
	};
}