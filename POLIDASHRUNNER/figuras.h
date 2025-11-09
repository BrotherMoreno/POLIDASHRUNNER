#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
using namespace System::Drawing;
using namespace System::Collections::Generic;

public enum class TipoFigura { Circulo, Cuadrado, Triangulo, Pentagono, Hexagono, Heptagono, Octogono, Nonagono, Decagono }; // Añadidos más tipos de figura
public enum class NivelFigura { Nivel1 = 1, Nivel2, Nivel3, Nivel4, Nivel5, Nivel6, Nivel7, Nivel8, Nivel9, Nivel10 }; // Ajustado para 10 niveles

public ref class Figura abstract
{
public:
    int columna, fila;
    int valor;
    TipoFigura tipo;
    NivelFigura nivel; // Nivel ahora representa la cantidad de lados también
    Color color;

    Figura(int col, int fil, int val, TipoFigura t, NivelFigura n, Color clr)
        : columna(col), fila(fil), valor(val), tipo(t), nivel(n), color(clr) {
    }

    // Método para obtener el número de lados basado en el tipo
    int GetLadosPorTipo() {
        switch (tipo) {
        case TipoFigura::Triangulo: return 3;
        case TipoFigura::Cuadrado: return 4;
        case TipoFigura::Pentagono: return 5;
        case TipoFigura::Hexagono: return 6;
        case TipoFigura::Heptagono: return 7;
        case TipoFigura::Octogono: return 8;
        case TipoFigura::Nonagono: return 9;
        case TipoFigura::Decagono: return 10;
        case TipoFigura::Circulo: return 0; // Circulo no tiene lados definidos, se maneja aparte
        default: return 0;
        }
    }

    virtual void Dibujar(Graphics^ g, int origenX, int origenY, int anchoCelda, int altoCelda) abstract;
    // virtual bool EsMismoTipo(Figura^ otra) { return tipo == otra->tipo && color.ToArgb() == otra->color.ToArgb() && nivel == otra->nivel; } // Esto no se usará así
};

// --- Clases para Power-ups (Circulo, Cuadrado, Triangulo) ---
// Usaremos estas como power-ups, el jugador será un polígono genérico
public ref class PowerCirculo : public Figura
{
public:
    PowerCirculo(int col, int fil, int val, NivelFigura n, Color clr)
        : Figura(col, fil, val, TipoFigura::Circulo, n, clr) {
    }

    virtual void Dibujar(Graphics^ g, int origenX, int origenY, int anchoCelda, int altoCelda) override
    {
        int x = origenX + columna * anchoCelda;
        int y = origenY + fila * altoCelda;
        int tam = (int)nivel * 10 + 20; // Tamaño basado en el nivel (10-60)
        int cx = x + anchoCelda / 2;
        int cy = y + altoCelda / 2;

        Pen^ lapiz = gcnew Pen(Color::Black, 2); // Borde negro para los power-ups
        SolidBrush^ pincel = gcnew SolidBrush(color);

        g->FillEllipse(pincel, cx - tam / 2, cy - tam / 2, tam, tam);
        g->DrawEllipse(lapiz, cx - tam / 2, cy - tam / 2, tam, tam);

        // Valor
        System::Drawing::Font^ fuente = gcnew System::Drawing::Font("Arial", 14, FontStyle::Bold);
        SolidBrush^ pincelTexto = gcnew SolidBrush(Color::White); // Texto blanco
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        g->DrawString(valor.ToString(), fuente, pincelTexto, RectangleF(cx - tam / 2, cy - tam / 2, tam, tam), sf);

        // Liberar recursos de dibujo
        delete lapiz;
        delete pincel;
        delete fuente;
        delete pincelTexto;
        delete sf;
    }
};

public ref class PowerCuadrado : public Figura
{
public:
    PowerCuadrado(int col, int fil, int val, NivelFigura n, Color clr)
        : Figura(col, fil, val, TipoFigura::Cuadrado, n, clr) {
    }

    virtual void Dibujar(Graphics^ g, int origenX, int origenY, int anchoCelda, int altoCelda) override
    {
        int x = origenX + columna * anchoCelda;
        int y = origenY + fila * altoCelda;
        int tam = (int)nivel * 10 + 20;
        int cx = x + anchoCelda / 2;
        int cy = y + altoCelda / 2;

        Pen^ lapiz = gcnew Pen(Color::Black, 2);
        SolidBrush^ pincel = gcnew SolidBrush(color);

        g->FillRectangle(pincel, cx - tam / 2, cy - tam / 2, tam, tam);
        g->DrawRectangle(lapiz, cx - tam / 2, cy - tam / 2, tam, tam);

        System::Drawing::Font^ fuente = gcnew System::Drawing::Font("Arial", 14, FontStyle::Bold);
        SolidBrush^ pincelTexto = gcnew SolidBrush(Color::White);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        g->DrawString(valor.ToString(), fuente, pincelTexto, RectangleF(cx - tam / 2, cy - tam / 2, tam, tam), sf);

        // Liberar recursos de dibujo
        delete lapiz;
        delete pincel;
        delete fuente;
        delete pincelTexto;
        delete sf;
    }
};

public ref class PowerTriangulo : public Figura
{
public:
    PowerTriangulo(int col, int fil, int val, NivelFigura n, Color clr)
        : Figura(col, fil, val, TipoFigura::Triangulo, n, clr) {
    }

    virtual void Dibujar(Graphics^ g, int origenX, int origenY, int anchoCelda, int altoCelda) override
    {
        int x = origenX + columna * anchoCelda;
        int y = origenY + fila * altoCelda;
        int tam = (int)nivel * 10 + 20;
        int cx = x + anchoCelda / 2;
        int cy = y + altoCelda / 2;

        Pen^ lapiz = gcnew Pen(Color::Black, 2);
        SolidBrush^ pincel = gcnew SolidBrush(color);

        array<Point>^ puntos = gcnew array<Point>{
            Point(cx, cy - tam / 2),
                Point(cx - tam / 2, cy + tam / 2),
                Point(cx + tam / 2, cy + tam / 2)
        };
        g->FillPolygon(pincel, puntos);
        g->DrawPolygon(lapiz, puntos);

        System::Drawing::Font^ fuente = gcnew System::Drawing::Font("Arial", 14, FontStyle::Bold);
        SolidBrush^ pincelTexto = gcnew SolidBrush(Color::White);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        g->DrawString(valor.ToString(), fuente, pincelTexto, RectangleF(cx - tam / 2, cy - tam / 2 + 5, tam, tam), sf); // Ajuste vertical

        // Liberar recursos de dibujo
        delete lapiz;
        delete pincel;
        delete fuente;
        delete pincelTexto;
        delete sf;
    }
};

// --- Clase para el Jugador (Polígono Genérico) ---
public ref class PoligonoJugador : public Figura
{
private:
    int numLados;

public:
    PoligonoJugador(int col, int fil, int val, int ladosIniciales, Color clr)
        : Figura(col, fil, val, TipoFigura::Triangulo, NivelFigura::Nivel1, clr) {
        numLados = ladosIniciales;
        ActualizarTipoNivelPorLados();
    }

    // Propiedad para acceder y modificar el número de lados
    property int Lados {
        int get() { return numLados; }
        void set(int value) {
            numLados = System::Math::Max(3, System::Math::Min(10, value)); // Rango de 3 a 10 lados
            ActualizarTipoNivelPorLados();
        }
    }

    // Propiedad para acceder al valor (número central) del jugador
    property int valor {
        int get() { return Figura::valor; }
        void set(int value) { Figura::valor = value; }
    }

    // Métodos para el minimapa
    int getLados() { return Lados; }
    int getNumero() { return valor; }
    int getSumaAngulos() { return (Lados - 2) * 180; }
    // No hay un getVelocidad aquí, la velocidad es de la controladora.

    // Actualiza el TipoFigura y NivelFigura según el número de lados
    void ActualizarTipoNivelPorLados() {
        switch (numLados) {
        case 3: tipo = TipoFigura::Triangulo; nivel = NivelFigura::Nivel1; break;
        case 4: tipo = TipoFigura::Cuadrado; nivel = NivelFigura::Nivel2; break;
        case 5: tipo = TipoFigura::Pentagono; nivel = NivelFigura::Nivel3; break;
        case 6: tipo = TipoFigura::Hexagono; nivel = NivelFigura::Nivel4; break;
        case 7: tipo = TipoFigura::Heptagono; nivel = NivelFigura::Nivel5; break;
        case 8: tipo = TipoFigura::Octogono; nivel = NivelFigura::Nivel6; break;
        case 9: tipo = TipoFigura::Nonagono; nivel = NivelFigura::Nivel7; break;
        case 10: tipo = TipoFigura::Decagono; nivel = NivelFigura::Nivel8; break; // Nivel 8-10 para decágono
        default: tipo = TipoFigura::Triangulo; nivel = NivelFigura::Nivel1; break; // Fallback
        }
    }

    virtual void Dibujar(Graphics^ g, int origenX, int origenY, int anchoCelda, int altoCelda) override
    {
        // El jugador se dibuja en ControladoraPolidash directamente,
        // esta clase solo almacena sus propiedades.
        // El método Dibujar de aquí no se usará.
    }
};