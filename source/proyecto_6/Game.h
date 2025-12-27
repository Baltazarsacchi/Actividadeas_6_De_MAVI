#ifndef GAME_H
#define GAME_H
#include "raylib.h"
#include <iostream>
#include <vector>
#include "Disparo.h"
#include "Jugador.h"
#include "Enemigo.h"




class Game{

public:

	int vidas_maximas;

	float ancho = 800.0f;
	float alto = 600.0f;
	float punto;

	float tiempo_enemigo;
	float tiempo_disparo;
	float limite_enemigo;
	float ancho_frame;
	float alto_frame;

	Texture2D textura_jugador;
	Texture2D textura_enemigos;
	Texture2D textura_disparo;
	Texture2D textura_vida;
	Texture2D textura_vida_vacia;
	Texture2D textura_fondo;
	Texture2D textura_circular;

	Jugador jugador;
	Disparo	disparo;

	std::vector<Disparo> disparos;
	std::vector<Enemigo> enemigos;

	void iniciar_juego();
	void actualizar();
	void dibujar();
	void cierre();

};



#endif
