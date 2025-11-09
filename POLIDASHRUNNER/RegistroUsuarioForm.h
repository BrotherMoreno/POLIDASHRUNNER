#pragma once
#include "StartForm.h" // Asegúrate de que StartForm.h esté incluido
#include "controladoraJuego.h" // Asegúrate de que controladoraJuego.h esté incluido

namespace POLIDASHRUNNER {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class RegistroForm : public System::Windows::Forms::Form
    {
    public:
        RegistroForm(void)
        {
            InitializeComponent();
            // Establecer el color de fondo aquí también si lo deseas para la ventana inicial
            this->BackColor = System::Drawing::Color::FromArgb(30, 30, 30); // Fondo oscuro
        }

    protected:
        ~RegistroForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private: System::Windows::Forms::Button^ btnAutomatico;
    private: System::Windows::Forms::Button^ btnManual;
    private: System::Windows::Forms::Label^ lblTitulo;
    private: System::Windows::Forms::Label^ lblNombre;
    private: System::Windows::Forms::TextBox^ txtNombre;
    private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
           void InitializeComponent(void)
           {
               this->btnAutomatico = (gcnew System::Windows::Forms::Button());
               this->btnManual = (gcnew System::Windows::Forms::Button());
               this->lblTitulo = (gcnew System::Windows::Forms::Label());
               this->lblNombre = (gcnew System::Windows::Forms::Label());
               this->txtNombre = (gcnew System::Windows::Forms::TextBox());
               this->SuspendLayout();
               // 
               // lblTitulo
               // 
               this->lblTitulo->AutoSize = true;
               this->lblTitulo->Font = (gcnew System::Drawing::Font(L"Segoe UI", 30, System::Drawing::FontStyle::Bold));
               this->lblTitulo->ForeColor = System::Drawing::Color::White;
               this->lblTitulo->Location = System::Drawing::Point(120, 20);
               this->lblTitulo->Margin = System::Windows::Forms::Padding(2, 0, 2, 0);
               this->lblTitulo->Name = L"lblTitulo";
               this->lblTitulo->Size = System::Drawing::Size(600, 54);
               this->lblTitulo->TabIndex = 0;
               this->lblTitulo->Text = L"POLIDASH RUNNER";
               this->lblTitulo->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
               // 
               // lblNombre
               // 
               this->lblNombre->AutoSize = true;
               this->lblNombre->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12, System::Drawing::FontStyle::Regular));
               this->lblNombre->ForeColor = System::Drawing::Color::White;
               this->lblNombre->Location = System::Drawing::Point(188, 110);
               this->lblNombre->Name = L"lblNombre";
               this->lblNombre->Size = System::Drawing::Size(64, 21);
               this->lblNombre->TabIndex = 1;
               this->lblNombre->Text = L"Nombre:";
               // 
               // txtNombre
               // 
               this->txtNombre->Font = (gcnew System::Drawing::Font(L"Segoe UI", 12));
               this->txtNombre->Location = System::Drawing::Point(260, 106);
               this->txtNombre->Name = L"txtNombre";
               this->txtNombre->Size = System::Drawing::Size(303, 29);
               this->txtNombre->TabIndex = 2;
               // 
               // btnAutomatico
               // 
               this->btnAutomatico->BackColor = System::Drawing::Color::FromArgb(100, 149, 237); // RoyalBlue más claro
               this->btnAutomatico->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->btnAutomatico->FlatAppearance->BorderSize = 0;
               this->btnAutomatico->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
               this->btnAutomatico->ForeColor = System::Drawing::Color::White;
               this->btnAutomatico->Location = System::Drawing::Point(188, 160);
               this->btnAutomatico->Margin = System::Windows::Forms::Padding(2);
               this->btnAutomatico->Name = L"btnAutomatico";
               this->btnAutomatico->Size = System::Drawing::Size(375, 81);
               this->btnAutomatico->TabIndex = 3;
               this->btnAutomatico->Text = L"🧠 MODO AUTOMÁTICO";
               this->btnAutomatico->UseVisualStyleBackColor = false;
               this->btnAutomatico->Click += gcnew System::EventHandler(this, &RegistroForm::OnAutomaticoClick);
               // 
               // btnManual
               // 
               this->btnManual->BackColor = System::Drawing::Color::FromArgb(60, 179, 113); // SeaGreen más claro
               this->btnManual->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->btnManual->FlatAppearance->BorderSize = 0;
               this->btnManual->Font = (gcnew System::Drawing::Font(L"Segoe UI", 18, System::Drawing::FontStyle::Bold));
               this->btnManual->ForeColor = System::Drawing::Color::White;
               this->btnManual->Location = System::Drawing::Point(188, 272);
               this->btnManual->Margin = System::Windows::Forms::Padding(2);
               this->btnManual->Name = L"btnManual";
               this->btnManual->Size = System::Drawing::Size(375, 81);
               this->btnManual->TabIndex = 4;
               this->btnManual->Text = L"🎮 MODO MANUAL (WASD)";
               this->btnManual->UseVisualStyleBackColor = false;
               this->btnManual->Click += gcnew System::EventHandler(this, &RegistroForm::OnManualClick);
               // 
               // RegistroForm
               // 
               this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
               this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
               this->BackColor = System::Drawing::Color::FromArgb(30, 30, 30); // Fondo oscuro
               this->ClientSize = System::Drawing::Size(750, 488);
               this->Controls->Add(this->lblTitulo);
               this->Controls->Add(this->lblNombre);
               this->Controls->Add(this->txtNombre);
               this->Controls->Add(this->btnManual);
               this->Controls->Add(this->btnAutomatico);
               this->Margin = System::Windows::Forms::Padding(2);
               this->Name = L"RegistroForm";
               this->Text = L"POLIDASH RUNNER - Modo de Juego";
               this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen; // Centrar formulario
               this->ResumeLayout(false);
               this->PerformLayout();

           }
#pragma endregion

    private:
        void OnAutomaticoClick(System::Object^ sender, System::EventArgs^ e)
        {
            if (String::IsNullOrWhiteSpace(txtNombre->Text)) {
                MessageBox::Show("Por favor ingresa tu nombre.", "Registro", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            StartForm^ juego = gcnew StartForm();
            // NOTE: ControladoraPolidash expone el campo 'modo' (minúscula). Usar ese nombre para compilar.
            juego->ctrl->modo = ModoJuego::Automatico; // modo automático
            // Si necesitas pasar el nombre al controlador, agrega la propiedad en ControladoraJuego.h y cámbiala aquí.
            juego->Show();
            this->Hide();
        }

        void OnManualClick(System::Object^ sender, System::EventArgs^ e)
        {
            if (String::IsNullOrWhiteSpace(txtNombre->Text)) {
                MessageBox::Show("Por favor ingresa tu nombre.", "Registro", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            StartForm^ juego = gcnew StartForm();
            // NOTE: ControladoraPolidash expone el campo 'modo' (minúscula). Usar ese nombre para compilar.
            juego->ctrl->modo = ModoJuego::Jugador; // modo manual
            // Si necesitas pasar el nombre al controlador, agrega la propiedad en ControladoraJuego.h y cámbiala aquí.
            juego->Show();
            this->Hide();
        }
    };
}