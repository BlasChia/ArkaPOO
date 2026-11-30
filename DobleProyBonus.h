#pragma once
#include "Bonus.h"

class DobleProyBonus : public Bonus {

public:

    DobleProyBonus(float xCentro, float yCentro) : Bonus(xCentro, yCentro) {
        
    }

    void Dibujar() override {

        DrawRectangleRec(ObtRectangulo(), GREEN);
        DrawText("x2", (int)x + 12, (int)y + 1, 14, BLACK);

    }

    void Aplicar(Juego* juego) override;
    
};