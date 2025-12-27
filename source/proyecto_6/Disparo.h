#ifndef DISPARO_H
#define DISPARO_H

#include "raylib.h"

class Disparo {

public:

	float gravedad = 600.0f;
	float angulo_bala;
	
	bool activo;

	Rectangle hitbox_disparo;

	Vector2 pos;
	Vector2 velocidad;

	Texture2D textura_disparo;
	
	Disparo();
	Disparo(float angulo,float potencia, Texture2D disparo, Vector2 origen);
	
	float angulo_disparo(float y, float x);

	void movimiento (float tiempo);
	void dibujar();
	void actualizar_hitbox();
	
	Rectangle hitbox();
	
};


#endif