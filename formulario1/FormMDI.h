#pragma once
#include "FormEntidad.h"
#include "FormFacturasPorEntidad.h"
#include "FormMontoPorEntidad.h"
#include "gestion.h"

namespace formulario1 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for FormMDI
	/// </summary>
	public ref class FormMDI : public System::Windows::Forms::Form
	{
	public:
		FormMDI(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~FormMDI()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	protected:
	private: System::Windows::Forms::ToolStripMenuItem^ mantenimientosToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ clientesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ productosToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ facturasToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ configuracionToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ inicializarToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ resetearToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ reportesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ facturasPorClienteToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ facturasPorProductoToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ montoVendidoPorProductoToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ montoVendidoPorClienteToolStripMenuItem;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;
		Gestion* gestion = new Gestion();

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->mantenimientosToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->clientesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->productosToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->facturasToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->configuracionToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->inicializarToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->resetearToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->reportesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->facturasPorClienteToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->facturasPorProductoToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->montoVendidoPorProductoToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->montoVendidoPorClienteToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->menuStrip1->SuspendLayout();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->mantenimientosToolStripMenuItem,
					this->configuracionToolStripMenuItem, this->reportesToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(707, 28);
			this->menuStrip1->TabIndex = 1;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// mantenimientosToolStripMenuItem
			// 
			this->mantenimientosToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->clientesToolStripMenuItem,
					this->productosToolStripMenuItem, this->facturasToolStripMenuItem
			});
			this->mantenimientosToolStripMenuItem->Name = L"mantenimientosToolStripMenuItem";
			this->mantenimientosToolStripMenuItem->Size = System::Drawing::Size(130, 24);
			this->mantenimientosToolStripMenuItem->Text = L"Mantenimientos";
			// 
			// clientesToolStripMenuItem
			// 
			this->clientesToolStripMenuItem->Name = L"clientesToolStripMenuItem";
			this->clientesToolStripMenuItem->Size = System::Drawing::Size(158, 26);
			this->clientesToolStripMenuItem->Text = L"Clientes";
			this->clientesToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::clientesToolStripMenuItem_Click);
			// 
			// productosToolStripMenuItem
			// 
			this->productosToolStripMenuItem->Name = L"productosToolStripMenuItem";
			this->productosToolStripMenuItem->Size = System::Drawing::Size(158, 26);
			this->productosToolStripMenuItem->Text = L"Productos";
			this->productosToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::productosToolStripMenuItem_Click);
			// 
			// facturasToolStripMenuItem
			// 
			this->facturasToolStripMenuItem->Name = L"facturasToolStripMenuItem";
			this->facturasToolStripMenuItem->Size = System::Drawing::Size(158, 26);
			this->facturasToolStripMenuItem->Text = L"Facturas";
			this->facturasToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::facturasToolStripMenuItem_Click);
			// 
			// configuracionToolStripMenuItem
			// 
			this->configuracionToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->inicializarToolStripMenuItem,
					this->resetearToolStripMenuItem
			});
			this->configuracionToolStripMenuItem->Name = L"configuracionToolStripMenuItem";
			this->configuracionToolStripMenuItem->Size = System::Drawing::Size(116, 24);
			this->configuracionToolStripMenuItem->Text = L"Configuracion";
			// 
			// inicializarToolStripMenuItem
			// 
			this->inicializarToolStripMenuItem->Name = L"inicializarToolStripMenuItem";
			this->inicializarToolStripMenuItem->Size = System::Drawing::Size(155, 26);
			this->inicializarToolStripMenuItem->Text = L"Inicializar";
			this->inicializarToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::inicializarToolStripMenuItem_Click);
			// 
			// resetearToolStripMenuItem
			// 
			this->resetearToolStripMenuItem->Name = L"resetearToolStripMenuItem";
			this->resetearToolStripMenuItem->Size = System::Drawing::Size(155, 26);
			this->resetearToolStripMenuItem->Text = L"Resetear";
			this->resetearToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::resetearToolStripMenuItem_Click);
			// 
			// reportesToolStripMenuItem
			// 
			this->reportesToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->facturasPorClienteToolStripMenuItem,
					this->facturasPorProductoToolStripMenuItem, this->montoVendidoPorProductoToolStripMenuItem, this->montoVendidoPorClienteToolStripMenuItem
			});
			this->reportesToolStripMenuItem->Name = L"reportesToolStripMenuItem";
			this->reportesToolStripMenuItem->Size = System::Drawing::Size(82, 24);
			this->reportesToolStripMenuItem->Text = L"Reportes";
			// 
			// facturasPorClienteToolStripMenuItem
			// 
			this->facturasPorClienteToolStripMenuItem->Name = L"facturasPorClienteToolStripMenuItem";
			this->facturasPorClienteToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->facturasPorClienteToolStripMenuItem->Text = L"Facturas Por Cliente";
			this->facturasPorClienteToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::facturasPorClienteToolStripMenuItem_Click);
			// 
			// facturasPorProductoToolStripMenuItem
			// 
			this->facturasPorProductoToolStripMenuItem->Name = L"facturasPorProductoToolStripMenuItem";
			this->facturasPorProductoToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->facturasPorProductoToolStripMenuItem->Text = L"Facturas Por Producto";
			this->facturasPorProductoToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::facturasPorProductoToolStripMenuItem_Click);
			// 
			// montoVendidoPorProductoToolStripMenuItem
			// 
			this->montoVendidoPorProductoToolStripMenuItem->Name = L"montoVendidoPorProductoToolStripMenuItem";
			this->montoVendidoPorProductoToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->montoVendidoPorProductoToolStripMenuItem->Text = L"Monto Vendido Por Producto";
			this->montoVendidoPorProductoToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::montoVendidoPorProductoToolStripMenuItem_Click);
			// 
			// montoVendidoPorClienteToolStripMenuItem
			// 
			this->montoVendidoPorClienteToolStripMenuItem->Name = L"montoVendidoPorClienteToolStripMenuItem";
			this->montoVendidoPorClienteToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->montoVendidoPorClienteToolStripMenuItem->Text = L"Monto Vendido Por Cliente";
			this->montoVendidoPorClienteToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::montoVendidoPorClienteToolStripMenuItem_Click);
			// 
			// FormMDI
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(707, 321);
			this->Controls->Add(this->menuStrip1);
			this->IsMdiContainer = true;
			this->MainMenuStrip = this->menuStrip1;
			this->Margin = System::Windows::Forms::Padding(4);
			this->Name = L"FormMDI";
			this->Text = L"FormMDI";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	private:
		// Método para verificar si un formulario de un tipo especifico ya esta abierto
		bool IsFormOpen(Type^ formType) {
			for each (Form ^ form in this->MdiChildren) {
				if (form->GetType() == formType) {
					form->Focus();
					return true;
				}
			}
			return false; // Retornar false si no está abierto
		}
#pragma endregion
	private: System::Void clientesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsFormOpen(FormEntidad::typeid)) {
			FormEntidad^ formEntidad = gcnew FormEntidad(Tipo::PorCliente);
			formEntidad->MdiParent = this;
			formEntidad->Text = this->clientesToolStripMenuItem->Text;
			formEntidad->setGestion(gestion);
			formEntidad->Show();
		}
	}
	private: System::Void productosToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsFormOpen(FormEntidad::typeid)) {
			FormEntidad^ formEntidad = gcnew FormEntidad(Tipo::PorProducto);
			formEntidad->MdiParent = this;
			formEntidad->Text = this->productosToolStripMenuItem->Text;
			formEntidad->setGestion(gestion);
			formEntidad->Show();
		}
	}
	private: System::Void facturasToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsFormOpen(FormEntidad::typeid)) {
			FormEntidad^ formEntidad = gcnew FormEntidad(Tipo::PorFactura);
			formEntidad->MdiParent = this;
			formEntidad->Text = this->facturasToolStripMenuItem->Text;
			formEntidad->setGestion(gestion);
			formEntidad->Show();
		}
	}
	private: System::Void inicializarToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		gestion->inicializar();
	}
	private: System::Void resetearToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		gestion->resetear();
	}

	private: System::Void facturasPorClienteToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsFormOpen(FormFacturasPorEntidad::typeid)) {
			FormFacturasPorEntidad^ formFacturaPorEntidad = gcnew FormFacturasPorEntidad(Tipo::PorCliente);
			formFacturaPorEntidad->MdiParent = this;
			formFacturaPorEntidad->Text = this->facturasPorClienteToolStripMenuItem->Text;
			formFacturaPorEntidad->setGestion(gestion);
			formFacturaPorEntidad->Show();
		}
	}
	private: System::Void facturasPorProductoToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsFormOpen(FormFacturasPorEntidad::typeid)) {
			FormFacturasPorEntidad^ formFacturaPorEntidad = gcnew FormFacturasPorEntidad(Tipo::PorProducto);
			formFacturaPorEntidad->MdiParent = this;
			formFacturaPorEntidad->Text = this->facturasPorProductoToolStripMenuItem->Text;
			formFacturaPorEntidad->setGestion(gestion);
			formFacturaPorEntidad->Show();
		}
	}
	private: System::Void montoVendidoPorProductoToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsFormOpen(FormMontoPorEntidad::typeid)) {
			FormMontoPorEntidad^ formMontoPorEntidad = gcnew FormMontoPorEntidad(Tipo::PorProducto);
			formMontoPorEntidad->MdiParent = this;
			formMontoPorEntidad->Text = this->montoVendidoPorProductoToolStripMenuItem->Text;
			formMontoPorEntidad->setGestion(gestion);
			formMontoPorEntidad->Show();
		}
	}
	private: System::Void montoVendidoPorClienteToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsFormOpen(FormMontoPorEntidad::typeid)) {
			FormMontoPorEntidad^ formMontoPorEntidad = gcnew FormMontoPorEntidad(Tipo::PorCliente);
			formMontoPorEntidad->MdiParent = this;
			formMontoPorEntidad->Text = this->montoVendidoPorClienteToolStripMenuItem->Text;
			formMontoPorEntidad->setGestion(gestion);
			formMontoPorEntidad->Show();
		}
	}
	};
}
