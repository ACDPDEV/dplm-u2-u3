# Benchmark de Filtrado por Nombres

Análisis de rendimiento de búsqueda con expresiones regulares sobre conjuntos de datos de personas con diferentes volúmenes.

## Estructura del Proyecto

```
├── data/
│   ├── personas_100_000.csv      # 100K registros
│   ├── personas_1_000_000.csv    # 1M registros
│   └── personas_10_000_000.csv   # 10M registros
├── benchmark_names.cpp           # Script de benchmark
├── filter.cpp                    # Benchmark de filtrado por regex
├── object.h                      # Estructura Person
├── read_file.h                   # Lector de CSV
├── alg.h                         # Algoritmo de filtrado
└── bin/cpp/
    ├── filter                    # Binario de filtrado
    └── benchmark_names           # Binario de benchmark
```

## Formato de los Datos

```csv
dni,nombres,apellidos,genero
64133521,Armando Reynaldo,Campos Dueñas,M
87783560,Leslie Elisa,Zevallos Molina,F
```

## Cómo Compilar y Ejecutar

```bash
# Compilar
g++ -std=c++17 -O2 -o bin/cpp/benchmark_names benchmark_names.cpp

# Ejecutar
./bin/cpp/benchmark_names
```

## Metodología del Benchmark

El benchmark realiza los siguientes pasos:

1. **Carga** el archivo CSV completo en memoria
2. **Selecciona** nombres con al menos 8 caracteres
3. **Para cada nombre**, prueba prefijos incrementales:
   - 1 carácter → 2 caracteres → 3 → ... → nombre completo
4. **Mide** el tiempo que tarda `regex_search` en recorrer **todos** los registros
5. **Cuenta** las coincidencias para cada prefijo

```
Nombre: "Armando Reynaldo"

Busca: "A"       → 17,129 coincidencias
Busca: "Ar"      →  2,225 coincidencias
Busca: "Arm"     →    446 coincidencias
...
Busca: "Armando Reynaldo" → 3 coincidencias
```

## Resultados

### 100K Registros

| Chars | Patron       | Coincidencias | Tiempo (us) |
|-------|--------------|---------------|-------------|
| 1     | `A`          | 17,129        | 23,105      |
| 2     | `Ar`         | 2,225         | 26,081      |
| 3     | `Arm`        | 446           | 28,119      |
| 4     | `Arma`       | 446           | 26,448      |
| 5     | `Arman`      | 446           | 25,912      |
| 6     | `Armand`     | 446           | 25,680      |
| 7     | `Armando`    | 446           | 25,686      |
| 8     | `Armando `   | 186           | 26,026      |
| 9     | `Armando R`  | 14            | 26,433      |
| 10    | `Armando Re` | 4             | 26,718      |
| 11    | `Armando Rey`| 3             | 25,979      |
| 12    | `Armando Reyn`| 3            | 27,179      |
| 13    | `Armando Reyna`| 3           | 25,715      |
| 14    | `Armando Reynal`| 3          | 25,582      |
| 15    | `Armando Reynald`| 3         | 26,240      |
| 16    | `Armando Reynaldo`| 3        | 26,336      |

### 1M Registros

| Chars | Patron        | Coincidencias | Tiempo (us) |
|-------|---------------|---------------|-------------|
| 1     | `P`           | 72,488        | 252,194     |
| 2     | `Pe`          | 18,197        | 256,649     |
| 3     | `Pet`         | 4,577         | 259,841     |
| 4     | `Petr`        | 4,577         | 260,684     |
| 5     | `Petro`       | 4,577         | 263,169     |
| 6     | `Petron`      | 4,577         | 264,230     |
| 7     | `Petroni`     | 4,577         | 261,997     |
| 8     | `Petronil`    | 4,577         | 265,450     |
| 9     | `Petronila`   | 4,577         | 264,994     |

### 10M Registros

| Chars | Patron          | Coincidencias | Tiempo (us) |
|-------|-----------------|---------------|-------------|
| 1     | `E`             | 1,295,250     | 2,508,860   |
| 2     | `El`            | 321,293       | 2,629,146   |
| 3     | `Els`           | 46,023        | 2,605,421   |
| 4     | `Elsa`          | 46,023        | 2,627,029   |
| 5     | `Elsa `         | 21,265        | 2,607,058   |
| 6     | `Elsa V`        | 819           | 2,667,506   |
| 7     | `Elsa Va`       | 342           | 2,669,203   |
| 8     | `Elsa Val`      | 225           | 2,641,743   |
| 9     | `Elsa Vale`     | 225           | 2,634,424   |
| 10    | `Elsa Valen`    | 124           | 2,645,279   |
| 11    | `Elsa Valent`   | 124           | 2,690,128   |
| 12    | `Elsa Valenti`  | 124           | 2,671,074   |
| 13    | `Elsa Valentin` | 124           | 2,652,568   |
| 14    | `Elsa Valentina`| 124           | 2,701,785   |

## Análisis Gráfico

### Tiempo vs Longitud del Patrón

```
Tiempo (ms)
    │
2700┤                                              ■■■■■■■■■■■■■■  10M
    │                                              ■■■■■■■■■■■■■■
2500┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
2300┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
2100┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
1900┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
1700┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
1500┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
1300┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
1100┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
 900┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
 700┤                                              ■■■■■■■■■■■■■■
    │                                              ■■■■■■■■■■■■■■
 500┤                                              ■■■■■■■■■■■■■■
    │                          ▲▲▲▲▲▲▲▲▲▲▲▲▲▲      ■■■■■■■■■■■■■■
 300┤                          ▲▲▲▲▲▲▲▲▲▲▲▲▲▲      ■■■■■■■■■■■■■■
    │                          ▲▲▲▲▲▲▲▲▲▲▲▲▲▲      ■■■■■■■■■■■■■■
 100┤  ●●●●●●●●●●●●●●●●●●●●  ▲▲▲▲▲▲▲▲▲▲▲▲▲▲      ■■■■■■■■■■■■■■
    │  ●●●●●●●●●●●●●●●●●●●●  ▲▲▲▲▲▲▲▲▲▲▲▲▲▲      ■■■■■■■■■■■■■■
    └──────────────────────────────────────────────────────────────
       1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16  Longitud
       
       ● 100K    ▲ 1M    ■ 10M
```

**Observación clave:** Las líneas son **prácticamente horizontales**. El tiempo NO cambia con la longitud del patrón.

### Escalamiento por Volumen de Datos

```
Tiempo (ms)
    │
2700┤                                              ┌─────────┐
    │                                              │  10M    │
2500┤                                              │ 2,600ms │
    │                                              │         │
2300┤                                              │         │
    │                                              │         │
2100┤                                              │         │
    │                                              │         │
1900┤                                              │         │
    │                                              │         │
1700┤                                              │         │
    │                                              │         │
1500┤                                              │         │
    │                                              │         │
1300┤                                              │         │
    │                                              │         │
1100┤                                              │         │
    │                                              │         │
 900┤                                              │         │
    │                                              │         │
 700┤                                              │         │
    │                                              │         │
 500┤                                              │         │
    │                                              │         │
 300┤                         ┌─────────┐          │         │
    │                         │   1M    │          │         │
 100┤  ┌─────────┐            │  260ms  │          │         │
    │  │  100K   │            │         │          │         │
    │  │  26ms   │            │         │          │         │
    └──┴─────────┴────────────┴─────────┴──────────┴─────────┘
```

**Escalamiento lineal:** 10x datos → 10x tiempo.

### Coincidencias vs Longitud del Patrón

```
Coincidencias (escala log)
    │
10M ┤
    │
 1M ┤  ●
    │  ●
100K┤  ●  ●
    │  ●  ●
 10K┤  ●  ●  ●  ●
    │  ●  ●  ●  ●
  1K┤  ●  ●  ●  ●  ●  ●  ●
    │  ●  ●  ●  ●  ●  ●  ●
 100┤  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●
    │  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●
  10┤  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●
    │  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●
  1 ┤  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●  ●
    └──────────────────────────────────────────────────
       1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16  Longitud
       
       ● Coincidencias (escala logarítmica)
```

**Caída exponencial:** Cada carácter adicional reduce las coincidencias ~4-5x.

## Conclusiones

### 1. El cuello de botella es recorrer los datos, no el regex

```
Patrón "A"      → 23ms   (17,129 matches)
Patrón "Armando Reynaldo" → 26ms   (3 matches)
                              ↑
                        Misma zona de tiempo
```

`regex_search` recorre **todos** los registros sin importar qué busque. El tiempo depende del volumen de datos, no de la complejidad del patrón.

### 2. Escalamiento lineal con el tamaño del dataset

| Dataset | Tiempo promedio | Factor |
|---------|-----------------|--------|
| 100K    | 26 ms           | 1x     |
| 1M      | 260 ms          | 10x    |
| 10M     | 2,600 ms        | 100x   |

### 3. Las coincidencias decrecen exponencialmente

| Longitud | Coincidencias | Reducción |
|----------|---------------|-----------|
| 1        | 17,129        | -         |
| 2        | 2,225         | 7.7x      |
| 3        | 446           | 5.0x      |
| 4        | 446           | 1.0x      |
| 5        | 446           | 1.0x      |
| 6        | 446           | 1.0x      |
| 7        | 446           | 1.0x      |
| 8        | 186           | 2.4x      |

### 4. Recomendaciones de Optimización

Si se necesita buscar nombres frecuentemente:

| Estrategia | Mejora | Complejidad |
|------------|--------|-------------|
| **Índice hash** | O(1) por búsqueda | Alta |
| **Trie** | O(k) donde k = largo del nombre | Media |
| **Pre-filtrado** | Reducir dataset antes de regex | Baja |
| **Parallelización** | Lineal con cores | Media |

## Archivos Relacionados

- `benchmark_names.cpp` - Benchmark de nombres incremental
- `filter.cpp` - Benchmark de filtrado por expresiones regulares
- `object.h` - Estructura `Person`
- `read_file.h` - Lector de archivos CSV
- `alg.h` - Algoritmo de filtrado con regex
