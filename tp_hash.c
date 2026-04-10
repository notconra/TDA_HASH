#include "src/csv.h"
#include "src/hash.h"
#include "src/dibujos.h"
#include "src/utils.h"
#include "src/aux_tp_hash.h"
#include "src/pokedex.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define OPCION_MOSTRAR 2
#define MAX_NOMBRE_ARCHIVO 300
#define MAX_LETRAS 50
#define ERROR -1
#define CAPACIDAD_INICIAL 3
#define DATOS_POKEMON 1
#define ENCONTRADO 1

int main(int argc, char *argv[])
{
	printf("\033[H\033[J");
	char nombre_archivo[MAX_NOMBRE_ARCHIVO];

	if (argc < 2) {
		printf(VERDE_CHILLON
		       "ingresar nombre del archivo: " COLOR_RESET);
		if (scanf("%s", nombre_archivo) != ENCONTRADO) {
			printf(ROJO_CHILLON
			       "error al leer el nombre del archivo\n" COLOR_RESET);
			return ERROR;
		}
	} else
		strcpy(nombre_archivo, argv[1]);

	struct archivo_csv *archivo = abrir_archivo_csv(nombre_archivo, ';');

	if (!archivo) {
		printf(ROJO_CHILLON "error al abrir el archivo\n" COLOR_RESET);
		return ERROR;
	}

	hash_t *pokedex = hash_crear(CAPACIDAD_INICIAL);
	if (!pokedex)
		return ERROR;
	cargar_pokedex(archivo, pokedex);
	int opcion = pedir_opcion();
	while (opcion != DATOS_POKEMON && opcion != OPCION_MOSTRAR) {
		printf(ROJO_CHILLON
		       "\nno es valido! elegi una opcion correcta\n" COLOR_RESET);
		opcion = pedir_opcion();
	}
	if (opcion == DATOS_POKEMON)
		buscar_pokemon(pokedex);
	else if (opcion == OPCION_MOSTRAR)
		listar_pokemones(pokedex);

	cerrar_archivo_csv(archivo);
	hash_destruir_todo(pokedex, destructor);
	return 0;
}
