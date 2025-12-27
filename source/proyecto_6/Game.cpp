#include "Game.h"
#include "raylib.h"
#include <iostream>
#include <vector>
#include "Disparo.h"
#include "Jugador.h"
#include "Enemigo.h"


void Game::iniciar_juego() {
	
    InitWindow(ancho, alto, "Proyecto 6 - Disparos y Enemigos");
	SetTargetFPS(60);
	
	textura_jugador = LoadTexture("../sprite/personaje.png");
	textura_enemigos = LoadTexture("../sprite/enemigos.png");
	textura_disparo = LoadTexture("../sprite/disparo.png");
	textura_vida = LoadTexture("../sprite/Vida_llena.png");
	textura_vida_vacia = LoadTexture("../sprite/Vida_vacio.png");
	textura_fondo = LoadTexture("../sprite/fondo.png");
	textura_circular = LoadTexture("../sprite/football.png");
	
	jugador = Jugador((float)20.0f, (float)alto - 100, textura_jugador);

	vidas_maximas = jugador.vidas;
	punto = 0;
	tiempo_enemigo = 0.0f;
	tiempo_disparo = 0.0f;


}
void Game::actualizar() {

	float tiempo = GetFrameTime();
	tiempo_disparo += tiempo;
	tiempo_enemigo += tiempo;

	if (jugador.vidas != 0) {

		if ((IsKeyPressed(KEY_SPACE)) && tiempo_disparo > 0.2f) {

			tiempo_disparo = 0.0f;

			Vector2 origen = { jugador.posicion.x + 25.0f , jugador.posicion.y};

			disparos.push_back(Disparo(jugador.angulo, jugador.potencia, textura_disparo, origen));

		}

		if (tiempo_enemigo >= 1.5f) {

			enemigos.push_back(Enemigo((float)ancho, (float)alto, textura_enemigos, textura_circular));

			tiempo_enemigo = 0.0f;

		}

		jugador.actualizar_salida();


		for (int l = 0; l < disparos.size(); l++) {

			disparos[l].movimiento(tiempo);

		}

		for (size_t i = 0; i < enemigos.size(); i++) {
			if (enemigos[i].vivo) {

				enemigos[i].movimiento(tiempo);
				enemigos[i].animacion(tiempo);

			}
		}

		for (int j = 0; j < enemigos.size(); j++) {
			for (int h = 0; h < disparos.size(); h++) {
				
				if (!enemigos[j].es_circular()) {
					
					if (CheckCollisionRecs(disparos[h].hitbox(), enemigos[j].hitbox())) {
						enemigos[j].vivo = false;
						disparos[h].activo = false;
						punto += 25;
						break;
					}
				}
				else {

					if (CheckCollisionCircleRec(enemigos[j].centro(), enemigos[j].radio(), disparos[h].hitbox())) {

						enemigos[j].vivo = false;
						disparos[h].activo = false;
						punto += 25;
						break;
					}


				}



			}

		}

		for (int r = enemigos.size() - 1; r >= 0; r--) {

			if (!enemigos[r].vivo) {
				enemigos.erase(enemigos.begin() + r);

			}
			else if (enemigos[r].fuera_de_pantalla()) {

				jugador.perder_vidas();
				enemigos.erase(enemigos.begin() + r);

			}



		}

	}
	if (IsKeyPressed(KEY_R)) {
		jugador.reinincio_vidas();
		punto = 0.0f;
		enemigos.clear();
		disparos.clear();
		vidas_maximas = jugador.vidas;
	}

}



void Game::dibujar() {
	BeginDrawing();
	ClearBackground(RAYWHITE);
	float x = textura_jugador.width;
	
	if (jugador.vidas != 0) {

		DrawTextureEx(textura_fondo, { 0.0f,0.0f }, 0.0f, 1.0f, WHITE);

		for (int m = 0; m < vidas_maximas; m++) {

			Texture2D textura_vida_actual = m < jugador.vidas ? textura_vida : textura_vida_vacia;
			DrawText("Vidas:", 10, alto - 20.0f, 20, BLACK);
			DrawTextureEx(textura_vida_actual, { 70.0f + m * (textura_vida_actual.width + 5), alto - 25.0f }, 0.0f, 1.5f, WHITE);

		}

		jugador.dibujar();

		for (int u = 0; u < disparos.size(); u++) {

			disparos[u].dibujar();

		}

		for (size_t i = 0; i < enemigos.size(); i++) {
			if (enemigos[i].vivo) {
				enemigos[i].dibujar();
			}
		}
		DrawText(TextFormat("Puntos %.0f", punto), ancho - 125.0f, alto - 20.0f, 20, BLACK);
	}
	else {

		ClearBackground(BLACK);
		DrawText("GAME OVER", (ancho / 2) - 100, alto / 2 - 50, 40, RED);
		DrawText(TextFormat("Puntos finales: %.0f", punto), (ancho / 2) - 100, alto / 2, 20, WHITE);
		DrawText("Presiona R para reiniciar", (ancho / 2) - 100, alto / 2 + 30, 20, WHITE);
		
	}
	EndDrawing();
}

void Game::cierre() {

	UnloadTexture(textura_vida);
	UnloadTexture(textura_circular);
	UnloadTexture(textura_disparo);
	UnloadTexture(textura_enemigos);
	UnloadTexture(textura_fondo);
	UnloadTexture(textura_jugador);
	UnloadTexture(textura_vida_vacia);
	CloseWindow();
}