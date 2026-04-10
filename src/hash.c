#include "utils.h"
#include "hash.h"
const int IGUAL = 0;
const int CANTIDAD_INICIAL = 0;
const int CAPACIDAD_INICIAL = 3;

hash_t *hash_crear(size_t capacidad_inicial)
{
	size_t max;
	if (capacidad_inicial < CAPACIDAD_INICIAL) {
		max = CAPACIDAD_INICIAL;
	} else {
		max = capacidad_inicial;
	}
	hash_t *nuevo_hash = calloc(1, sizeof(hash_t));
	if (!nuevo_hash)
		return NULL;
	nuevo_hash->tabla = calloc(max, sizeof(struct nodo));
	nuevo_hash->capacidad = max;
	if (!nuevo_hash->tabla) {
		free(nuevo_hash);
		return NULL;
	}
	return nuevo_hash;
}

bool hash_insertar(hash_t *hash, char *clave, void *valor, void **encontrado)
{
	if (!hash || !clave)
		return false;
	if ((float)hash->cantidad / (float)hash->capacidad >= 300) {
		hash = rehash(hash);
	}
	struct nodo *nuevo_nodo = crear_nodo(clave, valor);
	if (!nuevo_nodo)
		return false;
	return insertar_nodo(hash, nuevo_nodo, encontrado);
}

void *hash_quitar(hash_t *hash, char *clave)
{
	if (!hash || !clave)
		return NULL;
	int posicion = (int)(calcular_hash(clave) % (unsigned)hash->capacidad);
	struct nodo *actual = hash->tabla[posicion];
	if (!actual)
		return NULL;
	void *elemento = NULL;
	hash->tabla[posicion] =
		hash_quitar_recursivo(hash, actual, clave, &elemento);
	return elemento;
}

void *hash_buscar(hash_t *hash, char *clave)
{
	if (!hash || !clave)
		return NULL;
	int posicion = (int)(calcular_hash(clave) % (unsigned)hash->capacidad);
	struct nodo *actual = hash->tabla[posicion];
	bool encontrado = false;
	void *elemento = NULL;
	while (actual && !encontrado) {
		if (strcmp(clave, actual->clave) == IGUAL) {
			elemento = actual->valor;
			encontrado = true;
		}
		actual = actual->siguiente;
	}
	return elemento;
}

bool hash_contiene(hash_t *hash, char *clave)
{
	if (!hash || !clave)
		return false;
	return hash_buscar(hash, clave) ? true : false;
}

size_t hash_cantidad(hash_t *hash)
{
	if (!hash)
		return 0;
	return hash->cantidad;
}

void hash_destruir(hash_t *hash)
{
	hash_destruir_todo(hash, NULL);
}

void hash_destruir_todo(hash_t *hash, void (*destructor)(void *))
{
	if (!hash)
		return;
	for (int i = 0; i < hash->capacidad; i++) {
		struct nodo *actual = hash->tabla[i];
		liberar_nodo(actual, destructor);
	}
	free(hash->tabla);
	free(hash);
}

size_t hash_iterar(hash_t *hash, bool (*f)(char *clave, void *valor, void *ctx),
		   void *ctx)
{
	if (!hash || !f)
		return 0;
	size_t contador = CANTIDAD_INICIAL;
	bool seguir = true;
	for (int i = 0; i < hash->capacidad && seguir; i++) {
		struct nodo *actual = hash->tabla[i];
		while (actual && seguir) {
			contador++;
			seguir = f(actual->clave, actual->valor, ctx);
			actual = actual->siguiente;
		}
	}
	return contador;
}