#pragma once

// INCLUDES NECESARIOS
#include "gestion.h"
#include "FormEntidad.h"
#include "FormFacturasPorEntidad.h"
#include "FormMontoPorEntidad.h"

using namespace System;
using namespace System::Windows::Forms;

namespace formulario3 {

	public ref class FormMDI : public System::Windows::Forms::Form
	{
	public:
		FormMDI(void)
		{
			InitializeComponent();
			this->IsMdiContainer = true;
			this->WindowState = FormWindowState::Maximized;

			// Inicializar la gestión
			gestion = new Gestion();
		}

	protected:
		~FormMDI()
		{
			if (components)
			{
				delete components;
			}
			if (gestion)
			{
				delete gestion;
				gestion = nullptr;
			}
		}

	private:
		// Menú principal
		System::Windows::Forms::MenuStrip^ menuStrip1;
		System::Windows::Forms::ToolStripMenuItem^ mantenimientosToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ clientesToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ productosToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ facturasToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ configuracionToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ inicializarToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ resetearToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ reportesToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ facturasPorClienteToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ facturasPorProductoToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ montoVendidoPorProductoToolStripMenuItem;
		System::Windows::Forms::ToolStripMenuItem^ montoVendidoPorClienteToolStripMenuItem;

		// Componentes del diseñador y gestión
		System::ComponentModel::Container^ components;
		Gestion* gestion;

		// Método para verificar si un formulario ya está abierto
		bool IsFormOpen(Type^ formType) {
			for each (Form ^ form in this->MdiChildren) {
				if (form != nullptr && form->GetType() == formType) {
					if (form->WindowState == FormWindowState::Minimized)
						form->WindowState = FormWindowState::Normal;
					form->Focus();
					form->BringToFront();
					return true;
				}
			}
			return false;
		}

		// Método para refrescar todos los formularios de mantenimiento abiertos
		void RefrescarFormulariosAbiertos() {
			for each (Form ^ form in this->MdiChildren) {
				FormEntidad^ formEntidad = dynamic_cast<FormEntidad^>(form);
				if (formEntidad != nullptr) {
					formEntidad->refrescarDatos();
				}
			}
		}

#pragma region Windows Form Designer generated code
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
					this->configuracionToolStripMenuItem,
					this->reportesToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(707, 28);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";

			// 
			// mantenimientosToolStripMenuItem
			// 
			this->mantenimientosToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->clientesToolStripMenuItem,
					this->productosToolStripMenuItem,
					this->facturasToolStripMenuItem
			});
			this->mantenimientosToolStripMenuItem->Name = L"mantenimientosToolStripMenuItem";
			this->mantenimientosToolStripMenuItem->Size = System::Drawing::Size(130, 24);
			this->mantenimientosToolStripMenuItem->Text = L"&Mantenimientos";

			// 
			// clientesToolStripMenuItem
			// 
			this->clientesToolStripMenuItem->Name = L"clientesToolStripMenuItem";
			this->clientesToolStripMenuItem->Size = System::Drawing::Size(158, 26);
			this->clientesToolStripMenuItem->Text = L"&Clientes";
			this->clientesToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::clientesToolStripMenuItem_Click);

			// 
			// productosToolStripMenuItem
			// 
			this->productosToolStripMenuItem->Name = L"productosToolStripMenuItem";
			this->productosToolStripMenuItem->Size = System::Drawing::Size(158, 26);
			this->productosToolStripMenuItem->Text = L"&Productos";
			this->productosToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::productosToolStripMenuItem_Click);

			// 
			// facturasToolStripMenuItem
			// 
			this->facturasToolStripMenuItem->Name = L"facturasToolStripMenuItem";
			this->facturasToolStripMenuItem->Size = System::Drawing::Size(158, 26);
			this->facturasToolStripMenuItem->Text = L"&Facturas";
			this->facturasToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::facturasToolStripMenuItem_Click);
			// FACTURAS - Por implementar

			// 
			// configuracionToolStripMenuItem
			// 
			this->configuracionToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->inicializarToolStripMenuItem,
					this->resetearToolStripMenuItem
			});
			this->configuracionToolStripMenuItem->Name = L"configuracionToolStripMenuItem";
			this->configuracionToolStripMenuItem->Size = System::Drawing::Size(116, 24);
			this->configuracionToolStripMenuItem->Text = L"&Configuración";

			// 
			// inicializarToolStripMenuItem
			// 
			this->inicializarToolStripMenuItem->Name = L"inicializarToolStripMenuItem";
			this->inicializarToolStripMenuItem->Size = System::Drawing::Size(155, 26);
			this->inicializarToolStripMenuItem->Text = L"&Inicializar Datos";
			this->inicializarToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::inicializarToolStripMenuItem_Click);

			// 
			// resetearToolStripMenuItem
			// 
			this->resetearToolStripMenuItem->Name = L"resetearToolStripMenuItem";
			this->resetearToolStripMenuItem->Size = System::Drawing::Size(155, 26);
			this->resetearToolStripMenuItem->Text = L"&Resetear Datos";
			this->resetearToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::resetearToolStripMenuItem_Click);

			// 
			// reportesToolStripMenuItem
			// 
			this->reportesToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->facturasPorClienteToolStripMenuItem,
					this->facturasPorProductoToolStripMenuItem,
					this->montoVendidoPorProductoToolStripMenuItem,
					this->montoVendidoPorClienteToolStripMenuItem
			});
			this->reportesToolStripMenuItem->Name = L"reportesToolStripMenuItem";
			this->reportesToolStripMenuItem->Size = System::Drawing::Size(82, 24);
			this->reportesToolStripMenuItem->Text = L"&Reportes";

			// 
			// facturasPorClienteToolStripMenuItem
			// 
			this->facturasPorClienteToolStripMenuItem->Name = L"facturasPorClienteToolStripMenuItem";
			this->facturasPorClienteToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->facturasPorClienteToolStripMenuItem->Text = L"&Facturas por Cliente";
			this->facturasPorClienteToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::facturasPorClienteToolStripMenuItem_Click);

			// 
			// facturasPorProductoToolStripMenuItem
			// 
			this->facturasPorProductoToolStripMenuItem->Name = L"facturasPorProductoToolStripMenuItem";
			this->facturasPorProductoToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->facturasPorProductoToolStripMenuItem->Text = L"F&acturas por Producto";
			this->facturasPorProductoToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::facturasPorProductoToolStripMenuItem_Click);

			// 
			// montoVendidoPorProductoToolStripMenuItem
			// 
			this->montoVendidoPorProductoToolStripMenuItem->Name = L"montoVendidoPorProductoToolStripMenuItem";
			this->montoVendidoPorProductoToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->montoVendidoPorProductoToolStripMenuItem->Text = L"&Monto Vendido por Producto";
			this->montoVendidoPorProductoToolStripMenuItem->Click += gcnew System::EventHandler(this, &FormMDI::montoVendidoPorProductoToolStripMenuItem_Click);

			// 
			// montoVendidoPorClienteToolStripMenuItem
			// 
			this->montoVendidoPorClienteToolStripMenuItem->Name = L"montoVendidoPorClienteToolStripMenuItem";
			this->montoVendidoPorClienteToolStripMenuItem->Size = System::Drawing::Size(284, 26);
			this->montoVendidoPorClienteToolStripMenuItem->Text = L"M&onto Vendido por Cliente";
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
			this->Text = L"Sistema de Facturación - Listas Enlazadas";

			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();
		}
#pragma endregion

		// MÉTODOS PARA INICIALIZAR Y RESETEAR
	private:
		System::Void inicializarToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (gestion != nullptr) {
				gestion->inicializar();
				RefrescarFormulariosAbiertos();
			}
		}

		System::Void resetearToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (gestion != nullptr) {
				gestion->resetear();
				RefrescarFormulariosAbiertos();
			}
		}

		// MÉTODOS PARA MANTENIMIENTOS
		System::Void clientesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!IsFormOpen(FormEntidad::typeid)) {
				FormEntidad^ formEntidad = gcnew FormEntidad(Tipo::PorCliente);
				formEntidad->MdiParent = this;
				formEntidad->Text = "Mantenimiento de Clientes";
				formEntidad->setGestion(gestion);
				formEntidad->Show();
			}
		}

		System::Void productosToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!IsFormOpen(FormEntidad::typeid)) {
				FormEntidad^ formEntidad = gcnew FormEntidad(Tipo::PorProducto);
				formEntidad->MdiParent = this;
				formEntidad->Text = "Mantenimiento de Productos";
				formEntidad->setGestion(gestion);
				formEntidad->Show();
			}
		}

		System::Void facturasToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!IsFormOpen(FormEntidad::typeid)) {
				FormEntidad^ formEntidad = gcnew FormEntidad(Tipo::PorFactura);
				formEntidad->MdiParent = this;
				formEntidad->Text = "Mantenimiento de Facturas";
				formEntidad->setGestion(gestion);
				formEntidad->Show();
			}
		}

		// MÉTODOS PARA REPORTES
		System::Void facturasPorClienteToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!IsFormOpen(FormFacturasPorEntidad::typeid)) {
				FormFacturasPorEntidad^ formFacturaPorEntidad = gcnew FormFacturasPorEntidad(Tipo::PorCliente);
				formFacturaPorEntidad->MdiParent = this;
				formFacturaPorEntidad->Text = this->facturasPorClienteToolStripMenuItem->Text;
				formFacturaPorEntidad->setGestion(gestion);
				formFacturaPorEntidad->Show();
			}
		}

		System::Void facturasPorProductoToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!IsFormOpen(FormFacturasPorEntidad::typeid)) {
				FormFacturasPorEntidad^ formFacturaPorEntidad = gcnew FormFacturasPorEntidad(Tipo::PorProducto);
				formFacturaPorEntidad->MdiParent = this;
				formFacturaPorEntidad->Text = this->facturasPorProductoToolStripMenuItem->Text;
				formFacturaPorEntidad->setGestion(gestion);
				formFacturaPorEntidad->Show();
			}
		}

		System::Void montoVendidoPorProductoToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
			if (!IsFormOpen(FormMontoPorEntidad::typeid)) {
				FormMontoPorEntidad^ formMontoPorEntidad = gcnew FormMontoPorEntidad(Tipo::PorProducto);
				formMontoPorEntidad->MdiParent = this;
				formMontoPorEntidad->Text = this->montoVendidoPorProductoToolStripMenuItem->Text;
				formMontoPorEntidad->setGestion(gestion);
				formMontoPorEntidad->Show();
			}
		}

		System::Void montoVendidoPorClienteToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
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