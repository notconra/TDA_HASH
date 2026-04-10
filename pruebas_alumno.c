#include "src/hash.h"
#include "pa2m.h"

void prueba_creacion()
{
	pa2m_nuevo_grupo("Pruebas Creacion");
	hash_t *hash_nulo = hash_crear(10);
	pa2m_afirmar(hash_nulo != NULL, "se crea hash con destructor nulo");
	hash_destruir(hash_nulo);
	hash_t *hash_con_destructor = hash_crear(10);
	pa2m_afirmar(hash_con_destructor != NULL,
		     "secrea hash con destructor valido");
	hash_destruir(hash_con_destructor);
	hash_t *hash_capacidad_grande = hash_crear(10);
	pa2m_afirmar(hash_capacidad_grande != NULL,
		     "se crea hash con capacidad inicial mayor a 3");
	hash_destruir(hash_capacidad_grande);
	hash_t *hash_capacidad_pequena = hash_crear(2);
	pa2m_afirmar(hash_capacidad_pequena != NULL,
		     "se crea hash con capacidad inicial menor a 3");
	hash_destruir(hash_capacidad_pequena);
}

void prueba_eliminacion()
{
	pa2m_nuevo_grupo("Pruebas Eliminacion");
	pa2m_afirmar(!hash_quitar(NULL, "clave"),
		     "no se puede sacar de un hash nulo");
	hash_t *hash = hash_crear(10);
	pa2m_afirmar(hash != NULL, "se crea un hash valido");
	pa2m_afirmar(!hash_quitar(hash, NULL),
		     "no se puede sacar una clave nula");
	pa2m_afirmar(!hash_quitar(hash, "inexistente"),
		     "no se puede sacar un elemento que no existia");
	hash_insertar(hash, "clave1", (void *)100, NULL);
	void *elemento_eliminado = hash_quitar(hash, "clave1");
	pa2m_afirmar(elemento_eliminado != NULL,
		     "se saca un elemento que si existia");
	pa2m_afirmar(!hash_quitar(hash, "clave1"),
		     "no se puede sacar un elemento eliminado previamente");
	hash_destruir(hash);
}

void prueba_contener()
{
	pa2m_nuevo_grupo("Pruebas Contiene");
	pa2m_afirmar(hash_cantidad(NULL) == 0,
		     "la cantidad de elementos de un hash nulo es 0");
	hash_t *hash = hash_crear(10);
	pa2m_afirmar(hash != NULL, "se crea un hash valido");
	hash_insertar(hash, "clave1", (void *)100, NULL);
	hash_insertar(hash, "clave2", (void *)200, NULL);
	pa2m_afirmar(hash_cantidad(hash) == 2,
		     "la cantidad de elementos de un hash no nulo es correcta");

	hash_destruir(hash);
}

bool contar_elementos(char *clave, void *valor, void *contador)
{
	if (!clave || !valor)
		return false;
	(*(int *)contador)++;
	return true;
}

void prueba_iterador_interno()
{
	pa2m_nuevo_grupo("Pruebas Iterador Interno");
	int contador = 0;
	pa2m_afirmar(hash_iterar(NULL, contar_elementos, &contador) == 0,
		     "no se puede iterar un hash nulo");
	hash_t *hash = hash_crear(10);
	pa2m_afirmar(hash != NULL, "se crea un hash valido");
	hash_insertar(hash, "clave1", (void *)100, NULL);
	hash_insertar(hash, "clave2", (void *)200, NULL);
	pa2m_afirmar(hash_iterar(hash, NULL, NULL) == 0,
		     "no se puede iterar un hash con una funcion nula");
	contador = 0;
	pa2m_afirmar(hash_iterar(hash, contar_elementos, &contador) == 2,
		     "se itera el hash con contador valido");
	pa2m_afirmar(contador == 2,
		     "se cuentan correctamente los elementos iterados");

	hash_destruir(hash);
}

void prueba_eliminacion_y_reinsercion()
{
	pa2m_nuevo_grupo("Pruebas Eliminacion y Reinsercion");
	hash_t *hash = hash_crear(10);
	pa2m_afirmar(hash != NULL, "se crea un hash valido");
	hash_insertar(hash, "Feliz_navidad", (void *)100, NULL);
	hash_insertar(hash, "Aespa", (void *)200, NULL);
	pa2m_afirmar(hash_quitar(hash, "Feliz_navidad") == (void *)100,
		     "se elimina 'feliz_navidad' correctamente");
	pa2m_afirmar(hash_buscar(hash, "Feliz_navidad") == NULL,
		     "no se encuentra 'feliz_navidad' despues de eliminarla");
	pa2m_afirmar(
		hash_cantidad(hash) == 1,
		"la cantidad de elementos es correcta despues de eliminacion");
	pa2m_afirmar(hash_insertar(hash, "Aespa", (void *)300, NULL),
		     "se reinserta 'Aespa' con un nuevo valor");
	pa2m_afirmar(
		hash_buscar(hash, "Aespa") == (void *)300,
		"se obtiene el nuevo valor de 'Aespa' despues de reinsercion");

	hash_destruir(hash);
}

void prueba_insercion_y_actualizacion()
{
	pa2m_nuevo_grupo("Pruebas Insercion y Actualizacion");
	hash_t *hash = hash_crear(10);
	pa2m_afirmar(hash != NULL, "se crea un hash valido");
	pa2m_afirmar(hash_insertar(hash, "Peekaboo", (void *)100, NULL),
		     "se inserta un elemento con clave 'Peekaboo'");
	pa2m_afirmar(hash_buscar(hash, "Peekaboo") == (void *)100,
		     "se obtiene el valor correcto para 'Peekaboo'");
	pa2m_afirmar(hash_insertar(hash, "Peekaboo", (void *)150, NULL),
		     "se actualiza el valor de 'Peekaboo'");
	pa2m_afirmar(hash_buscar(hash, "Peekaboo") == (void *)150,
		     "se obtiene el valor actualizado para 'Peekaboo'");
	pa2m_afirmar(hash_insertar(hash, "Cosmic", (void *)200, NULL),
		     "se inserta un elemento con clave 'Cosmic'");
	pa2m_afirmar(hash_buscar(hash, "Cosmic") == (void *)200,
		     "se obtiene el valor correcto para 'Cosmic'");
	pa2m_afirmar(
		hash_cantidad(hash) == 2,
		"la cantidad de elementos en el hash es correcta después de inserciones");

	hash_destruir(hash);
}

int main()
{
	pa2m_nuevo_grupo("Pruebas de Hash");

	prueba_creacion();
	prueba_eliminacion();
	prueba_contener();
	prueba_iterador_interno();
	prueba_eliminacion_y_reinsercion();
	prueba_insercion_y_actualizacion();
	return pa2m_mostrar_reporte();
}
