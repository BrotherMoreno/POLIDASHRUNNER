#pragma once
#include "controladoraJuego.h" // Incluye la controladora actualizada

namespace POLIDASHRUNNER {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class StartForm : public System::Windows::Forms::Form
    {
    public:
        ControladoraPolidash^ ctrl;
        Graphics^ g;
        Bitmap^ buffer;
        Timer^ tmr;
        PictureBox^ minimapa;
        System::Drawing::Font^ miniFont;
        System::Drawing::Font^ minimapTramoFont;

        StartForm(void)
        {
            InitializeComponent();
            ctrl = gcnew ControladoraPolidash();

            // Inicializar buffer y graphics después de establecer el tamaño del form
            buffer = gcnew Bitmap(this->ClientSize.Width, this->ClientSize.Height);
            g = Graphics::FromImage(buffer);

            tmr = gcnew Timer();
            tmr->Interval = 50; // Intervalo de actualización
            tmr->Tick += gcnew EventHandler(this, &StartForm::OnTick);
            tmr->Start();

            this->KeyPreview = true;
            this->KeyDown += gcnew KeyEventHandler(this, &StartForm::OnKeyDown);
            this->DoubleBuffered = true;

            miniFont = gcnew System::Drawing::Font(
                gcnew System::Drawing::FontFamily(L"Segoe UI"),
                8.0f,
                System::Drawing::FontStyle::Regular,
                System::Drawing::GraphicsUnit::Point
            );

            minimapTramoFont = gcnew System::Drawing::Font(
                gcnew System::Drawing::FontFamily(L"Segoe UI"),
                7.0f,
                System::Drawing::FontStyle::Bold,
                System::Drawing::GraphicsUnit::Point
            );

            InicializarMinimapa();
        }

    protected:
        ~StartForm()
        {
            if (components) delete components;
            if (miniFont) { delete miniFont; miniFont = nullptr; }
            if (minimapTramoFont) { delete minimapTramoFont; minimapTramoFont = nullptr; }
            if (g) { delete g; g = nullptr; }
            if (buffer) { delete buffer; buffer = nullptr; }
            if (tmr) { delete tmr; tmr = nullptr; }
            // minimapa Image será eliminado cuando se elimine el control
            if (minimapa != nullptr && minimapa->Image != nullptr) {
                delete minimapa->Image;
                minimapa->Image = nullptr;
            }
        }

    private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
           void InitializeComponent(void)
           {
               this->SuspendLayout();
               // 
               // StartForm
               // 
               this->ClientSize = System::Drawing::Size(1000, 600);
               this->Name = L"StartForm";
               this->Text = L"POLIDASH RUNNER";
               this->BackColor = System::Drawing::Color::Black;
               this->ResumeLayout(false);

           }
#pragma endregion

    private:
        void OnTick(System::Object^ sender, System::EventArgs^ e)
        {
            if (ctrl != nullptr) {
                // Avanzar tiempo del juego (tmr->Interval ms)
                ctrl->AvanzarTiempo(tmr->Interval);

                // Actualizar lógica y dibujado
                ctrl->MoverTodo();
                if (g != nullptr) {
                    g->Clear(this->BackColor);
                    ctrl->Dibujar(g);
                }

                DibujarMinimapa();

                Graphics^ gForm = this->CreateGraphics();
                try { gForm->DrawImage(buffer, 0, 0); }
                finally { delete gForm; }

                if (ctrl->Gano) {
                    tmr->Stop();
                    MessageBox::Show(L"🎉 ¡DECÁGONO PERFECTO! ¡HAS GANADO!", L"¡VICTORIA!", MessageBoxButtons::OK, MessageBoxIcon::Information);
                    this->Close();
                }
                else if (ctrl->Termino && !ctrl->Gano) {
                    tmr->Stop();
                    MessageBox::Show(L"😢 ¡GAME OVER! No lograste el decágono.", L"Juego Terminado", MessageBoxButtons::OK, MessageBoxIcon::Information);
                    this->Close();
                }
            }
        }

        void OnKeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
        {
            if (ctrl != nullptr) ctrl->MoverJugadorPorTecla(e->KeyCode);
        }

        // ========== MINIMAPA ==========

    private:
        void InicializarMinimapa()
        {
            minimapa = gcnew PictureBox();
            minimapa->Width = 200;
            minimapa->Height = 200;
            minimapa->Left = this->ClientSize.Width - minimapa->Width - 20; // Posición a la derecha
            minimapa->Top = 20;
            minimapa->BackColor = Color::FromArgb(40, 40, 40);
            minimapa->BorderStyle = BorderStyle::FixedSingle;
            minimapa->SizeMode = PictureBoxSizeMode::Normal;
            this->Controls->Add(minimapa);
        }

        // Helper estático para crear GraphicsPath con esquinas redondeadas
        static System::Drawing::Drawing2D::GraphicsPath^ CreateRoundedPath(System::Drawing::Rectangle r, int radius)
        {
            System::Drawing::Drawing2D::GraphicsPath^ p = gcnew System::Drawing::Drawing2D::GraphicsPath();
            int d = radius * 2;
            int maxD = System::Math::Min(r.Width, r.Height);
            if (d > maxD) d = maxD;
            try {
                p->AddArc(r.X, r.Y, d, d, 180, 90);
                p->AddArc(r.Right - d, r.Y, d, d, 270, 90);
                p->AddArc(r.Right - d, r.Bottom - d, d, d, 0, 90);
                p->AddArc(r.X, r.Bottom - d, d, d, 90, 90);
                p->CloseFigure();
            }
            catch (...) {
                if (p != nullptr) { delete p; p = gcnew System::Drawing::Drawing2D::GraphicsPath(); }
            }
            return p;
        }

        void DibujarMinimapa()
        {
            if (minimapa == nullptr || ctrl == nullptr) return;

            Bitmap^ miniBuffer = gcnew Bitmap(minimapa->Width, minimapa->Height);
            Graphics^ gMini = Graphics::FromImage(miniBuffer);
            gMini->Clear(Color::FromArgb(250, 250, 250)); // fondo claro

            int pad = 8;
            int rightColWidth = 60;
            int smallHeight = 44;

            int areaWidth = minimapa->Width - rightColWidth - 3 * pad;
            Rectangle rectT3(pad, pad, areaWidth, smallHeight);
            Rectangle rectT2(minimapa->Width - rightColWidth - pad, pad + 20, rightColWidth, minimapa->Height - 2 * pad - 40);
            Rectangle rectT1(pad, minimapa->Height - pad - smallHeight, areaWidth, smallHeight);

            Color borderColor = Color::FromArgb(100, 190, 200);
            Color t1Color = Color::SkyBlue;
            Color t2Color = Color::LightGreen;
            Color t3Color = Color::LightCoral;

            SolidBrush^ bT3 = gcnew SolidBrush(t3Color);
            SolidBrush^ bT2 = gcnew SolidBrush(t2Color);
            SolidBrush^ bT1 = gcnew SolidBrush(t1Color);
            Pen^ pBorder = gcnew Pen(borderColor, 2);

            System::Drawing::Drawing2D::GraphicsPath^ p3 = nullptr;
            System::Drawing::Drawing2D::GraphicsPath^ p2 = nullptr;
            System::Drawing::Drawing2D::GraphicsPath^ p1 = nullptr;

            SolidBrush^ bJugador = nullptr;
            Pen^ pJugador = nullptr;
            Pen^ pFlecha = nullptr;

            try {
                p3 = CreateRoundedPath(rectT3, 10);
                p2 = CreateRoundedPath(rectT2, 10);
                p1 = CreateRoundedPath(rectT1, 10);

                gMini->FillPath(bT3, p3); gMini->DrawPath(pBorder, p3);
                gMini->FillPath(bT2, p2); gMini->DrawPath(pBorder, p2);
                gMini->FillPath(bT1, p1); gMini->DrawPath(pBorder, p1);

                StringFormat^ sfLeft = gcnew StringFormat();
                sfLeft->Alignment = StringAlignment::Near;
                sfLeft->LineAlignment = StringAlignment::Near;
                gMini->DrawString(L"T3", minimapTramoFont, Brushes::Black, RectangleF(rectT3.X + 8, rectT3.Y + 6, rectT3.Width - 16, 20), sfLeft);
                gMini->DrawString(L"T2", minimapTramoFont, Brushes::Black, RectangleF(rectT2.X + 6, rectT2.Y + 6, rectT2.Width - 12, 20), sfLeft);
                gMini->DrawString(L"T1", minimapTramoFont, Brushes::Black, RectangleF(rectT1.X + 8, rectT1.Y + 6, rectT1.Width - 16, 20), sfLeft);
                delete sfLeft;

                // progreso del tramo actual (0..1)
                float progress = 0.0f;
                try {
                    progress = (float)ctrl->TiempoTramo / Math::Max(1, ctrl->DuracionTramo);
                    if (progress < 0.0f) progress = 0.0f;
                    if (progress > 1.0f) progress = 1.0f;
                }
                catch (...) { progress = 0.0f; }

                // determinar rect del tramo y colocar la pelotita moviéndose sobre el eje mayor del rectángulo
                Rectangle playerRect = rectT3;
                switch (ctrl->tramoActual) {
                case Tramo::Uno: playerRect = rectT1; break;
                case Tramo::Dos: playerRect = rectT2; break;
                case Tramo::Tres: playerRect = rectT3; break;
                default: playerRect = rectT3; break;
                }

                // Color del jugador
                Color colorJugador = Color::Yellow;
                try { if (ctrl->JugadorPrincipal != nullptr) colorJugador = ctrl->JugadorPrincipal->color; }
                catch (...) {}

                bJugador = gcnew SolidBrush(colorJugador);
                pJugador = gcnew Pen(Color::Black, 1);

                int px = playerRect.X + 8;
                int py = playerRect.Y + 8;
                int r = 8;

                // si rect es horizontal (T1/T3) mover en X; si vertical (T2) mover en Y
                if (playerRect.Width > playerRect.Height) {
                    // mover en X
                    int minX = playerRect.X + 8;
                    int maxX = playerRect.Right - 8 - r * 2;
                    int xPos = minX + (int)(progress * (maxX - minX));
                    int yPos = playerRect.Y + playerRect.Height / 2 - r;
                    gMini->FillEllipse(bJugador, xPos, yPos, r * 2, r * 2);
                    gMini->DrawEllipse(pJugador, xPos, yPos, r * 2, r * 2);
                }
                else {
                    // mover en Y
                    int minY = playerRect.Y + 8;
                    int maxY = playerRect.Bottom - 8 - r * 2;
                    int xPos = playerRect.X + playerRect.Width / 2 - r;
                    int yPos = minY + (int)(progress * (maxY - minY));
                    gMini->FillEllipse(bJugador, xPos, yPos, r * 2, r * 2);
                    gMini->DrawEllipse(pJugador, xPos, yPos, r * 2, r * 2);
                }

                // Flecha de dirección (como antes) — se deja según tramo
                pFlecha = gcnew Pen(Color::Red, 2);
                int cx = playerRect.X + playerRect.Width / 2;
                int cy = playerRect.Y + playerRect.Height / 2;
                if (playerRect == rectT1) {
                    Point a1(cx + r + 4, cy); Point a2(cx + r + 18, cy);
                    gMini->DrawLine(pFlecha, a1, a2);
                    gMini->DrawLine(pFlecha, a2, Point(a2.X - 6, a2.Y - 4));
                    gMini->DrawLine(pFlecha, a2, Point(a2.X - 6, a2.Y + 4));
                }
                else if (playerRect == rectT2) {
                    Point a1(cx, cy - r - 4); Point a2(cx, cy - r - 18);
                    gMini->DrawLine(pFlecha, a1, a2);
                    gMini->DrawLine(pFlecha, a2, Point(a2.X - 4, a2.Y + 6));
                    gMini->DrawLine(pFlecha, a2, Point(a2.X + 4, a2.Y + 6));
                }
                else {
                    Point a1(cx - r - 4, cy); Point a2(cx - r - 18, cy);
                    gMini->DrawLine(pFlecha, a1, a2);
                    gMini->DrawLine(pFlecha, a2, Point(a2.X + 6, a2.Y - 4));
                    gMini->DrawLine(pFlecha, a2, Point(a2.X + 6, a2.Y + 4));
                }

                // Información del jugador a la izquierda del T2
                int infoX = rectT3.X + 6;
                int infoY = rectT3.Y + rectT3.Height + 6;
                int lineH = 14;
                int lados = 0, numeros = 0, sumaAng = 0, velocidad = 0;
                try {
                    if (ctrl->Jugador != nullptr) {
                        lados = ctrl->Jugador->getLados();
                        numeros = ctrl->Jugador->getNumero();
                        sumaAng = ctrl->Jugador->getSumaAngulos();
                        velocidad = ctrl->Jugador->getVelocidad();
                    }
                }
                catch (...) {}

                gMini->DrawString(String::Concat(L"Lados: ", System::Convert::ToString(lados)), miniFont, Brushes::Black, infoX, infoY);
                gMini->DrawString(String::Concat(L"Numeros: ", System::Convert::ToString(numeros)), miniFont, Brushes::Black, infoX, infoY + lineH);
                gMini->DrawString(String::Concat(L"Sum.Ang: ", System::Convert::ToString(sumaAng)), miniFont, Brushes::Black, infoX, infoY + lineH * 2);
                gMini->DrawString(String::Concat(L"Velocidad: ", System::Convert::ToString(velocidad)), miniFont, Brushes::Black, infoX, infoY + lineH * 3);

                // --- Mostrar segundos que van pasando y tiempo restante del tramo ---
                try {
                    int segPasados = ctrl->TiempoTramo;
                    int restante = ctrl->DuracionTramo - segPasados;
                    if (restante < 0) restante = 0;
                    // Formato mm:ss para restante
                    String^ restanteStr = System::String::Format("{0}:{1:D2}", restante / 60, restante % 60);
                    gMini->DrawString(String::Concat(L"Segundos: ", System::Convert::ToString(segPasados)), miniFont, Brushes::Black, infoX, infoY + lineH * 4);
                    gMini->DrawString(String::Concat(L"Queda: ", restanteStr), miniFont, Brushes::Black, infoX, infoY + lineH * 5);
                }
                catch (...) {
                    gMini->DrawString(L"Segundos: 0", miniFont, Brushes::Black, infoX, infoY + lineH * 4);
                    gMini->DrawString(L"Queda: 0:00", miniFont, Brushes::Black, infoX, infoY + lineH * 5);
                }

                // Título minimapa
                gMini->DrawString(L"Minimapa", minimapTramoFont, Brushes::Black, minimapa->Width - rightColWidth - pad - 40, pad);

                Image^ prev = minimapa->Image;
                minimapa->Image = miniBuffer;
                if (prev != nullptr) { delete prev; prev = nullptr; }
            }
            finally {
                if (p3) { delete p3; p3 = nullptr; }
                if (p2) { delete p2; p2 = nullptr; }
                if (p1) { delete p1; p1 = nullptr; }
                if (bT3) { delete bT3; bT3 = nullptr; }
                if (bT2) { delete bT2; bT2 = nullptr; }
                if (bT1) { delete bT1; bT1 = nullptr; }
                if (pBorder) { delete pBorder; pBorder = nullptr; }
                if (pFlecha) { delete pFlecha; pFlecha = nullptr; }
                if (pJugador) { delete pJugador; pJugador = nullptr; }
                if (bJugador) { delete bJugador; bJugador = nullptr; }
                if (gMini) { delete gMini; gMini = nullptr; }
            }
        }
    };
}