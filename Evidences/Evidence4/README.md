# Evidencia 4 — Rutas entre ciudades

Programa en C++ que representa conexiones dirigidas y calcula rutas en tren o carro por distancia y tiempo.

## Compilar y ejecutar

Desde `Evidences/Evidence4`:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp -o evidencia4.exe
.\evidencia4.exe
```

Desde la raíz del repositorio:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -I"Evidences/Evidence4/include" "Evidences/Evidence4/src/main.cpp" -o "Evidences/Evidence4/evidencia4.exe"
Set-Location ".\Evidences\Evidence4"
.\evidencia4.exe
```

El programa carga `data/EuropeCities2026.csv` al iniciar y guarda sus archivos de salida en `out/`.

## Datos y estructuras

Se leyeron 237 renglones: 230 válidos y 7 descartados. El grafo contiene 85 ciudades y 230 conexiones dirigidas. La tabla hash terminó con `m = 197`, factor de carga `0.431` y 4 rehashes.

La aplicación utiliza una tabla hash con encadenamiento, una lista de adyacencias, BFS, DFS, un min-heap propio, Dijkstra y Heap Sort.

## Opciones y resultados

| Prueba | Resultado |
|---|---|
| Lisboa → Helsinki | Tren: más corta, 4,691 km y 63:50; más rápida, 5,642 km y 46:51. Carro: ambas métricas eligieron 5,207 km y 55:57. |
| Barcelona ↔ Sevilla | Los resultados cambian según el sentido. En tren, la ruta más corta y la más rápida son distintas. |
| Madrid → Dubrovnik | No hay ruta en tren. En carro: 2,719 km, 32:22 y 10 tramos. |
| Madrid → Reykjavik | No hay ruta por tren ni por carro. |
| Graz | Se rechaza porque solo aparece en el renglón inválido 68. |

La última ciudad usada en BFS y DFS fue Málaga. Las ciudades no alcanzables fueron Akureyri, Høfn y Reykjavik.

## Experimento de hash

Se predijo que el hash del primer carácter formaría listas más largas. El resultado fue:

| Función | Lista más larga | Promedio de comparaciones exitosas |
|---|---:|---:|
| Polinomial base 31 | 3 | 1.200 |
| Primer carácter | 15 | 3.647 |

## Archivos generados

- `out/output602-1.out`: ciudades ordenadas.
- `out/output602-2.out`: lista de adyacencias.
- `out/output602-3.out`: BFS.
- `out/output602-4.out`: DFS.

La reflexión individual se encuentra en `docs/ReflexEvidencia4.pdf`.

## Video

[Videos Estructura de datos](https://tecmx-my.sharepoint.com/:f:/r/personal/a00845422_tec_mx/_layouts/15/onedrive.aspx?id=%2Fpersonal%2Fa00845422%5Ftec%5Fmx%2FDocuments%2FVideos%20Estructura%20de%20datos&share=cgpoEUx25uqHRaIWWyuKGy2sEgUDghQ7rS5B%2DjIhSgSMshMX4A)