#ifndef JUGADOR_H
#define JUGADOR_H
#include "raylib.h"

class Jugador {

private:

	int estado = 0;


	float acumulador_tiempo = 0.0f;
	float escala = 3.0f;

	Rectangle hitbox_jugador;
	Rectangle frame_recorte;

	Texture2D textura_personaje;

public:
	
	int vidas;
	bool muerto;
	
	Vector2 posicion;

	float angulo;
	float potencia;
	float pi = 3.141592;

	Jugador();
	Jugador(float x, float y, Texture2D textura);

	void actualizar_salida();
	void dibujar();
	void actualizar_hitbox();
	
	Rectangle hitbox();

	bool esta_muerto();

	float limite(float valor, float minimo, float mayor);

	int perder_vidas();
	int reinincio_vidas();

};

#endif

