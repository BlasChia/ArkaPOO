#pragma once
#include "raylib.h"
#include "Constantes.h"
#include "Jugador.h"
#include "Proyectil.h"
#include "Bloque.h"
#include "Bloque1HP.h"
#include "Bloque3HP.h"
#include "BloqueIndest.h"

const char* const Nivel1[filasBloques] = {

    "1331111331",
    "1111001111",
    "3311111133",
    "0111111110",
    "1111111111"

};

class Juego {

private:

    Jugador jugador;
    
    Proyectil* proyectiles[maxProyectiles];
    Bloque* bloques[maxBloques];
    int puntaje;
    int estado;

    void Inicializar() {

        for (int i = 0; i < maxProyectiles; i++) {

            delete proyectiles[i];
            proyectiles[i] = nullptr;

        }

        for (int i = 0; i < maxBloques; i++) {

            delete bloques[i];
            bloques[i] = nullptr;

        }

        jugador = Jugador();
        puntaje = 0;
        CreacionNivel();
        NuevoProyectil();
        estado = estJugando;

    }

    bool HayBloques() {

        for (int i = 0; i < maxBloques; i++)
            if (bloques[i] != nullptr && bloques[i]->EsDestructible()) return true;
        return false;

    }

    void CreacionNivel() {

        float anchoTotal = columBloques * anchoBloque + (columBloques - 1) * distEntreBloques;
        float xInicial = (anchoP - anchoTotal) / 2;
        float yInicial = 60;

        for (int fila = 0; fila < filasBloques; fila++) {

            for (int colum = 0; colum < columBloques; colum++) {

                float xBloque = xInicial + colum * (anchoBloque + distEntreBloques);
                float yBloque = yInicial + fila * (altoBloque + distEntreBloques);
                int i = fila * columBloques + colum;

                switch (Nivel1[fila][colum]) {

                    case '1': bloques[i] = new Bloque1HP(xBloque, yBloque); 
                    break;
                    case '3': bloques[i] = new Bloque3HP(xBloque, yBloque);
                    break;
                    case '0': bloques[i] = new BloqueIndest(xBloque, yBloque);
                    break;
                    default: bloques[i] = nullptr;
                    break;
                     
                }

            }

        }

    }

    void ImpactoProyConBloques(Proyectil* proy) {

        for (int i = 0; i < maxBloques; i++) {

            if (bloques[i] == nullptr) continue;
            if (!proy->ImpactaCon(bloques[i]->ObtRectangulo())) continue;

            proy->ReboteEnBloque(bloques[i]->ObtRectangulo());
            bloques[i]->EsImpactado();

            if (!bloques[i]->Activo()) {

                puntaje += bloques[i]->ObtPuntos();
                delete bloques[i];
                bloques[i] = nullptr;

            }

            return;

        }

    }

    int CantProyectiles() {

        int cantidad = 0;
        for (int i = 0; i < maxProyectiles; i++)
            if (proyectiles[i] != nullptr) cantidad++;
        return cantidad;

    }

    void ActualizarJuego() {

        if (IsKeyPressed(KEY_SPACE)) NuevoProyectil();

        jugador.Actualizar();

        for (int i = 0; i < maxProyectiles; i++) {

            Proyectil* proy = proyectiles[i];
            if (proy == nullptr) continue;

            proy->Actualizar();

            if (proy->ImpactaCon(jugador.ObtRectangulo()))
                proy->ReboteEnJugador(jugador.ObtRectangulo());

            ImpactoProyConBloques(proy);

            if (!proy->Activo()) {

                delete proy;
                proyectiles[i] = nullptr;

            }

        }

        if (CantProyectiles() == 0) estado = estDerrota;

        else if (!HayBloques()) estado = estVictoria;

    }

    void DibujarJuego() {

        jugador.Dibujar();

        for (int i = 0; i < maxProyectiles; i++)
            if (proyectiles[i] != nullptr) proyectiles[i]->Dibujar();
        
        for (int i = 0; i < maxBloques; i++)
            if (bloques[i] != nullptr) bloques[i]->Dibujar();
        
        DrawText(TextFormat("Puntos: %d", puntaje), 10, 10, 20, WHITE);

    }

    void DibujarPantFinal() {

        const char* titulo = "Derrota";
        Color color = RED;
        if (estado == estVictoria) {

            titulo = "Victoria";
            color = GREEN;

        }

        DrawText(titulo, (anchoP - MeasureText(titulo, 60)) / 2, 200, 60, color);
        DrawText(TextFormat("Puntos: %d", puntaje), 330, 300, 30, WHITE);
        DrawText("Presiona R Para Reiniciar", 250, 380, 25, LIGHTGRAY);

    }

public:

    Juego() {

        for (int i = 0; i < maxProyectiles; i++) proyectiles[i] = nullptr;
        for (int i = 0; i < maxBloques; i++) bloques[i] = nullptr;
        Inicializar();

    }

    ~Juego() {

        for (int i = 0; i < maxProyectiles; i++) delete proyectiles[i];
        for (int i = 0; i < maxBloques; i++) delete bloques[i];

    }

    void Actualizar() {

        if (estado == estJugando) ActualizarJuego();

        else if (IsKeyPressed(KEY_R)) Inicializar();

    }

    void Dibujar() {

        BeginDrawing();
        ClearBackground(BLACK);
        if (estado == estJugando) DibujarJuego();
        else DibujarPantFinal();
        EndDrawing();

    }

    void NuevoProyectil() {

        Rectangle rectJugador = jugador.ObtRectangulo();
        for (int i = 0; i < maxProyectiles; i++) {

            if (proyectiles[i] == nullptr) {

                float apertura = (float)GetRandomValue(-50, 50);
                proyectiles[i] = new Proyectil(rectJugador.x + rectJugador.width / 2, rectJugador.y - radioProyectil - 1, apertura);
                return;

            }

        }

    }

};