#include "Enemigo.h"
#include "raylib.h"

Enemigo::Enemigo(float limite_ancho, float limite_altura, Texture2D textura,Texture2D tex_cir) {
	
	textura_enemigo = textura;
	textura_enemigo_2 = tex_cir;
	vivo = true;
	
	ancho_frame = (float)textura_enemigo.width / 12;
	alto_frame = (float)textura_enemigo.height;
	
	ancho_circular = (float)textura_enemigo_2.width;
	alto_circular = (float)textura_enemigo_2.height;

	tiempo_maximo = 10.0f;

	this ->limite_ancho = limite_ancho;
	this->limite_altura = limite_altura;

	posicion = { 0.0f,0.0f };

	hitbox_enemigo = { posicion.x, posicion.y, (float)textura_enemigo.width / 12, (float)textura_enemigo.height };

	circulo = false;
	frame_actual = 0;

	lado_spaw(limite_ancho, limite_altura);
	elegir_tipo_movimiento();
	velocidad();
	actualizar_hitbox();
}

void Enemigo::lado_spaw(float ancho, float alto) {
	
	int lado = GetRandomValue(0, 1);
	int valor_y = GetRandomValue(20, alto / 2);
	int valor_x = GetRandomValue(20, ancho - 20);

	
	switch ((LadoSpaw)lado) {

    	case  LadoSpaw::Derecha:
 		
	 	    posicion = { ancho-5.0f, (float)valor_y };
		    limite = 0.0f;
		    posicion_spaw = LadoSpaw::Derecha;


		break;
	
    	case LadoSpaw::Arriba:
	    	
			posicion = { (float)valor_x, 0.0f};
			limite = alto;
			posicion_spaw = LadoSpaw::Arriba;
		
		break;
	}
}

void Enemigo::elegir_tipo_movimiento() {
	
	int eleccion = GetRandomValue(0, 1);

	switch (posicion_spaw) {

		case LadoSpaw::Derecha:


			if (eleccion == 0) {
				tipo_enemigo = TipoEnemigo::TIPO_LINEAL;
			}
			else if (eleccion == 1) {
				tipo_enemigo = TipoEnemigo::TIPO_ACELERADO;
			}
			
			break;

		case LadoSpaw::Arriba:
			
			if (eleccion == 0) {
				tipo_enemigo = TipoEnemigo::TIPO_CAIDA_LIBRE;
			}
			else if (eleccion == 1) {
				tipo_enemigo = TipoEnemigo::TIPO_REBOTE;
			}

			circulo = true;

			break;
	 }

}

void Enemigo::velocidad() {

	switch (tipo_enemigo) {

	case TIPO_LINEAL:

		if (posicion_spaw == LadoSpaw::Derecha) {

			rapidez = { -250.0f, 0.0f };
			break;

		}
		else if (posicion_spaw == LadoSpaw::Arriba) {
			rapidez = { 0.0f, 250.0f };
		}

		break;

	case TIPO_ACELERADO:

		rapidez = { -250.0f, 0.0f };

		break;

	case TIPO_CAIDA_LIBRE:

		rapidez = { 0.0f, 250.0f };

		break;
	case TIPO_REBOTE:

		rapidez = {0.0f,0.0f};

		break;
	}
}

void Enemigo::movimiento(float tiempo) {
	
	switch (tipo_enemigo) {

	case TIPO_LINEAL:

		posicion.x += rapidez.x * tiempo;
		posicion.y += rapidez.y * tiempo;

		actualizar_hitbox();

		break;

	case TIPO_ACELERADO:

		rapidez.x -= 50.0f * tiempo;

		posicion.x += rapidez.x * tiempo;
		
		actualizar_hitbox();

		break;

	case TIPO_CAIDA_LIBRE:

		rapidez.y += gravedad * tiempo;
		posicion.y += rapidez.y * tiempo;

		break;

	case TIPO_REBOTE:

		rapidez.y += gravedad * tiempo;
		posicion.y += rapidez.y * tiempo;

		if (posicion.y >= limite_altura - alto_frame) {

			posicion.y = limite_altura - alto_frame;
			rapidez.y *= -0.7f;
		}

		tiempo_vida += tiempo;
		if (tiempo_vida > tiempo_maximo) {
			vivo = false;
		}

		break;

	}

}

bool Enemigo::fuera_de_pantalla() {
	
	if (  posicion.x <= ancho_frame || posicion.y>= limite_altura+alto_circular) {
		return true;
	}
	else {
		return false;
	}
}

void Enemigo::actualizar_hitbox() {
	
	if (circulo) { return;  }
	
	hitbox_enemigo.x = posicion.x;
	hitbox_enemigo.y = posicion.y;
	hitbox_enemigo.width = ancho_frame * 2.0f;
	hitbox_enemigo.height = alto_frame * 2.0f;
}
Rectangle Enemigo::hitbox() {
	return hitbox_enemigo;
}
void Enemigo::dibujar() {
	
	if (!circulo) {
		
		frame_recorte = { (float)frame_actual * ancho_frame,0.0f,ancho_frame,alto_frame };

		Rectangle destino = { posicion.x,posicion.y,ancho_frame * 2.0f, alto_frame * 2.0f };

		Vector2 origen = { 0.0f, 0.0f };
		DrawTexturePro(textura_enemigo, frame_recorte, destino, origen, 0.0f, WHITE);

	}
	else {

		DrawTexture(textura_enemigo_2,posicion.x,posicion.y,WHITE);

	}

}

void Enemigo::animacion(float tiempo) {
	

	int inicio = 1;
	int fin = 4;

	acumulador_tiempo += tiempo;

	if (acumulador_tiempo >= tiempo_frame) { // Cambio de frame si el tiempo acumulado supera el tiempo por frame
		acumulador_tiempo = 0.0f;
		frame_actual++;
		if (frame_actual < inicio || frame_actual > fin) {
			frame_actual = inicio;
		}
	}

	frame_recorte.x = (float)(frame_actual * ancho_frame);// Actualizo la posicion del frame en el sprite sheet

}

Vector2 Enemigo::centro() {

	return { posicion.x + ancho_circular / 2,posicion.y + alto_circular / 2 };

}

float Enemigo::radio() {

	return ancho_circular / 2;
}

bool Enemigo::es_circular() {
	return circulo;
}

