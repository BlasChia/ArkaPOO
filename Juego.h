#pragma once
#include "raylib.h"
#include "Constantes.h"
#include "Jugador.h"
#include "Proyectil.h"
#include "Bloque.h"
#include "Bloque1HP.h"
#include "Bloque3HP.h"
#include "BloqueIndest.h"
#include "Bonus.h"
#include "DobleProyBonus.h"

const char* const Nivel1[filasBloques] = {

    "1331111331",
    "11B1001111",
    "3311111133",
    "011B111B10",
    "1111111111"

};

class Juego {

private:

    Jugador jugador;
    Proyectil* proyectiles[maxProyectiles];
    Bloque* bloques[maxBloques];
    int puntaje;
    int estado;
    Bonus* bonus[maxBonus];

    void Inicializar() {

        for (int i = 0; i < maxProyectiles; i++) {

            delete proyectiles[i];
            proyectiles[i] = nullptr;

        }

        for (int i = 0; i < maxBloques; i++) {

            delete bloques[i];
            bloques[i] = nullptr;

        }

        for (int i = 0; i < maxBonus; i++) {

            delete bonus[i];
            bonus[i] = nullptr;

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
                    case 'B': bloques[i] = new Bloque1HP(xBloque, yBloque, true);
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
                if (bloques[i]->EsBonus()) {

                    Rectangle rect = bloques[i]->ObtRectangulo();
                    BonusNuevo(rect.x + rect.width / 2, rect.y + rect.height / 2);

                }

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

    void BonusNuevo(float x, float y) {

        for (int i = 0; i < maxBonus; i++) {

            if (bonus[i] == nullptr) {

                bonus[i] = new DobleProyBonus(x, y);
                return;

            }

        }

    }

    void ActualizarJuego() {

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

        for (int i = 0; i < maxBonus; i++) {

            if (bonus[i] == nullptr) continue;

            bonus[i]->Actualizar();

            if (CheckCollisionRecs(bonus[i]->ObtRectangulo(), jugador.ObtRectangulo())) {

                bonus[i]->Aplicar(this);
                bonus[i]->Desactivar();

            }

            if (!bonus[i]->Activo()) {

                delete bonus[i];
                bonus[i] = nullptr;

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
        
        for (int i = 0; i < maxBonus; i++)
            if (bonus[i] != nullptr) bonus[i]->Dibujar();

        DrawText(TextFormat("Puntos: %d", puntaje), 10, 10, 20, WHITE);

    }

    void DibujarInicio() {

        DrawText("ArkaPOO", (anchoP - MeasureText("ArkaPOO", 70)) / 2, 110, 70, SKYBLUE);
        DrawText("Alumno: Blas Ignacio Chiapero", 226, 210, 24, RAYWHITE);
        DrawText("Instrucciones :", 318, 280, 22, YELLOW);
        DrawText("A / D: Movimiento de la Paleta", 246, 315, 20, LIGHTGRAY);
        DrawText("Deberás romper todos los bloques sin dejar caer las pelotas", 85, 345, 20, LIGHTGRAY);
        DrawText("Bloques con Borde Naranja = Bonus Doble", 184, 375, 20, LIGHTGRAY);
        DrawText("Bloques Grises = Indestructibles", 232, 405, 20, LIGHTGRAY);
        DrawText("Comienza al presionar ENTER", 224, 480, 24, GREEN);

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
        DrawText("Presiona R Para Reiniciar", 242, 380, 25, LIGHTGRAY);

    }

public:

    Juego() {

        for (int i = 0; i < maxProyectiles; i++) proyectiles[i] = nullptr;
        for (int i = 0; i < maxBloques; i++) bloques[i] = nullptr;
        for (int i = 0; i < maxBonus; i++) bonus[i] = nullptr;
        Inicializar();
        estado = estInicio;

    }

    ~Juego() {

        for (int i = 0; i < maxProyectiles; i++) delete proyectiles[i];
        for (int i = 0; i < maxBloques; i++) delete bloques[i];
        for (int i = 0; i < maxBonus; i++) delete bonus[i];

    }

    void Actualizar() {

        if (estado == estInicio) {

            if (IsKeyPressed(KEY_ENTER)) estado = estJugando;

        }

        else if (estado == estJugando) ActualizarJuego();

        else if (IsKeyPressed(KEY_R)) Inicializar();

    }

    void Dibujar() {

        BeginDrawing();
        ClearBackground(BLACK);
        if (estado == estInicio) DibujarInicio();
        else if (estado == estJugando) DibujarJuego();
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

void DobleProyBonus::Aplicar(Juego* juego) {

    juego->NuevoProyectil();

}