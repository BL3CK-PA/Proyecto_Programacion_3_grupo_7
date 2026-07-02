# Proyecto_Programación3_-Grupo-7-

## Integrantes:
- Issac David Pasache Arroyo
- Nicolas Alexandre Panduro Quispe

## Resumen/descripción del proyecto:
Este proyecto implementa una plataforma de streaming, estando enfocada en la búsqueda eficiente de contenido mediante estructuras de datos.

El sistema permite gestionar obras, realizar búsquedas rápidas por título, sinopsis, entre otros atributos, priorizando la facilidad y la experiencia del usuario al usar la plataforma mediante algoritmos.

## Objetivos del procesamiento de datos:
- Eliminar inconsistencias entre mayúsculas y minúsculas.
- Ignorar caracteres especiales o símbolos innecesarios.
- Facilitar búsquedas parciales o por prefijos.
- Estandarizar palabras provenientes de títulos, directores y actores.

Usamos conversión a minúsculas, eliminación de caracteres especiales, y selección de palabras claves en listas para su inserción para Trie.

## Justificación de la elección del Trie

Se eligió un Trie en lugar de otras estructuras como Suffix Tree o Hash Map por las siguientes razones:

1. **Eficiencia en búsquedas por prefijo**: El Trie permite encontrar todas las palabras que comienzan con un prefijo dado en tiempo O(L), donde L es la longitud del prefijo. Esto es ideal para búsquedas interactivas (autocompletado) y para nuestra estrategia de búsqueda por subcadena, donde primero obtenemos candidatos por prefijo y luego filtramos.

2. **Memoria aceptable**: Aunque un Trie puede consumir más memoria que un Hash Map, la cantidad de palabras únicas en la base de datos (títulos, sinopsis, directores, etc.) es manejable. Además, el uso de `map<char, TrieNode*>` en lugar de arreglos fijos reduce el desperdicio de memoria.

3. **Simplicidad de implementación**: Un Trie es más sencillo de implementar y mantener que un Suffix Tree, que requiere construcción más compleja y manejo de sufijos.

4. **Velocidad en inserciones y búsquedas**: La inserción es O(L) y la búsqueda de prefijo también O(L), lo que garantiza respuestas rápidas incluso con miles de registros.

**Alternativas descartadas**:
- **Hash Map**: No permite búsquedas por prefijo ni subcadena de forma eficiente.
- **Suffix Tree**: Ofrece búsqueda de subcadenas en O(L) pero es mucho más complejo de implementar y mantener, y no es necesario para nuestro caso de uso donde la mayoría de búsquedas son por palabras completas o prefijos.
- **Árbol AVL**: Ordena las palabras pero no ofrece ventajas para búsqueda por prefijo o subcadena.

## Algoritmo de puntuación (score)

Cuando se realiza una búsqueda, cada película recibe una puntuación inicial basada en cuántas palabras de la consulta aparecen en su contenido. Las coincidencias en el título tienen un peso de 20 puntos, mientras que las coincidencias en otros campos tienen un peso de 1 punto. A esta puntuación se le suman:
- 5 puntos por cada "Like" que haya recibido la película.
- 1 punto por cada vez que haya sido visualizada (view).

La fórmula final es:  
**ScoreTotal = (Coincidencias * Peso) + (Likes * 5) + Views**.

Esto asegura que las películas más relevantes para la búsqueda y más populares aparezcan primero.

## Algoritmo de películas similares

Para recomendar películas similares a las que el usuario ha marcado con "Like", se analizan los géneros y palabras clave del título de las películas liked. Cada género recibe una puntuación basada en su frecuencia entre los likes, y cada palabra del título (de más de 3 letras) también recibe una puntuación. Luego, para cada película de la base de datos que no haya sido liked, se calcula un puntaje sumando:
- 100 puntos por cada género coincidente (ponderado por su frecuencia).
- 5 puntos por cada palabra del título coincidente (ponderada por su frecuencia).

Las 5 películas con mayor puntaje se muestran como recomendaciones.

## Proceso del algoritmo de inserción en el Trie:
- Se comienza desde la raíz.
- Se recorre carácter por carácter.
- Si el nodo del carácter no existe, se crea.
- Se avanza al siguiente nodo.
- Al finalizar la palabra, se marca el nodo como final de palabra.


## **Pseudocódigo:**

insertar(palabra, pelicula):
nodo = raiz
para cada caracter c en palabra:
si c no existe en nodo.hijos:
crear nuevo nodo
nodo = nodo.hijos[c]
nodo.peliculas.agregar(pelicula)


## Algoritmo de búsqueda en el Trie:
- Se inicia en la raíz.
- Se recorre cada carácter de la palabra o prefijo.
- Si algún carácter no existe, la búsqueda falla.
- Si se llega al final, se devuelven las películas almacenadas en ese nodo.

Pseudocódigo:

buscar(palabra):
nodo = raiz
para cada caracter c en palabra:
si c no existe en nodo.hijos:
retornar vacío
nodo = nodo.hijos[c]
retornar nodo.peliculas

## Instrucciones de compilación y ejecución

Compilar con:
g++ -std=c++11 -o streaming main.cpp Database.cpp Movie.cpp Trie.cpp User.cpp Utils.cpp


Ejecutar:
./streaming

Asegúrate de que el archivo `wiki_movie_plots_deduped.csv` esté en el mismo directorio que el ejecutable. Los datos del usuario (likes y watch later) se guardan automáticamente en `user_data.txt`.

## Conclusión
El pre-procesamiento garantiza que los datos ingresados se vuelvan uniformes y con el Trie se asegura la rapidez y precisión de las respuestas en la salida. La implementación cumple con todos los requisitos del enunciado, incluyendo búsqueda por subcadena, búsqueda por tags, persistencia de datos del usuario y visualización de "Ver más tarde" al iniciar el programa.



