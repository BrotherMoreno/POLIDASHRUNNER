#pragma once
#include "Figuras.h" // Incluye tus nuevas clases de figuras
#include <cmath>
#include <algorithm> // Para std::min y std::max

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

// ===== ENUMS =====
public enum class Tramo { Uno, Dos, Tres };
public enum class ModoJuego { Automatico, Jugador };

// ===== CLASE PRINCIPAL =====
public ref class ControladoraPolidash {
private:
    Random^ rnd;
    Color colorJugador;
    float x, y; // Posición del jugador en el "mundo"
    float vx, vy; // Velocidad del jugador (para modo automático)
    List<Figura^>^ powers; // Lista de power-ups
    bool gano;
    bool termino;

    // El jugador ahora es un PoligonoJugador
    PoligonoJugador^ jugadorPrincipal;

    // Tiempo por tramo
    int tiempoTramoSeconds;
    int duracionTramoSeconds;
    int tickAccumMs;

public:
    ModoJuego modo;
    property Tramo tramoActual; // Hacer tramoActual público

    // Propiedad para acceder al jugador principal
    property PoligonoJugador^ JugadorPrincipal {
        PoligonoJugador^ get() { return jugadorPrincipal; }
    }

    ControladoraPolidash() {
        rnd = gcnew Random();
        Reiniciar();
    }

    // ===== Reinicio general =====
    void Reiniciar() {
        array<Color>^ colores = gcnew array<Color>(3) { Color::Red, Color::Yellow, Color::Blue };
        colorJugador = colores[rnd->Next(3)]; // Color aleatorio inicial para el jugador

        // Inicializar PoligonoJugador: posición, lados iniciales, número central, color
        jugadorPrincipal = gcnew PoligonoJugador(0, 0, 0, 3, colorJugador);

        x = 100.0f; // Posición inicial del jugador en el mapa del juego
        y = 300.0f;

        vx = 0.0f;
        vy = 0.0f;

        // Duración por tramo (segundos)
        duracionTramoSeconds = 20;
        tiempoTramoSeconds = 0;
        tickAccumMs = 0;

        AsignarVelocidadTramo1(); // Asignar velocidad inicial para el tramo 1

        tramoActual = Tramo::Uno;
        gano = false;
        termino = false;

        powers = gcnew List<Figura^>();
        GenerarPowersIniciales(); // Generar un conjunto inicial de power-ups
    }

    // ===== Asignar velocidades por tramo (ahora coherente con ejes) =====
    // Tramo 1: movimiento vertical (vy)
    void AsignarVelocidadTramo1() { vy = 5.0f + rnd->Next(3); vx = 0.0f; }
    // Tramo 2: movimiento horizontal (vx)
    void AsignarVelocidadTramo2() { vx = 5.0f + rnd->Next(3); vy = 0.0f; }
    // Tramo 3: movimiento vertical (vy) (puede ser hacia la izquierda en el mundo; aquí positivo)
    void AsignarVelocidadTramo3() { vy = 5.0f + rnd->Next(3); vx = 0.0f; }

    void GenerarPowersIniciales() {
        powers->Clear(); // Limpiar powers existentes
        for (int i = 0; i < 8; i++) GenerarPower();
    }

    // ===== Propiedad de modo =====
    property ModoJuego Modo {
        ModoJuego get() { return modo; }
        void set(ModoJuego m) { modo = m; }
    }

    // ===== Tiempo =====
    // Llamar desde StartForm.OnTick con el ms transcurridos (tmr->Interval)
    void AvanzarTiempo(int ms) {
        if (termino || gano) return;
        tickAccumMs += ms;
        while (tickAccumMs >= 1000) {
            tickAccumMs -= 1000;
            tiempoTramoSeconds++;
            if (tiempoTramoSeconds >= duracionTramoSeconds) {
                // Forzar cambio de tramo por tiempo
                tiempoTramoSeconds = 0;
                tickAccumMs = 0;
                // Avanzar tramo de forma similar a CambiarTramo pero por tiempo
                if (tramoActual == Tramo::Uno) {
                    tramoActual = Tramo::Dos;
                    // Set posiciones iniciales para Tramo 2
                    x = 500.0f; y = 550.0f;
                    AsignarVelocidadTramo2();
                    GenerarPowersIniciales();
                }
                else if (tramoActual == Tramo::Dos) {
                    tramoActual = Tramo::Tres;
                    x = 900.0f; y = 300.0f;
                    AsignarVelocidadTramo3();
                    GenerarPowersIniciales();
                }
                else {
                    // Si ya en Tres, terminar tramo por tiempo (marca terminado si no ganó)
                    if (!gano) termino = true;
                }
            }
        }
    }

    property int TiempoTramo {
        int get() { return tiempoTramoSeconds; }
    }
    property int DuracionTramo {
        int get() { return duracionTramoSeconds; }
    }

    // ===== Cambio de tramo por posición (manteniendo reseteo de tiempo) =====
    void CambiarTramo() {
        // cuando se cambia por posición, reiniciar contador de tiempo
        if (tramoActual == Tramo::Uno && x > 900.0f) { // Final del tramo 1 (derecha)
            tramoActual = Tramo::Dos;
            tiempoTramoSeconds = 0; tickAccumMs = 0;
            x = 500.0f; y = 550.0f;
            AsignarVelocidadTramo2();
            GenerarPowersIniciales(); // Regenerar powers para el nuevo tramo
        }
        else if (tramoActual == Tramo::Dos && y < 80.0f) { // Final del tramo 2 (arriba)
            tramoActual = Tramo::Tres;
            tiempoTramoSeconds = 0; tickAccumMs = 0;
            x = 900.0f; y = 300.0f;
            AsignarVelocidadTramo3();
            GenerarPowersIniciales(); // Regenerar powers para el nuevo tramo
        }
    }

    // ===== Generar power-ups =====
    void GenerarPower() {
        int val = 1 + rnd->Next(5); // Valor aleatorio entre 1 y 5
        Color c;

        if (rnd->Next(10) < 7) c = colorJugador;
        else {
            List<Color>^ coloresRestantes = gcnew List<Color>();
            if (colorJugador != Color::Red) coloresRestantes->Add(Color::Red);
            if (colorJugador != Color::Yellow) coloresRestantes->Add(Color::Yellow);
            if (colorJugador != Color::Blue) coloresRestantes->Add(Color::Blue);
            if (coloresRestantes->Count > 0) c = coloresRestantes[rnd->Next(coloresRestantes->Count)];
            else c = Color::White;
        }

        int tipoPower = rnd->Next(3);
        Figura^ f = nullptr;
        int col = 0, fil = 0;
        int nivelAleatorio = rnd->Next(1, 4);

        // Ajuste de spawn según tramo:
        // Tramo Uno: vienen desde la derecha hacia la izquierda (col alta)
        // Tramo Dos: deben venir desde arriba hacia abajo -> spawn arriba (fila negativa) y luego aumentar fila
        // Tramo Tres: deben venir desde la izquierda hacia la derecha -> spawn a la izquierda (col negativa) y luego aumentar columna
        if (tramoActual == Tramo::Uno) {
            col = 16 + rnd->Next(5);
            fil = rnd->Next(1, 9);
        }
        else if (tramoActual == Tramo::Dos) {
            col = rnd->Next(2, 14);
            fil = -5 + rnd->Next(5); // genera filas -5..-1 (fuera/arriba de la pantalla)
        }
        else { // Tramo Tres
            col = -5 + rnd->Next(5); // genera columnas -5..-1 (fuera/izquierda de la pantalla)
            fil = rnd->Next(1, 9);
        }

        if (tipoPower == 0) f = gcnew PowerCirculo(col, fil, val, (NivelFigura)nivelAleatorio, c);
        else if (tipoPower == 1) f = gcnew PowerCuadrado(col, fil, val, (NivelFigura)nivelAleatorio, c);
        else f = gcnew PowerTriangulo(col, fil, val, (NivelFigura)nivelAleatorio, c);

        powers->Add(f);
    }

    // ===== Movimiento general =====
    void MoverTodo() {
        if (termino) return;

        if (modo == ModoJuego::Automatico) {
            // Ahora: Tramo Uno y Tres => movimiento vertical predominante (vy)
            // Tramo Dos => movimiento horizontal predominante (vx)
            if (tramoActual == Tramo::Uno) {
                y += vy;
                x += (float)std::sin(y / 50.0) * 3.0f;
            }
            else if (tramoActual == Tramo::Dos) {
                x += vx;
                y += (float)std::sin(x / 50.0) * 3.0f;
            }
            else { // Tramo::Tres
                y += vy;
                x += (float)std::sin(y / 50.0) * 3.0f;
            }

            // Restringir coordenadas
            if (x < 50) x = 50; else if (x > 950) x = 950;
            if (y < 50) y = 50; else if (y > 550) y = 550;
        }

        // Actualizar la posición del jugador para el minimapa (simbólico, basado en celdas)
        jugadorPrincipal->columna = (int)(x / 60);
        jugadorPrincipal->fila = (int)(y / 60);

        CambiarTramo();

        // === Movimiento de powers ===
        for (int i = 0; i < powers->Count; i++) {
            Figura^ p = powers[i];
            if (tramoActual == Tramo::Uno) p->columna--;
            else if (tramoActual == Tramo::Dos) p->fila++;   // ahora se mueven de arriba hacia abajo
            else p->columna++;                                // ahora se mueven de izquierda a derecha

            if (p->columna < -5 || p->columna > 25 || p->fila > 15 || p->fila < -5) {
                powers->RemoveAt(i--);
                GenerarPower();
            }
        }

        // === Colisiones ===
        float radioJugador = 40.0f + (jugadorPrincipal->Lados - 3) * 3.0f;
        for (int i = 0; i < powers->Count; i++) {
            Figura^ p = powers[i];
            float px = 20.0f + p->columna * 60.0f + (60.0f / 2.0f);
            float py = 60.0f + p->fila * 60.0f + (60.0f / 2.0f);
            float dx = x - px, dy = y - py;
            float dist2 = dx * dx + dy * dy;
            float rPower = ((int)p->nivel * 10 + 20) / 2.0f;
            float distanciaColision = radioJugador + rPower;
            if (dist2 < distanciaColision * distanciaColision) {
                if (p->color.ToArgb() == colorJugador.ToArgb()) {
                    jugadorPrincipal->Lados++;
                    jugadorPrincipal->valor += p->valor;
                }
                else {
                    jugadorPrincipal->Lados--;
                    jugadorPrincipal->valor = Math::Max(0, jugadorPrincipal->valor - p->valor);
                }
                powers->RemoveAt(i--);
                GenerarPower();
            }
        }

        if (tramoActual == Tramo::Tres && jugadorPrincipal->Lados == 10) {
            gano = true;
            termino = true;
        }

        if (tramoActual == Tramo::Tres && x < 50.0f && !gano) {
            termino = true;
        }
    }

    // ===== Movimiento manual =====
    void MoverJugador(int dx, int dy) {
        if (modo == ModoJuego::Jugador) {
            x += dx * 20;
            y += dy * 20;
            if (x < 70) x = 70; else if (x > 930) x = 930;
            if (y < 70) y = 70; else if (y > 530) y = 530;
        }
    }

    // Mover por tecla respetando el tramo actual:
    void MoverJugadorPorTecla(System::Windows::Forms::Keys tecla) {
        if (modo != ModoJuego::Jugador) return;
        // Tramo 1 y 3 => sólo arriba/abajo (flechas)
        // Tramo 2 => sólo izquierda/derecha (flechas)
        if (tramoActual == Tramo::Uno || tramoActual == Tramo::Tres) {
            if (tecla == System::Windows::Forms::Keys::Up) MoverJugador(0, -1);
            else if (tecla == System::Windows::Forms::Keys::Down) MoverJugador(0, 1);
        }
        else if (tramoActual == Tramo::Dos) {
            if (tecla == System::Windows::Forms::Keys::Left) MoverJugador(-1, 0);
            else if (tecla == System::Windows::Forms::Keys::Right) MoverJugador(1, 0);
        }
    }

    // ===== Dibujo ===== (sin cambios)
    void Dibujar(Graphics^ g) {
        Color fondo = (tramoActual == Tramo::Uno)
            ? Color::SkyBlue
            : (tramoActual == Tramo::Dos)
            ? Color::LightGreen
            : Color::LightCoral;

        g->Clear(fondo);

        int lados = jugadorPrincipal->Lados;
        cli::array<Point>^ puntos = gcnew cli::array<Point>(lados);

        float radio = 40.0f + (lados - 3) * 3.0f;
        const float PI2 = 6.28318530718f;
        float anguloInicial = -1.5708f;

        for (int i = 0; i < lados; i++) {
            float ang = anguloInicial + i * PI2 / lados;
            puntos[i] = Point((int)(x + radio * cos(ang)), (int)(y + radio * sin(ang)));
        }

        SolidBrush^ brush = gcnew SolidBrush(colorJugador);
        Pen^ pen = gcnew Pen(Color::White, 5);

        g->FillPolygon(brush, puntos);
        g->DrawPolygon(pen, puntos);

        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        RectangleF textRect = RectangleF(x - radio, y - radio, radio * 2, radio * 2);

        g->DrawString(Convert::ToString(jugadorPrincipal->valor),
            gcnew System::Drawing::Font(L"Arial", 20, FontStyle::Bold),
            Brushes::Black, textRect, sf);

        delete brush;
        delete pen;
        delete sf;

        for each (Figura ^ f in powers) {
            f->Dibujar(g, 20, 60, 60, 60);
        }
    }

    // ===== Clase interna JugadorInfo ===== (sin cambios)
    ref class JugadorInfo {
    private:
        ControladoraPolidash^ refCtrl;
    public:
        JugadorInfo(ControladoraPolidash^ c) { refCtrl = c; }
        int getLados() { return refCtrl->jugadorPrincipal->Lados; }
        int getNumero() { return refCtrl->jugadorPrincipal->valor; }
        int getSumaAngulos() { return (refCtrl->jugadorPrincipal->Lados - 2) * 180; }
        int getVelocidad() { return (int)std::sqrt(refCtrl->vx * refCtrl->vx + refCtrl->vy * refCtrl->vy); }
        property Color color { Color get() { return refCtrl->colorJugador; } }
    };

private:
    JugadorInfo^ jugadorInfo;

public:
    property JugadorInfo^ Jugador {
        JugadorInfo^ get() {
            if (jugadorInfo == nullptr) jugadorInfo = gcnew JugadorInfo(this);
            return jugadorInfo;
        }
    }

    property bool Gano { bool get() { return gano; } }
    property bool Termino { bool get() { return termino; } }
};