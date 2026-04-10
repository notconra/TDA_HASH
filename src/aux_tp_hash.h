#ifndef AUX_Tp_HASH_H
#define AUX_Tp_HASH_H

#include "hash.h"
#include "pokedex.h"

// pre: la clave del pokemon y el valor asociado son validos
// pos: imprime la informacion del pokemon en la salida estandar
bool imprimir_pokemon(char *clave, void *valor, void *extra);

// pre: el string representa un numero entero valido
// pos: el numero entero se guarda en el contexto ctx
bool parsear_a_entero(const char *string, void *ctx);

// pre: el string es valido y puede ser procesado
// pos: se copia el string al contexto ctx
bool parsear_a_str(const char *str, void *ctx);

// pre: el string contiene un unico caracter valido
// pos:el caracter se guarda en el contexto ctx
bool parsear_a_char(const char *str, void *ctx);

// pre: el puntero elemento no es null
// pos: libera la memoria asociada con elemento
void destructor(void *elemento);

// pre: el archivo CSV es valido y accesible
// pos: los datos del archivo CSV se cargan en la estructura pokedex
void cargar_pokedex(struct archivo_csv *archivo, hash_t *pokedex);

// pre:la pokedx contiene datos
// pos:  Muestra todos los pokemon de la pokedex
void listar_pokemones(hash_t *pokedex);

// pre: la clave y el valor del pokemon son validos
// pos: imprime la informacion del pokemon que coincide con la busqueda
bool imprimir_pokemon_busqueda(char *clave, void *valor, void *extra);

// pre: e: la pokedex esta cargada con datos
// pos: permite buscar un pokemon dentro de la pokedex
void buscar_pokemon(hash_t *pokedex);

// pre: el programa esta esperando una opcion del usuario
// pos: retorna la opcion seleccionada por el usuario
int pedir_opcion();

#endif