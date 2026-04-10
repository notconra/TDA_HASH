<div align="right">
<img width="32px" src="img/algo2.svg">
</div>

# TDA HASH

## Repositorio de (Conrado Garcia Palau) - (111775) - (conardogp04@gmail.com)

- Para compilar:

```bash
gcc -o tp_hash tp_hash.c src/csv.c src/hash.c src/dibujos.c src/utils.c src/aux_tp_hash.c -I./src

```

- Para ejecutar:

```bash
./tp_hash poke.csv 
```

- Para ejecutar con valgrind:
```bash
valgrind --leak-check=full ./tp_hash
```
---
##  Funcionamiento

**Crear Hash**: hash_crear crea una tabla hash con una capacidad inicial mínima de 3 elementos. Es fundamental almacenar el retorno de esta función en un puntero hash_t* y usar hash_destruir o hash_destruir_todo para evitar pérdidas de memoria/memoryleaks.

**Capacidad Inicial y Rehashing**: acepta una capacidad inicial, pero si es menor a 3, ajusta el valor a esta cantidad mínima para optimizar el uso de memoria. La capacidad de la tabla se duplica automáticamente cuando el factor de carga (cantidad/capacidad) excede 300%. Esto se realiza a través de la función rehash, que distribuye los elementos de la tabla original en la nueva tabla de mayor capacidad.

**Inserción**: hash_insertar almacena elementos en la tabla hash mediante claves y valores. Es fundamental que las claves no sean NULL. Si ya existe un elemento con la misma clave, el valor anterior es reemplazado por el nuevo.

**Borrado de Elementos**: para eliminar un elemento, se usa la función hash_quitar, que requiere una clave no NULL. La función hash_quitar_recursivo elimina el nodo correspondiente y ajusta el enlace de los nodos en la posición correspondiente. Si el elemento se encuentra, se devuelve su valor; de lo contrario, devuelve NULL. Al eliminar el nodo, se actualiza la cantidad de elementos en el hash.

**Búsqueda de Elementos**: conhash_buscar se obtiene el valor a una clave específica. Requiere que tanto la tabla como la clave no sean NULL. Si encuentra el valor, lo devuelve; en caso contrario, retorna NULL. Esta función es fundamental para realizar operaciones como hash_contiene, que simplemente verifica la existencia de un elemento mediante hash_buscar.

**Verificación de Existencia de Claves**:hash_contiene comprueba si un elemento con la clave proporcionada existe en la tabla. Devuelve true si la clave está presente y false en caso contrario.
**
Cantidad de Elementos**:hash_cantidad devuelve el número de elementos actuales en la tabla hash. Si la tabla es NULL, la función devuelve 0.

**Destrucción del Hash**:Para liberar la memoria ocupada por la tabla hash, se puede usar hash_destruir o hash_destruir_todo. La primera destruye la tabla sin afectar los valores almacenados. hash_destruir_todo, en cambio, acepta una función destructor para liberar cada elemento almacenado en el hash, útil cuando los valores están en el heap. La función liberar_nodo maneja recursivamente cadanodo de la tabla, liberando tanto la clave como el valor.

**Iterador Internohash_iterar** permite recorrer los elementos de la tabla y aplicar una función pasada como parámetro. Devuelve el número de elementos recorridos. Para que funcione, la función debe recibir un puntero hash_t válido y una función no nula que cumpla con la firma esperada.


---

## Respuestas a las preguntas teóricas


Un **diccionario** es una estructura de datos que permite almacenar y acceder a valores específicos a través de una clave única. De manera similar a un diccionario de lenguaje que asocia palabras con sus definiciones, en informática un diccionario asocia una clave (palabra) con un valor (definición). Esto permite acceder rápidamente a un valor si se conoce la clave correspondiente, haciendo de los diccionarios estructuras altamente eficientes en términos de acceso y búsqueda. Existen varias maneras de implementar un diccionario:  
 <div align="center">
<img width="70%" src="img/diccionario_periodo.jpg">
</div>

**Tabla de Hash:** Este es uno de los métodos más comunes porsu eficiencia. Las tablas de hash utilizan una función de hash para mapear cada clave a una posición en una tabla. Este índice específico permite acceder rápidamente al valor asociado.Las tablas de hash son especialmente útiles en cosas que necesiten un acceso rápido a los datos. 
 <div align="center">
<img width="70%" src="img/tabla_hash.jpg">
</div>

**Árbol Binario de Búsqueda (ABB):**  Otra opción para implementar un diccionario es utilizar árboles binarios balanceados, como los árboles AVL. En este caso, cada nodo del árbol tiene una clave y su valor correspondiente. La ventaja es que mantienen los datos ordenados, lo cual puede ser útil en contextos donde el orden de las claves es importante.
 <div align="center">
<img width="70%" src="img/abb.jpg">
</div>

**Arreglo Dinámico:** Una implementación más simple de un diccionario puede hacerse con un arreglo de pares clave-valor. Es menos eficiente para grandes cantidades de datos, pero es útil en casos simples o en aplicaciones de menor escala.

Una **función de hash** toma una clave y la convierte en un número, llamado “hash”, que actúa como índice para almacenar el valor en una tabla de hash.  Para nuestro caso en particular, solo será una salida numerica. Entonces la función de hash depende tanto del algoritmos matematico, como de la entrada.

 <div align="center">
<img width="70%" src="img/hash_funcion.jpg">
</div>

Una **tabla de hash** es una estructura de datos que usa una función de hash para asignar pares clave-valor en posiciones específicas de una tabla. Aunque en algunos casosdos claves distintas pueden generar el mismo índice (conocido como colisión). Para resolver estas colisiones, existen varios métodos:

**Hash Abierto (Encadenamiento):** Este método maneja colisiones mediante una estructura de lista en cada posición de la tabla. Cuando dos claves colisionan, se almacenan en una lista dentro de la misma posición. Esto permite que muchas claves tengan el mismo índice y mantengan el acceso directo. Sin embargo, si la tabla es muy chica, se formarán listas más largas, lo que incrementará el tiempo de búsqueda en cada lista. Por esto, el tamaño de la tabla es un factor importante en la eficiencia.

**Hash Cerrado (Sondeo o Probing):** Aca, cada posición en la tabla contiene solo un par clave-valor, sin listas adicionales. Si ocurre una colisión, se utiliza alguna técnica de sondeo para encontrar otra posición disponible en la tabla. Los métodos más comunes de sondeo son:

 +  **Sondeo Lineal: **Se revisan las posiciones secuencialmente hasta encontrar una posición vacía.
 <div align="center">
<img width="70%" src="img/hash_cerrado.jpg">
</div>

 + **Sondeo Cuadrático:** Aumenta el índice según una secuencia cuadrática.
 <div align="center">
<img width="70%" src="img/hash_cerrado_probing_cuadratico.jpg">
</div>

+ **Hash Doble: **Utiliza una segunda función de hash para determinar el siguiente paso en caso de colisión.

En una tabla de hash cerrada, el tamaño es crítico, ya que cada clave necesita espacio propio, y no hay estructuras adicionales para almacenar colisiones.

En un hash cerrado, el tamaño de la tabla determina cuántos pares clave-valor pueden almacenarse. Si la tabla es demasiado pequeña, no habrá suficientes posiciones libres para nuevas inserciones. En un hash abierto, aunque las colisiones se gestionan mediante encadenamiento, una tabla demasiado pequeña puede causar largas listas de claves encadenadas, dificultando la búsqueda y afectando la eficiencia. Por eso, en ambos casos, redimensionar la tabla es importante para garantizar un rendimiento óptimo.