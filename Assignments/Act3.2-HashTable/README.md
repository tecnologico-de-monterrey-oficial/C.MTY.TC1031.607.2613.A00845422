# Tablas hash de matrículas

## Archivos

- `HashFunctions.h`: hash numérico, polinomial y la función propia FNV-1a.
- `TablaEncadenamiento.h`: tabla basada en `vector<list<string>>`.
- `TablaSondeoLineal.h`: tabla con casillas VACIA, OCUPADA o BORRADA.
- `main.cpp`: carga el CSV, ejecuta el escenario y crea los dos reportes.
- `Students.csv`: las 28 matrículas de entrada, una por línea y sin encabezado.
- `encadenamiento.out` y `sondeo.out`: resultados completos de los pasos del escenario.

El grafo de operaciones es dirigido por definición del código: agregar `A -> B` no agrega automáticamente `B -> A`.

## Compilar y ejecutar

Desde esta carpeta, con g++:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o hash_tables
./hash_tables
```

La ejecución lee `Students.csv`, muestra los dos reportes en pantalla y los guarda en `encadenamiento.out` y `sondeo.out`. Para producir la comparación de funciones hash sin bajas:

```bash
./hash_tables --comparar-hash
```

No se usan `unordered_map`, `unordered_set`, `map` ni `set`.

## Predicciones

### Predicción antes del paso 1

Predigo que el sondeo lineal tendrá un promedio de búsqueda exitosa más alto. Con 28 elementos y 31 casillas, el factor de carga es cercano a 0.90; si varias matrículas caen en posiciones cercanas, el sondeo puede formar bloques largos. En encadenamiento, las colisiones se quedan dentro de listas de una sola casilla.

### Predicción antes de repetir las búsquedas sin lápidas

Predigo que fallarán varias búsquedas de matrículas que sí siguen en la tabla con lápidas. Al dejar una casilla VACIA al borrar, la búsqueda puede detenerse antes de llegar a una matrícula que se había colocado más adelante por sondeo.

### Predicción antes de probar la función polinomial con m = 31

Predigo que el polinomio que incorpora todos los caracteres distribuirá las matrículas mejor que el hash numérico, porque mezcla la letra y los dígitos. El resultado puede sorprender: al calcular módulo 31 y usar base 31, cada paso anterior se multiplica por 31 y se vuelve cero módulo 31. Por eso, con `m=31`, el resultado depende solamente del último carácter. La predicción no considera que la base coincide con el tamaño de la tabla.

## Resultados de la ejecución

El escenario carga 28 matrículas. Las tres bajas dejan `n=25`; las altas incluyen una matrícula repetida que se rechaza y tres inserciones válidas contando la matrícula que vuelve a darse de alta. El total final vuelve a `n=28`.

En el paso 1, el encadenamiento tuvo promedio de **1.536 comparaciones** por búsqueda exitosa y el sondeo lineal **2.821 sondeos**. La predicción de que el sondeo tendría peor promedio se cumple para estos datos.

En el paso 3, las búsquedas con lápidas en sondeo lineal costaron:

| Matrícula | Resultado | Sondeos |
| --- | --- | ---: |
| A01724225 | Encontrada | 7 |
| A00846007 | Encontrada | 2 |
| A00844457 | Encontrada | 12 |
| A00845422 | Encontrada | 4 |
| A00843645 | Encontrada | 9 |
| A01287161 | No encontrada; fue dada de baja | 21 |

Sin lápidas, fallaron **5 búsquedas de matrículas que sí estaban inscritas**. La sexta, `A01287161`, había sido eliminada, así que su búsqueda debía fallar.

En el paso 4, `A00846007` se rechazó como duplicada después de 2 sondeos. `A01700026` se insertó en la casilla 17 con 14 sondeos; `A01287161` se reinsertó en la casilla 10 con 21 sondeos; y `A01700009` se insertó en la casilla 0 con 1 sondeo.

| Representación | Promedio en paso 1 | Promedio en paso 5 | ¿Cambió? |
| --- | ---: | ---: | --- |
| Encadenamiento | 1.536 | 1.500 | Sí |
| Sondeo lineal | 2.821 | 2.821 | No, para este conjunto |

El número de matrículas final coincide con el inicial, pero eso no obliga a que el promedio de búsqueda sea igual: el promedio depende de dónde quedaron las claves. En este conjunto, el promedio de sondeo terminó igual por coincidencia de la distribución final.

## Comparación de funciones hash, sin bajas

Las métricas se calculan con las 28 matrículas, antes de eliminar. “Colisiones” en encadenamiento es la suma de elementos extra en listas no vacías. En sondeo, es la cantidad de claves ocupadas que quedaron fuera de su casilla hash inicial. El bloque de sondeo cuenta casillas OCUPADAS y BORRADAS contiguas, incluyendo el posible cruce entre el final y el inicio de la tabla.

| Función | m | Vacías encadenamiento | Lista más larga | Colisiones encadenamiento | Vacías sondeo | Bloque más largo | Colisiones sondeo | Promedio encadenamiento | Promedio sondeo |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Número mod m | 31 | 14 | 4 | 11 | 3 | 26 | 13 | 1.536 | 2.821 |
| Número mod m | 67 | 42 | 2 | 3 | 39 | 4 | 3 | 1.107 | 1.179 |
| Polinomial base 31 (con la A) | 31 | 21 | 7 | 18 | 3 | 28 | 23 | 2.536 | 10.679 |
| Polinomial base 31 (con la A) | 67 | 42 | 2 | 3 | 39 | 6 | 3 | 1.107 | 1.107 |
| FNV-1a (propia) | 31 | 12 | 3 | 9 | 3 | 28 | 13 | 1.357 | 2.643 |
| FNV-1a (propia) | 67 | 44 | 3 | 5 | 39 | 4 | 6 | 1.214 | 1.321 |

## Respuestas

1. **¿Por qué sin lápidas fallan búsquedas de alumnos inscritos? ¿Por qué en encadenamiento no pasa?**

   En sondeo lineal, una búsqueda termina al encontrar una casilla VACIA. Si al borrar se vacía una casilla que estaba antes de la matrícula buscada dentro de la secuencia de sondeo, la búsqueda se detiene prematuramente. La lápida conserva la información de que la secuencia puede continuar. En encadenamiento, cada búsqueda revisa la lista de su casilla hash; borrar un nodo no corta una secuencia de sondeo compartida por otras matrículas.

2. **¿Por qué buscar la matrícula eliminada cuesta muchos sondeos? ¿Qué ocurriría con cientos de bajas?**

   `A01287161` tiene hash inicial 10. La búsqueda revisa desde esa casilla y atraviesa casillas ocupadas y lápidas hasta encontrar una VACIA; después de las bajas, recorrió 21 casillas. Con muchas bajas se acumularían lápidas y bloques, aumentando el costo de búsquedas e inserciones. Un rehash periódico ayuda a quitar lápidas y compactar la tabla.

3. **¿Qué habría pasado con `A00846007` si la inserción usara la primera lápida sin seguir buscando?**

   Su hash inicial es 17. La baja de `A01287044` deja una lápida en la casilla 17 y `A00846007` ya está en la 18. Si la inserción reutilizara la casilla 17 inmediatamente, sin revisar la continuación, insertaría una copia duplicada de `A00846007`.

4. **Con α = 0.90, ¿qué método se degrada más y por qué? ¿Qué cambia con m = 67?**

   En esta ejecución el sondeo lineal se degrada más: con α=28/31≈0.903, su promedio exitoso fue 2.821 y su bloque más largo fue 26 casillas. El encadenamiento tuvo promedio 1.536 y lista máxima de 4. El sondeo sufre agrupamiento primario: cada colisión puede extender una secuencia contigua. Con m=67, α baja a 28/67≈0.418; para el hash numérico, el bloque máximo baja a 4 y el promedio de sondeo a 1.179. Menos carga deja más casillas libres y reduce la longitud de las secuencias.

5. **¿Qué hace buena o mala a una función hash para matrículas?**

   Conviene que sea determinista, rápida y que reparta estas claves por muchas casillas, evitando choques y bloques largos para los tamaños de tabla usados. FNV-1a fue mejor que el hash numérico en algunas medidas con m=31 para encadenamiento (lista máxima 3 y promedio 1.357), pero produjo un bloque de 28 casillas con sondeo; con m=67, el hash numérico dio menor promedio de sondeo (1.179 frente a 1.321). El polinomial base 31 fue especialmente malo con m=31 porque la base y el módulo coinciden. Estos resultados muestran que no basta con que una función mezcle caracteres: también importa el tamaño de tabla, la estructura usada y el conjunto real de claves.
