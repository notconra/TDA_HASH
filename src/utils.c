#include "utils.h"
const int ES_IGUAL = 0;
const int CANTIDAD_INICIAL_HASH = 0;
const int HASH_BASE = 5381;
const int HASH_SHIFT = 5;

unsigned int calcular_hash(const char *clave)
{
	int hash = HASH_BASE;
	int c;
	while ((c = *clave++))
		hash = ((hash << HASH_SHIFT) + hash) + c;
	return (unsigned)hash;
}

struct nodo *crear_nodo(const char *clave, void *elemento)
{
	struct nodo *nuevo_nodo = calloc(1, sizeof(struct nodo));
	if (!nuevo_nodo)
		return NULL;
	nuevo_nodo->clave = calloc(1, strlen(clave) + 1);
	if (!nuevo_nodo->clave) {
		free(nuevo_nodo);
		return NULL;
	}
	strcpy(nuevo_nodo->clave, clave);
	nuevo_nodo->valor = elemento;
	return nuevo_nodo;
}

hash_t *insertar_nodo(hash_t *hash, struct nodo *nodo, void **anterior)
{
	int posicion =
		(int)(calcular_hash(nodo->clave) % (unsigned)hash->capacidad);
	struct nodo *actual = hash->tabla[posicion];
	bool insertado = false;
	while (actual && !insertado) {
		if (strcmp(nodo->clave, actual->clave) == ES_IGUAL) {
			if (anterior)
				*anterior = actual->valor;
			actual->valor = nodo->valor;
			free(nodo->clave);
			free(nodo);
			insertado = true;
		}
		actual = actual->siguiente;
	}
	if (!insertado) {
		if (anterior)
			*anterior = NULL;
		nodo->siguiente = hash->tabla[posicion];
		hash->tabla[posicion] = nodo;
		hash->cantidad++;
		insertado = true;
	}
	return hash;
}

hash_t *rehash(hash_t *hash)
{
	struct nodo **vieja_tabla = hash->tabla;
	hash->tabla = calloc(hash->capacidad *= 2, sizeof(struct nodo));
	if (!hash->tabla)
		return NULL;
	hash->cantidad = CANTIDAD_INICIAL_HASH;
	for (int i = 0; i < hash->capacidad; i++) {
		struct nodo *actual = vieja_tabla[i];
		while (actual) {
			struct nodo *aux = actual->siguiente;
			insertar_nodo(hash, actual, NULL);
			actual = aux;
		}
	}
	free(vieja_tabla);
	return hash;
}

struct nodo *hash_quitar_recursivo(hash_t *hash, struct nodo *actual,
				   const char *clave, void **elemento)
{
	if (!actual)
		return NULL;
	if (strcmp(clave, actual->clave) == ES_IGUAL) {
		struct nodo *aux = actual->siguiente;
		*elemento = actual->valor;
		free(actual->clave);
		free(actual);
		hash->cantidad--;
		return aux;
	}
	actual->siguiente =
		hash_quitar_recursivo(hash, actual->siguiente, clave, elemento);

	return actual;
}

void liberar_nodo(struct nodo *actual, void (*f)(void *))
{
	if (actual) {
		liberar_nodo(actual->siguiente, f);
		if (f)
			f(actual->valor);
		free(actual->clave);
		free(actual);
	}
	return;
}
