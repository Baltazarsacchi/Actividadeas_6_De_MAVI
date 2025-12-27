#include "raylib.h"
#include <iostream>
#include <vector>
#include "Disparo.h"
#include "Jugador.h"
#include "Game.h"
#include "Enemigo.h"


int main()
{
	Game juego;

	juego.iniciar_juego();

	while (!WindowShouldClose()) {
		juego.actualizar();
		juego.dibujar();
	}

	juego.cierre();

	return 0;

}