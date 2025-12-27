#include "jugador.h"
#include <cmath>


Jugador::Jugador(float x, float y, Texture2D textura) {

	posicion = { x, y };
	textura_personaje = textura;

	angulo = 45.0f* (pi/180.0f);
	potencia = 600.0f;

	vidas = 5;
	muerto = false;

}

float Jugador::limite(float valor, float minimo, float maximo) {

	if (valor >= maximo) {

		return maximo;
	}
	else if (valor <= minimo) {

		return minimo;
	}

	return valor;

}

void Jugador::actualizar_salida() {

	if (IsKeyDown(KEY_UP)) {

		angulo += 1.5f * (pi / 180.0f);

	}
	if (IsKeyDown(KEY_DOWN)) {

		angulo -= 1.5f * (pi / 180.0f);
	}
	if (IsKeyDown(KEY_LEFT)) {

		potencia -= 10.0f;
	}
	if (IsKeyDown(KEY_RIGHT)) {

		potencia += 10.0f;
	}

	angulo = limite(angulo, 10.0f * (pi / 180.0f), 80 * (pi / 180.0f));
	potencia = limite(potencia, 200.0f, 1000.0f);
}

void Jugador::dibujar() {

	Rectangle principal = { 0, 0, (float)textura_personaje.width, (float)textura_personaje.height };
	Rectangle destino = { posicion.x, posicion.y, textura_personaje.width * escala, textura_personaje.height * escala };

	Vector2 origen{ (textura_personaje.width * escala) / 2, (textura_personaje.height * escala) / 2 };

	float angulo_grados = -angulo * (180.0f / pi);

	DrawTexturePro(textura_personaje, principal, destino, origen, angulo_grados, WHITE);

	Vector2 punta = { posicion.x + cosf(angulo) * 60,posicion.y - sinf(angulo) * 60, };

	DrawLineV(posicion, punta, RED);

	DrawText(TextFormat("Potencia: %.0f", potencia), 20, 20, 20, DARKBLUE);
	DrawText(TextFormat("Angulo: %.1f deg", -angulo_grados), 20, 50, 20, DARKBLUE);
	
}

Rectangle Jugador::hitbox() {
	hitbox_jugador = { posicion.x,posicion.y,(float)textura_personaje.width*escala,(float)textura_personaje.height*escala};
	return hitbox_jugador;
}

void Jugador::actualizar_hitbox() {
	
	hitbox_jugador.x = posicion.x;
	hitbox_jugador.y = posicion.y;
	hitbox_jugador.width = textura_personaje.width * escala;
	hitbox_jugador.height = textura_personaje.height * escala;

}
Jugador::Jugador() {
	posicion = { 0.0f,0.0f };
	textura_personaje = textura_personaje;
}

bool Jugador::esta_muerto() {
	return muerto;
}

int Jugador::perder_vidas() {
	vidas--;
	if (vidas <= 0) {
		muerto = true;
	}
	return vidas;
}
int Jugador::reinincio_vidas() {
	vidas = 5;
	muerto = false;
	return vidas;
}