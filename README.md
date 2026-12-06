# Proyecto de Programación 2 — INF-123

Gestión de un catálogo mediante algoritmos de ordenamiento y búsqueda en C.

Todo el proyecto está en la carpeta `Proyecto_Catalogo/` (también comprimida en `Proyecto_Catalogo.zip`).

## Archivos a entregar
- `main.c`, `funciones.h`, `funciones.c` — código fuente
- `catalogo.txt` — archivo de entrada (el programa lo crea si no existe)
- `resultados.txt` — salida generada por el programa
- `Explicacion_de_codigo.md` — explicación línea por línea del código (para estudiar, no se entrega)

## Compilar y ejecutar
```
cd Proyecto_Catalogo
gcc -Wall -Wextra -std=c99 -o catalogo main.c funciones.c
./catalogo                    # busca ID 107 y categoría "Medicion"
./catalogo 102 "Taller"       # ID y categoría a elección
```

## Qué hace
1. Crea `catalogo.txt` (si no existe) y lee los registros `id;nombre;categoria;cantidad;precio`.
2. Guarda los datos en arreglos paralelos con memoria dinámica (`malloc`/`calloc`).
3. Muestra el catálogo.
4. Ordena por ID ascendente con **Insertion Sort** (también están implementados Selection Sort y Bubble Sort).
5. Busca por ID con **búsqueda binaria iterativa** (válida porque el arreglo ya está ordenado por ID).
6. Busca por categoría con **búsqueda secuencial** (el arreglo no está ordenado por categoría).
7. Muestra resultados y número de comparaciones, en pantalla y en `resultados.txt`.
8. Libera toda la memoria dinámica (verificado con valgrind: 0 bytes en uso al salir).
