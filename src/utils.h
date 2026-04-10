#ifndef UTILS_H
#define UTILS_H

#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "hash.h"

struct nodo {
	char *clave;
	void *valor;
	struct nodo *siguiente;
};

struct hash {
	struct nodo **tabla;
	size_t cantidad;
	size_t capacidad;
};

//pre:clave es un pntero valido a un charno nulo
//pos: devulve un numero entero positivo que representa el hash calculado para la clave
unsigned int calcular_hash(const char *clave);

//pre: clave es un char valido y elemento es un puntero a cualquier tipo de dato que se almacena en el nodo
//pos: devuelve un puntero a un nuevo nodo con clave y elemento asignados, o null si la asignacion de memoria falla
struct nodo *crear_nodo(const char *clave, void *elemento);

//pre: hash es una tabla hash valida, nodo es un nodo con clave y valor no nulos, y anterior puede ser un puntero a almacenar el valor anterior (o null)
//pos: inserta el nodo en el hash, actualizando anterior si la clave ya existe, y devuelve el hash actualizado
hash_t *insertar_nodo(hash_t *hash, struct nodo *nodo, void **anterior);

//pre: hash es una tabla hash valida con capacidad actualizada
//pos: duplica la capacidad de hash, reubicando todos los nodos en la nueva tabla y devolviendo el hash con los elementos redistribuidos
hash_t *rehash(hash_t *hash);

//pre: hash es una tabla hash valida, actual es el nodo actual, clave es la clave del nodo a eliminar, y elemento es un puntero para almacenar el valor eliminado
//pos: elimina el nodo que coincide con clave y devuelve el nodo siguiente a actual si clave coincide
struct nodo *hash_quitar_recursivo(hash_t *hash, struct nodo *actual,
				   const char *clave, void **elemento);

//pre: actual es el nodo que se desea liberar, y f es una funcion para liberar el valor (puede ser nul)
//pos: libear el nodo y todos los nodos siguientes, aplicando f a cada valor si f no es null
void liberar_nodo(struct nodo *actual, void (*f)(void *));

#endif
