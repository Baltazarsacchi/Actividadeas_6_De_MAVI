#include "disparo.h"
#include "raylib.h"
#include <cmath>


Disparo::Disparo(float angulo, float potencia, Texture2D disparo, Vector2 origen) {
	pos = origen;
	activo = true;

	textura_disparo = disparo;
	
	velocidad.x = potencia * cosf(angulo);
	velocidad.y = -potencia * sinf(angulo);

	angulo_bala = angulo_disparo(-velocidad.y,velocidad.x);

	hitbox_disparo = { pos.x,pos.y,10.0f,20.0f };
}

float Disparo::angulo_disparo(float y, float x) {

	float r = y / x;
	return r / (1.0f + 0.28f * r * r);
}

void Disparo::movimiento(float tiempo) {

	if (!activo) { return; }

	velocidad.y += gravedad * tiempo;

	pos.x += velocidad.x * tiempo;
	pos.y += velocidad.y * tiempo;
	
	actualizar_hitbox();
	
	if (pos.x >800.0f||pos.y>600||pos.x<0.0f||pos.y<0.0f) {
		
		activo = false;
	}
}
void Disparo::dibujar() {
	
	if (!activo) { return; }

	Rectangle base = { 0.0f,0.0f,(float)textura_disparo.width,(float)textura_disparo.height };
	Rectangle destino = { pos.x, pos.y, textura_disparo.width * 1.75f,	textura_disparo.height * 1.75f };

	Vector2 origen = { destino.width / 2, destino.height / 2 };

	DrawTexturePro(textura_disparo, base, destino, origen, angulo_bala, WHITE);

}

void Disparo::actualizar_hitbox() {
	hitbox_disparo.x = pos.x;
	hitbox_disparo.y = pos.y;
	hitbox_disparo.width = 10;
	hitbox_disparo.height = 20;
}


Rectangle Disparo::hitbox() {

	if(!activo) {
		hitbox_disparo = { 0.0f,0.0f,0.0f,0.0f };
	}

	return hitbox_disparo;
}

Disparo::Disparo() {
	velocidad = { 0.0f , 0.0f };
	pos = { 0.0f,0.0f };
	hitbox_disparo = {0.0f,0.0f,0.0f,0.0f};
	activo = false;
}