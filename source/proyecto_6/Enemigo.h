#ifndef ENEMIGOS_H
#define ENEMIGOS_H
#include "raylib.h"

enum TipoEnemigo {
	TIPO_LINEAL,
	TIPO_ACELERADO,
	TIPO_CAIDA_LIBRE,
	TIPO_REBOTE
};
enum LadoSpaw {

	Arriba,
	Derecha
};

class Enemigo {

private:

	int frame_actual;

	float limite;
	float gravedad = 250.0f;
	float ancho_circular;
	float alto_circular;
	float ancho_frame;
	float alto_frame;
	float limite_ancho;
	float limite_altura;
	float tiempo_frame = 0.2f;
	float acumulador_tiempo = 0.0f;
	float tiempo_vida;
	float tiempo_maximo;

	bool circulo;

	Rectangle frame_recorte;
	
	Vector2 rapidez;

	LadoSpaw posicion_spaw;
	
	TipoEnemigo tipo_enemigo;

	Vector2 posicion;

	Texture2D textura_enemigo;
	Texture2D textura_enemigo_2;

public:

	bool vivo;

	Rectangle hitbox_enemigo;

	Enemigo(float limite_ancho, float limite_altura, Texture2D textura,Texture2D tex_cir);

	void lado_spaw(float ancho, float alto);
	void elegir_tipo_movimiento();
	void movimiento(float tiempo);
	void velocidad();
	void actualizar_hitbox();
	void dibujar();
	void animacion(float tiempo);

	bool fuera_de_pantalla();
	bool es_circular();

	Rectangle hitbox();

	Vector2 centro();

	float radio();

	


};

#endif