#include "utils.h"
#include "csv.h"
#include "dibujos.h"
#include "pokedex.h"
#include "hash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define OPCION_BUSCAR 1
#define OPCION_MOSTRAR 2
#define OPCION_INVALIDA -1
#define MAX_COLUMNAS 5
#define MAX_NOMBRE_ARCHIVO 300
#define MAX_LETRAS 50
#define ERROR -1
#define CAPACIDAD_INICIAL 3
#define DATOS_POKEMON 1
#define ENCONTRADO 1

bool imprimir_pokemon(char *clave, void *valor, void *extra)
{
	(void)clave;
	(void)extra;
	struct pokemon *p = (struct pokemon *)valor;
	const char *color;
	const char *color_resto;
	switch (p->tipo) {
	case TIPO_FUEGO:
		color = ROJO_CHILLON;
		color_resto = ROJO;
		break;
	case TIPO_ELECTRICO:
		color = AMARILLO_CHILLON;
		color_resto = AMARILLO;
		break;
	case TIPO_PLANTA:
		color = VERDE_CHILLON;
		color_resto = VERDE;
		break;
	case TIPO_AGUA:
		color = AZUL_CHILLON;
		color_resto = AZUL;
		break;
	case TIPO_LUCHA:
		color = VIOLETA_CHILLON;
		color_resto = VIOLETA;
		break;
	case TIPO_ROCA:
		color = CYAN_CHILLON;
		color_resto = CYAN;
		break;
	case TIPO_NORMAL:
		color = GRIS_CHILLON;
		color_resto = GRIS;
	default:
		color = GRIS_CHILLON;
		color_resto = GRIS;
		break;
	}
	printf("\n\t\t\t\t\t%sNombre:" COLOR_RESET " %s%-20s" COLOR_RESET,
	       color_resto, color, p->nombre);
	printf("\t\t%sTipo: " COLOR_RESET "%s%-2c" COLOR_RESET, color_resto,
	       color, p->tipo);
	printf("%s\t\tFuerza:" COLOR_RESET " %s%2d" COLOR_RESET, color_resto,
	       color, p->fuerza);
	printf("\t\t%sDestreza: " COLOR_RESET "%s%2d" COLOR_RESET, color_resto,
	       color, p->destreza);
	printf("\t\t%sResistencia:" COLOR_RESET " %s%2d\n" COLOR_RESET,
	       color_resto, color, p->resistencia);
	return true;
}

bool parsear_a_entero(const char *string, void *ctx)
{
	return sscanf(string, "%d", (int *)ctx) == 1;
}

bool parsear_a_str(const char *str, void *ctx)
{
	if (strlen(str) >= MAX_LETRAS)
		return false;
	char **destino = (char **)ctx;
	*destino = malloc(strlen(str) + 1);
	if (!*destino)
		return false;
	strcpy(*destino, str);
	return true;
}

bool parsear_a_char(const char *str, void *ctx)
{
	if (!str || str[0] == '\0')
		return false;
	*(char *)ctx = str[0];
	return true;
}

void destructor(void *elemento)
{
	if (elemento) {
		struct pokemon *poke = (struct pokemon *)elemento;
		free(poke->nombre);
		free(poke);
	}
}

void cargar_pokedex(struct archivo_csv *archivo, hash_t *pokedex)
{
	bool (*funciones[MAX_COLUMNAS])(const char *, void *) = {
		parsear_a_str, parsear_a_char, parsear_a_entero,
		parsear_a_entero, parsear_a_entero
	};
	char *nombre = NULL;
	char tipo = '\0';
	int fuerza = 0, destreza = 0, resistencia = 0;
	void *punteros[MAX_COLUMNAS] = { &nombre, &tipo, &fuerza, &destreza,
					 &resistencia };
	while (leer_linea_csv(archivo, MAX_COLUMNAS, funciones, punteros) ==
	       MAX_COLUMNAS) {
		struct pokemon *nuevo_pokemon = malloc(sizeof(struct pokemon));
		if (nuevo_pokemon) {
			nuevo_pokemon->nombre = nombre;
			nuevo_pokemon->tipo = tipo;
			nuevo_pokemon->fuerza = fuerza;
			nuevo_pokemon->destreza = destreza;
			nuevo_pokemon->resistencia = resistencia;
			bool resultado = hash_insertar(pokedex,
						       nuevo_pokemon->nombre,
						       nuevo_pokemon, NULL);
			if (!resultado) {
				destructor(nuevo_pokemon);
			}
			nombre = NULL;
		} else {
			free(nombre);
		}
	}
}

void listar_pokemones(hash_t *pokedex)
{
	printf("\033[H\033[J");
	cargar_pokedex_animacion();
	printf("\033[H\033[J");
	hash_iterar(pokedex, imprimir_pokemon, NULL);
}

bool imprimir_pokemon_busqueda(char *clave, void *valor, void *extra)
{
	struct pokemon *p = (struct pokemon *)valor;
	return imprimir_pokemon(clave, p, extra);
}

void buscar_pokemon(hash_t *pokedex)
{
	char poke_buscado[MAX_LETRAS];
	printf(VERDE_CHILLON "ingrese Pokemon: " COLOR_RESET);

	int resultado_scanf = scanf("%s", poke_buscado);
	if (resultado_scanf != OPCION_BUSCAR) {
		printf("error al leer el nombre del pokemon\n");
		return;
	}
	struct pokemon *p_encontrado =
		(struct pokemon *)hash_buscar(pokedex, poke_buscado);
	if (p_encontrado) {
		animacion_pokeball();
		printf("\033[H\033[J");
		imprimir_pokemon_busqueda(poke_buscado, p_encontrado, NULL);
	} else {
		printf(ROJO_CHILLON
		       "ese pokemon no esta en la pokedex\n" COLOR_RESET);
	}
}

int pedir_opcion()
{
	int opcion = OPCION_INVALIDA;
	printf(VERDE_CHILLON "\nelige una opcion:\n" COLOR_RESET);
	printf(VERDE
	       "\t\t\t\t1. buscar un pokemon \t\t\t\t2. mostrar pokedex completa\n\n" COLOR_RESET);
	int resultado_scanf = scanf("%d", &opcion);
	if (resultado_scanf != 1) {
		printf("error al leer la opcion\n");
		return OPCION_INVALIDA;
	}
	return opcion;
}
