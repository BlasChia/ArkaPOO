#pragma once
#include "ElementoBase.h"
#include "Constantes.h"

class Juego;

class Bonus : public ElementoBase {

public:

    Bonus(float xCentro, float yCentro) : ElementoBase(xCentro -20, yCentro - 8, 40, 16) {

    }

    void Actualizar() override {

        y += velBonus * GetFrameTime();
        if (y > altoP) Desactivar();

    }

    virtual void Aplicar(Juego* juego) = 0;

};