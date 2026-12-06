# Explicación del código, línea por línea

**Proyecto de Programación 2: Gestión de un catálogo con ordenamiento y búsqueda en C (INF-123)**

Este documento explica **cada línea** del programa como si nunca hubieras programado.
Los algoritmos están escritos igual que en la clase *"Búsqueda y ordenamiento"* (semana 14):
Insertion Sort, Selection Sort, Bubble Sort, búsqueda secuencial y búsqueda binaria. La única
diferencia es que aquí cada artículo tiene 5 datos (ID, nombre, categoría, stock y precio), así que
al ordenar se mueven 5 arreglos a la vez en vez de uno solo.

Orden de lectura recomendado:

1. `catalogo.txt` (los datos de entrada)
2. `funciones.h` (la lista de funciones)
3. `funciones.c` (cómo trabaja cada función)
4. `main.c` (el programa principal)
5. `resultados.txt` (lo que el programa escribe)

Al final hay **preguntas típicas de interrogación** con sus respuestas.

---

## 0. Glosario: lo mínimo que hay que saber

| Concepto | Explicación sencilla |
|---|---|
| **Compilar** | Traducir el código a un programa que el computador puede ejecutar. Comando: `gcc -Wall -o catalogo main.c funciones.c`. |
| **Ejecutar** | Poner a funcionar el programa: `./catalogo`. |
| **Comentario** | Texto entre `/*` y `*/` que el compilador **ignora**. Sirve para explicar el código. |
| **Variable** | Una "cajita" con nombre que guarda un dato. `int n;` crea una cajita `n` para un número entero. |
| **Tipos** | `int` = número entero. `char` = un carácter. `char nombre[100]` = un texto de hasta 99 letras. `FILE *` = un archivo abierto. |
| **Arreglo** | Una fila de cajitas numeradas desde **0**: `ids[0]`, `ids[1]`, … |
| **Arreglos paralelos** | Varios arreglos donde la **misma posición** es el **mismo artículo**: `ids[2]`, `nombres[2]`, `categorias[2]`, `cantidades[2]` y `precios[2]` son todos del tercer artículo. |
| **Texto (cadena)** | Un arreglo de `char` que termina con un carácter invisible `'\0'` (marca el fin del texto). |
| **Puntero** | Variable que guarda la **dirección** de otro dato. Se declara con `*`: `int *ids`. |
| **`&variable`** | "La dirección de `variable`". Se usa para que una función pueda **modificar** una variable de otra función (por ejemplo, `scanf("%d", &n)`). |
| **`*puntero`** | "El valor que está en esa dirección". |
| **Memoria dinámica** | Memoria que se pide **mientras el programa corre**, del tamaño justo, con `malloc`. Al final se devuelve con `free`. |
| **`malloc(bytes)`** | Pide memoria. Devuelve su dirección, o `NULL` si no hay memoria. |
| **`free(puntero)`** | Devuelve la memoria pedida. Si no se hace, queda una "fuga de memoria". |
| **`NULL`** | Significa "este puntero no apunta a nada". |
| **`sizeof(tipo)`** | Cuántos bytes ocupa un tipo (por ejemplo, `sizeof(int)` suele ser 4). |
| **Función** | Bloque de código con nombre que hace una tarea; recibe datos (parámetros) y puede devolver un resultado con `return`. |
| **Prototipo** | La "firma" de una función (nombre, parámetros y tipo de retorno) sin el código. |
| **`void`** | "Nada": la función no devuelve valor. |
| **`if`/`else`**, **`for`**, **`while`** | Condición, ciclo con contador, ciclo mientras se cumpla una condición. |
| **`i++` / `j--`** | Sumar 1 / restar 1. |
| **`==`, `!=`, `<`, `>`** | Igual, distinto, menor, mayor. (Un solo `=` es **asignar**, no comparar.) |
| **`&&`, `\|\|`** | "y", "o". |
| **`printf` / `fprintf`** | `printf` escribe en pantalla; `fprintf` escribe donde le digas (pantalla o archivo). |
| **`stdout`** | La pantalla. `fprintf(stdout, ...)` es lo mismo que `printf(...)`. |
| **Formatos** | `%d` entero, `%s` texto, `\n` salto de línea, `\"` comillas dentro de un texto. |
| **O(1), O(log n), O(n), O(n²)** | Notación Big-O vista en clases: cómo crece el trabajo cuando crece la cantidad de datos `n`. |

---

## 1. `catalogo.txt` (archivo de entrada)

```
5
104;Fuente de poder 500W;Energia;12;34990
101;Cable HDMI 2.0;Conectividad;45;5990
109;Multimetro Digital;Medicion;8;24990
102;Pasta Termica 4g;Refrigeracion;30;4500
107;Soldador Cautin 60W;Taller;6;15990
```

- **Línea 1**: cuántos artículos hay (5).
- **Líneas 2 a 6**: un artículo por línea con sus datos separados por `;`:
  `ID ; nombre ; categoría ; stock ; precio`.
- Los IDs vienen **desordenados** (104, 101, 109, 102, 107). El programa los ordena.

---

## 2. `funciones.h` (archivo de cabecera)

Es como el **índice** de un libro: dice qué funciones existen, pero no cómo funcionan por dentro.
`main.c` y `funciones.c` lo incluyen para poder usarlas.

```c
/*
 * funciones.h
 * ...
 * Grupo: ____
 * Integrante(s): ______________________________
 * ...
 */
```
Comentario inicial: nombre del archivo, grupo e integrantes (**debes completarlos**), y la aclaración de que se usan arreglos paralelos.

```c
#ifndef FUNCIONES_H
#define FUNCIONES_H
```
Si `FUNCIONES_H` todavía no está definido, lo define y sigue. Junto con el `#endif` del final,
evita que este archivo se copie dos veces si se incluye dos veces (eso daría error al compilar).
Es la forma estándar de escribir un `.h`.

```c
#include <stdio.h>
```
Se incluye porque algunos prototipos usan el tipo `FILE` (archivo), que está definido en `stdio.h`.

```c
#define ARCHIVO_CATALOGO   "catalogo.txt"
#define ARCHIVO_RESULTADOS "resultados.txt"
#define MAX_TEXTO          100
```
Constantes: donde el código diga `ARCHIVO_CATALOGO`, el compilador pone `"catalogo.txt"`, y así
con las demás. `MAX_TEXTO` es el tamaño máximo de un nombre o una categoría (100 caracteres).

```c
/* Archivo de entrada */
void crearArchivoCatalogo(char nombreArchivo[]);
FILE *abrirCatalogo(char nombreArchivo[]);
int leerCantidad(FILE *archivo);
int leerArticulos(FILE *archivo, int n, int ids[], char *nombres[],
                  char *categorias[], int cantidades[], int precios[]);
```
Prototipos de las funciones que trabajan con `catalogo.txt`:
- `crearArchivoCatalogo`: crea el archivo con los datos del enunciado.
- `abrirCatalogo`: abre el archivo (y si no existe, primero lo crea). Devuelve el archivo abierto (`FILE *`).
- `leerCantidad`: lee la primera línea (la cantidad).
- `leerArticulos`: lee los artículos y los guarda en los arreglos. Devuelve cuántos cargó.
- `char *nombres[]` significa "un arreglo de textos" (cada posición guarda la dirección de un texto).

```c
/* Memoria dinamica */
int *crearArregloEnteros(int n);
char **crearArregloTextos(int n);
void liberarMemoria(int n, int ids[], char *nombres[], char *categorias[],
                    int cantidades[], int precios[], int posiciones[]);
```
- `crearArregloEnteros`: pide memoria para `n` enteros y devuelve su dirección (`int *`).
- `crearArregloTextos`: pide memoria para `n` textos y devuelve su dirección (`char **`, es decir, "dirección de un arreglo de textos").
- `liberarMemoria`: devuelve toda la memoria pedida.

```c
/* Mostrar datos */
void mostrarArticulo(FILE *salida, int i, int ids[], char *nombres[],
                     char *categorias[], int cantidades[], int precios[]);
void mostrarCatalogo(FILE *salida, int n, int ids[], char *nombres[],
                     char *categorias[], int cantidades[], int precios[]);
```
Muestran un artículo o el catálogo completo en `salida`, que puede ser la pantalla o un archivo.

```c
/* Ordenamiento por ID (ascendente) */
void intercambiar(...);
void insertionSort(...);
void selectionSort(...);
void bubbleSort(...);
```
`intercambiar` cambia de lugar dos artículos. Los otros tres son los algoritmos de ordenamiento vistos en clases.

```c
/* Busqueda */
int busquedaBinaria(int ids[], int n, int buscado, int *comparaciones);
int busquedaSecuencialCategoria(char *categorias[], int n, char buscada[],
                                int posiciones[], int *comparaciones);
```
- `busquedaBinaria`: devuelve la posición del ID buscado (o -1). En `*comparaciones` deja cuántas comparaciones hizo.
- `busquedaSecuencialCategoria`: guarda en `posiciones[]` dónde están los artículos de esa categoría y devuelve cuántos encontró.
- `int *comparaciones` es un puntero porque la función tiene que **escribir** el número de comparaciones en una variable de `main`.

```c
/* Resultados */
void escribirResultados(...);
void escribirCierre(FILE *salida);

#endif
```
Funciones que escriben el informe final. `#endif` cierra el `#ifndef` del principio.

---

## 3. `funciones.c` (el código de cada función)

### 3.1 Inclusiones

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"
```
- `stdio.h`: archivos y escritura en pantalla (`fopen`, `fclose`, `fprintf`, `fscanf`, `printf`).
- `stdlib.h`: memoria dinámica (`malloc`, `free`).
- `string.h`: textos (`strlen` = largo de un texto, `strcpy` = copiar texto, `strcmp` = comparar textos).
- `"funciones.h"`: nuestro archivo. Va con comillas porque está en la carpeta del proyecto.

### 3.2 `crearArchivoCatalogo`

```c
void crearArchivoCatalogo(char nombreArchivo[])
{
    FILE *archivo = fopen(nombreArchivo, "w");
```
Abre el archivo en modo `"w"` (escribir). Si no existe, lo **crea**.

```c
    if (archivo == NULL) {
        printf("Error: no se pudo crear %s\n", nombreArchivo);
        return;
    }
```
Si no se pudo crear (`fopen` devolvió `NULL`), avisa y sale de la función. (`return;` sin valor porque la función es `void`.)

```c
    fprintf(archivo, "5\n");
    fprintf(archivo, "104;Fuente de poder 500W;Energia;12;34990\n");
    ... (4 líneas más iguales)
```
Cada `fprintf` escribe una línea **dentro del archivo**: primero la cantidad y después los 5 artículos del enunciado.

```c
    fclose(archivo);
}
```
Cierra el archivo (así queda guardado en el disco).

### 3.3 `abrirCatalogo`

```c
FILE *abrirCatalogo(char nombreArchivo[])
{
    FILE *archivo = fopen(nombreArchivo, "r");
```
Intenta abrir el archivo en modo `"r"` (leer).

```c
    if (archivo == NULL) {
        printf("No existe %s, se creara con los datos de ejemplo.\n",
               nombreArchivo);
        crearArchivoCatalogo(nombreArchivo);
        archivo = fopen(nombreArchivo, "r");
    }
    return archivo;
}
```
Si no existe, avisa, lo crea y lo vuelve a abrir para leer. Finalmente devuelve el archivo abierto
(o `NULL` si de todas formas no se pudo). Así se cumple el punto 1 del enunciado: *"Crear el archivo y leer los registros"*.

### 3.4 `leerCantidad`

```c
int leerCantidad(FILE *archivo)
{
    int n;

    if (fscanf(archivo, "%d", &n) != 1) {
        return 0;
    }
    return n;
}
```
- `fscanf` es como `scanf`, pero lee desde un archivo. `"%d"` lee un entero y lo guarda en `n` (por eso `&n`).
- `fscanf` devuelve **cuántos datos logró leer**. Si no es 1 (por ejemplo, la primera línea tiene letras), devuelve 0 para indicar error.
- Si todo está bien, devuelve la cantidad leída.

### 3.5 `leerArticulos`

```c
int leerArticulos(FILE *archivo, int n, int ids[], char *nombres[],
                  char *categorias[], int cantidades[], int precios[])
{
    int i = 0;
    char nombre[MAX_TEXTO];
    char categoria[MAX_TEXTO];
```
- `i` cuenta cuántos artículos se han leído (y también es la posición donde se guarda el siguiente).
- `nombre` y `categoria` son textos temporales donde se lee cada línea.

```c
    while (i < n && fscanf(archivo, "%d;%99[^;];%99[^;];%d;%d", &ids[i],
                           nombre, categoria, &cantidades[i],
                           &precios[i]) == 5) {
```
Repite **mientras** falten artículos (`i < n`) **y** `fscanf` logre leer los 5 datos de una línea.
El formato `"%d;%99[^;];%99[^;];%d;%d"` significa:
- `%d` → un entero (el ID), que se guarda directo en `ids[i]`; luego un `;`.
- `%99[^;]` → texto con **cualquier carácter excepto `;`** (hasta 99 caracteres), que se guarda en `nombre`; luego `;`.
  Se usa en vez de `%s` porque `%s` se detiene en el primer espacio, y los nombres tienen espacios ("Cable HDMI 2.0").
  El 99 evita pasarse del tamaño del arreglo (100 = 99 letras + `'\0'`).
- `%99[^;]` → igual, para la categoría; luego `;`.
- `%d` → el stock, en `cantidades[i]`; luego `;`.
- `%d` → el precio, en `precios[i]`.

Si una línea está mal escrita, `fscanf` no devuelve 5 y la lectura se detiene.
`nombre` y `categoria` no llevan `&` porque son arreglos (un arreglo ya es una dirección).

```c
        nombres[i] = (char *) malloc(strlen(nombre) + 1);
        categorias[i] = (char *) malloc(strlen(categoria) + 1);
```
Pide memoria dinámica **justa** para cada texto: `strlen` da la cantidad de letras y se suma 1 para el `'\0'` final.
Por ejemplo, para "Taller" (6 letras) pide 7 bytes. `(char *)` indica que es memoria para caracteres.

```c
        if (nombres[i] == NULL || categorias[i] == NULL) {
            printf("Error: no hay memoria suficiente.\n");
            free(nombres[i]);
            free(categorias[i]);
            return i;
        }
```
Si no hubo memoria para alguno de los dos, avisa, libera el que sí se pidió (`free(NULL)` no hace nada, así que no hay problema)
y devuelve cuántos artículos alcanzó a cargar.

```c
        strcpy(nombres[i], nombre);
        strcpy(categorias[i], categoria);
        i++;
    }
    return i;
}
```
- `strcpy` copia el texto temporal en la memoria recién pedida. Hay que copiarlo porque `nombre` y `categoria`
  se sobrescriben en la siguiente línea; cada artículo necesita **su propia copia**.
- `i++` pasa a la siguiente posición.
- Al terminar, devuelve cuántos artículos se cargaron **correctamente**.

### 3.6 `crearArregloEnteros` y `crearArregloTextos`

```c
int *crearArregloEnteros(int n)
{
    return (int *) malloc(n * sizeof(int));
}
```
Pide memoria para `n` enteros (`n * sizeof(int)` bytes) y devuelve su dirección. Si no hay memoria, `malloc` devuelve `NULL`.

```c
char **crearArregloTextos(int n)
{
    return (char **) malloc(n * sizeof(char *));
}
```
Pide memoria para `n` **direcciones de texto** (`sizeof(char *)`). Cada posición guardará después la dirección de un nombre o una categoría.

### 3.7 `liberarMemoria`

```c
void liberarMemoria(int n, int ids[], char *nombres[], char *categorias[],
                    int cantidades[], int precios[], int posiciones[])
{
    int i;

    for (i = 0; i < n; i++) {
        free(nombres[i]);
        free(categorias[i]);
    }
```
Primero libera **cada texto** de los `n` artículos cargados. Hay que hacerlo **antes** de liberar
los arreglos `nombres` y `categorias`, porque si no se perderían las direcciones de los textos.

```c
    free(ids);
    free(nombres);
    free(categorias);
    free(cantidades);
    free(precios);
    free(posiciones);
}
```
Luego libera los 6 arreglos. Así se cumple el punto 8 del enunciado: *"Liberar correctamente la memoria dinámica"*.

### 3.8 `mostrarArticulo` y `mostrarCatalogo`

```c
void mostrarArticulo(FILE *salida, int i, int ids[], char *nombres[],
                     char *categorias[], int cantidades[], int precios[])
{
    fprintf(salida, "ID: %d | %s | %s | Stock: %d | Precio: $%d\n",
            ids[i], nombres[i], categorias[i], cantidades[i], precios[i]);
}
```
Escribe una línea con los datos del artículo `i`. Cada `%d`/`%s` se reemplaza, en orden, por los valores que siguen.
Ejemplo: `ID: 101 | Cable HDMI 2.0 | Conectividad | Stock: 45 | Precio: $5990`.
Como `salida` puede ser `stdout` o un archivo, la misma función sirve para la pantalla y para `resultados.txt`.

```c
void mostrarCatalogo(FILE *salida, int n, ...)
{
    int i;

    for (i = 0; i < n; i++) {
        mostrarArticulo(salida, i, ids, nombres, categorias,
                        cantidades, precios);
    }
}
```
Recorre los artículos de 0 a n-1 y muestra cada uno.

### 3.9 `intercambiar`

```c
void intercambiar(int i, int j, ...)
{
    int aux;
    char *auxTexto;

    aux = ids[i];
    ids[i] = ids[j];
    ids[j] = aux;
```
El mismo intercambio con `aux` que se ve en el Bubble Sort de la clase: guardar uno, copiar el otro encima y poner lo guardado.

```c
    auxTexto = nombres[i];
    nombres[i] = nombres[j];
    nombres[j] = auxTexto;
    ... (lo mismo con categorias, cantidades y precios)
}
```
Se repite en los otros 4 arreglos para que el artículo se mueva **completo**. Para los textos se usa
`auxTexto` (tipo `char *`), porque lo que se intercambia es la dirección del texto.

### 3.10 `insertionSort` (el que usa el programa)

Es el mismo código de la clase (diapositiva *"Ordenamiento por inserción en C"*), pero moviendo los 5 arreglos.

```c
    int i, j;
    int actual, cantidadActual, precioActual;
    char *nombreActual, *categoriaActual;
```
`actual` es el ID que se va a insertar (igual que en la clase). Las otras variables guardan el resto de los datos de ese artículo.

```c
    for (i = 1; i < n; i++) {
        actual = ids[i];
        nombreActual = nombres[i];
        categoriaActual = categorias[i];
        cantidadActual = cantidades[i];
        precioActual = precios[i];
```
Parte en `i = 1` (un solo elemento ya está ordenado). Toma el artículo `i` y lo guarda completo.

```c
        j = i - 1;
        while (j >= 0 && ids[j] > actual) {
            ids[j + 1] = ids[j];
            nombres[j + 1] = nombres[j];
            ... (categorias, cantidades, precios)
            j--;
        }
```
Mientras haya elementos a la izquierda y su ID sea mayor que `actual`, los **desplaza** una posición a la derecha.

```c
        ids[j + 1] = actual;
        nombres[j + 1] = nombreActual;
        ... (categorias, cantidades, precios)
    }
```
Pone el artículo guardado en el hueco que quedó.

**Con los IDs del catálogo** `[104, 101, 109, 102, 107]`:

| i | Se inserta | Resultado |
|---|---|---|
| 1 | 101 | `[101, 104, 109, 102, 107]` |
| 2 | 109 | `[101, 104, 109, 102, 107]` |
| 3 | 102 | `[101, 102, 104, 109, 107]` |
| 4 | 107 | `[101, 102, 104, 107, 109]` |

**¿Por qué Insertion Sort?** La clase dice: *"Arreglo pequeño o casi ordenado: inserción puede ser una buena alternativa."*
El catálogo es pequeño. Mejor caso O(n) (si ya está ordenado), promedio y peor caso O(n²).

### 3.11 `selectionSort` (implementado, no se usa en `main`)

```c
    for (i = 0; i < n - 1; i++) {
        menor = i;
        for (j = i + 1; j < n; j++) {
            if (ids[j] < ids[menor]) {
                menor = j;
            }
        }
        if (menor != i) {
            intercambiar(i, menor, ...);
        }
    }
```
- Para cada posición `i`, supone que el menor está en `i`.
- Recorre el resto y, si encuentra un ID menor, recuerda su posición en `menor`.
- Si el menor no estaba en `i`, los intercambia.

Según la clase: O(n²) en mejor, promedio y peor caso; como máximo n-1 intercambios.

### 3.12 `bubbleSort` (implementado, no se usa en `main`)

```c
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (ids[j] > ids[j + 1]) {
                intercambiar(j, j + 1, ...);
            }
        }
    }
```
Igual al código de la clase: compara vecinos y los intercambia si están desordenados.
- `n - 1` pasadas, porque al final de cada pasada el mayor queda en su lugar definitivo.
- `n - 1 - i` comparaciones por pasada, porque los últimos `i` ya están ordenados.
- Para n = 5: 4 + 3 + 2 + 1 = **10 comparaciones**, siempre. O(n²).

### 3.13 `busquedaBinaria`

Es la misma estructura de la diapositiva *"Búsqueda binaria en C"*, más el conteo de comparaciones.

```c
int busquedaBinaria(int ids[], int n, int buscado, int *comparaciones)
{
    int inicio = 0, fin = n - 1, medio;

    *comparaciones = 0;
```
`inicio` y `fin` marcan la zona donde todavía puede estar el ID (al principio, todo el arreglo).
Pone en 0 el contador (la variable de `main`, por eso se escribe `*comparaciones`).

```c
    while (inicio <= fin) {
        medio = inicio + (fin - inicio) / 2;
```
Mientras la zona no esté vacía, calcula el centro. Es **iterativa** porque usa un ciclo `while` (no se llama a sí misma).

```c
        *comparaciones = *comparaciones + 1;
        if (ids[medio] == buscado) {
            return medio;
        }
```
Suma una comparación y pregunta si el del centro es el buscado. Si lo es, devuelve su posición.

```c
        *comparaciones = *comparaciones + 1;
        if (buscado < ids[medio]) {
            fin = medio - 1;
        } else {
            inicio = medio + 1;
        }
    }
    return -1;
}
```
Si no era igual, suma otra comparación y decide la mitad:
- si el buscado es **menor**, sigue en la mitad izquierda (`fin = medio - 1`);
- si no, en la mitad derecha (`inicio = medio + 1`).
Si la zona queda vacía, devuelve -1 (no está).

**Ejemplo del enunciado (ID 107)** en `[101, 102, 104, 107, 109]`:

| Paso | inicio | fin | medio | ids[medio] | Pregunta | Comparaciones |
|---|---|---|---|---|---|---|
| 1 | 0 | 4 | 2 | 104 | ¿104 == 107? No | 1 |
| 1 | | | | | ¿107 < 104? No → inicio = 3 | 2 |
| 2 | 3 | 4 | 3 | 107 | ¿107 == 107? **Sí** | **3** |

Resultado: **índice 3, 3 comparaciones**, igual que en el enunciado. Complejidad O(log n).

### 3.14 `busquedaSecuencialCategoria`

```c
int busquedaSecuencialCategoria(char *categorias[], int n, char buscada[],
                                int posiciones[], int *comparaciones)
{
    int i, encontrados = 0;

    *comparaciones = 0;
    for (i = 0; i < n; i++) {
        *comparaciones = *comparaciones + 1;
        if (strcmp(categorias[i], buscada) == 0) {
            posiciones[encontrados] = i;
            encontrados++;
        }
    }
    return encontrados;
}
```
- Revisa los artículos **uno por uno** (como la búsqueda secuencial de la clase), sumando 1 comparación cada vez.
- `strcmp` compara dos textos y devuelve **0 si son iguales**. Los textos no se pueden comparar con `==`.
- Si coincide, guarda la posición en `posiciones` y suma 1 a `encontrados`.
- A diferencia del ejemplo de la clase, **no se detiene en el primero**: el enunciado pide "buscar artículos" (en plural), y puede haber varios de la misma categoría.
- Devuelve cuántos encontró.

**Ejemplo del enunciado ("Medicion")**: revisa las 5 posiciones → 5 comparaciones; la encuentra en el **índice 4**. Complejidad O(n).

**¿Por qué no es binaria?** Porque el arreglo está ordenado por **ID**, no por categoría (la clase: *"No se puede aplicar correctamente la búsqueda binaria si el arreglo no está ordenado"*).

### 3.15 `escribirResultados`

```c
    int k, p;

    fprintf(salida, "OK>OK\n");
    fprintf(salida, "%d registros cargados en memoria dinamica.\n\n", n);
```
Escribe la marca `OK>OK` (como en el formato del enunciado) y cuántos registros se cargaron.

```c
    fprintf(salida, "-- Catalogo ordenado por ID (Insertion Sort) --\n");
    mostrarCatalogo(salida, n, ids, nombres, categorias, cantidades, precios);
```
Título y catálogo ordenado.

```c
    fprintf(salida, "\n-- Busqueda Binaria Iterativa (ID = %d) --\n", idBuscado);
    if (posID != -1) {
        fprintf(salida, "Resultado: Encontrado en indice %d (comparaciones: %d)\n",
                posID, compID);
        fprintf(salida, "->%s (%d, Stock: %d)\n",
                nombres[posID], precios[posID], cantidades[posID]);
    } else {
        fprintf(salida, "Resultado: No encontrado (comparaciones: %d)\n", compID);
    }
```
Resultado de la búsqueda binaria: si se encontró (posición distinta de -1), muestra el índice, las comparaciones, el nombre, el precio y el stock; si no, dice que no se encontró.

```c
    fprintf(salida, "\n-- Busqueda (Categoria = \"%s\") --\n", categoriaBuscada);
    if (encontrados == 0) {
        fprintf(salida, "Resultado: No encontrado (comparaciones: %d)\n", compCat);
    }
    for (k = 0; k < encontrados; k++) {
        p = posiciones[k];
        fprintf(salida, "Resultado: Encontrado en indice %d (comparaciones: %d)\n",
                p, compCat);
        fprintf(salida, "->%s (%d, Stock: %d)\n",
                nombres[p], precios[p], cantidades[p]);
    }
```
Resultado de la búsqueda por categoría: si no hubo ninguno, lo dice; si hubo, recorre la lista
de posiciones encontradas (`p` es la posición del artículo) y escribe cada uno.

### 3.16 `escribirCierre`

```c
void escribirCierre(FILE *salida)
{
    fprintf(salida, "OK>OK\n");
    fprintf(salida, "Memoria liberada correctamente.\n");
    fprintf(salida, "Fin del programa.\n");
}
```
Mensaje final. `main` la llama **después** de liberar la memoria.

---

## 4. `main.c` (el programa principal)

### 4.1 Comentario inicial (lo pide el enunciado)

```c
/*
 *  Numero de grupo : ____
 *  Integrante(s)   : ______________________________
 *
 *  Comando de compilacion:
 *      gcc -Wall -o catalogo main.c funciones.c
 *
 *  Comando de ejecucion:
 *      ./catalogo
 */
```
Grupo, integrantes, comando de compilación y comando de ejecución.
- `gcc` es el compilador; `-Wall` muestra advertencias útiles; `-o catalogo` es el nombre del ejecutable;
  `main.c funciones.c` son los archivos que se compilan juntos.

### 4.2 Inclusiones

```c
#include <stdio.h>
#include <stdlib.h>
#include "funciones.h"
```
Bibliotecas para pantalla/archivos y memoria, y nuestro archivo de funciones.

### 4.3 Variables

```c
int main()
{
    FILE *archivo, *resultados;
```
`main` es donde empieza el programa. `archivo` será `catalogo.txt` y `resultados` será `resultados.txt`.

```c
    int *ids, *cantidades, *precios;
    char **nombres, **categorias;
    int *posiciones;
```
Los punteros de los arreglos paralelos (se les dará memoria dinámica más abajo).
`char **nombres` es "un arreglo de textos". `posiciones` guardará dónde se encontró la categoría.

```c
    int n, cargados;
    int idBuscado, posID, compID;
    int encontrados, compCat;
    char categoriaBuscada[MAX_TEXTO];
```
- `n`: cantidad que dice el archivo. `cargados`: cuántos se leyeron bien.
- `idBuscado`, `posID`, `compID`: ID a buscar, dónde se encontró y cuántas comparaciones.
- `encontrados`, `compCat`: cuántos de la categoría y cuántas comparaciones.
- `categoriaBuscada`: el texto que escribe el usuario.

### 4.4 Paso 1: crear/abrir el archivo y leer la cantidad

```c
    archivo = abrirCatalogo(ARCHIVO_CATALOGO);
    if (archivo == NULL) {
        printf("Error: no se pudo abrir %s\n", ARCHIVO_CATALOGO);
        return 1;
    }
```
Abre `catalogo.txt` (lo crea si no existe). Si falla, termina con `return 1` (error).

```c
    n = leerCantidad(archivo);
    if (n <= 0) {
        printf("Error: la primera linea debe ser la cantidad de articulos.\n");
        fclose(archivo);
        return 1;
    }
```
Lee la cantidad. Si no es válida, cierra el archivo y termina.

### 4.5 Paso 2: memoria dinámica y carga

```c
    ids = crearArregloEnteros(n);
    cantidades = crearArregloEnteros(n);
    precios = crearArregloEnteros(n);
    posiciones = crearArregloEnteros(n);
    nombres = crearArregloTextos(n);
    categorias = crearArregloTextos(n);
```
Pide memoria dinámica para `n` artículos (el tamaño se sabe recién al leer el archivo; por eso es dinámica).

```c
    if (ids == NULL || cantidades == NULL || precios == NULL ||
        posiciones == NULL || nombres == NULL || categorias == NULL) {
        printf("Error: no se pudo reservar memoria dinamica.\n");
        liberarMemoria(0, ids, nombres, categorias, cantidades, precios,
                       posiciones);
        fclose(archivo);
        return 1;
    }
```
Si alguna reserva falló, libera lo que se alcanzó a pedir (con 0 artículos, porque aún no hay textos) y termina.

```c
    cargados = leerArticulos(archivo, n, ids, nombres, categorias,
                             cantidades, precios);
    fclose(archivo);
```
Lee los artículos y cierra el archivo.

```c
    if (cargados < n) {
        printf("Advertencia: se esperaban %d articulos y se cargaron %d.\n",
               n, cargados);
    }
```
Avisa si el archivo traía menos artículos válidos de los que decía.

### 4.6 Paso 3: mostrar el catálogo

```c
    printf("-- Catalogo original --\n");
    mostrarCatalogo(stdout, cargados, ids, nombres, categorias,
                    cantidades, precios);
```
Muestra en pantalla el catálogo en el orden del archivo.

### 4.7 Paso 4: ordenar

```c
    insertionSort(cargados, ids, nombres, categorias, cantidades, precios);
```
Ordena por ID de menor a mayor.

### 4.8 Paso 5: búsqueda binaria

```c
    printf("\nIngrese el ID a buscar: ");
    if (scanf("%d", &idBuscado) != 1) {
        printf("Error: el ID debe ser un numero entero.\n");
        liberarMemoria(cargados, ...);
        return 1;
    }
    posID = busquedaBinaria(ids, cargados, idBuscado, &compID);
```
Pide el ID (como en la actividad práctica de la clase: *"Solicitar un valor para buscar"*).
Si el usuario no escribe un número, libera la memoria y termina. Si está bien, hace la búsqueda binaria
(ya se puede, porque el arreglo está ordenado). Se pasa `&compID` para que la función escriba ahí las comparaciones.

### 4.9 Paso 6: búsqueda por categoría

```c
    printf("Ingrese la categoria a buscar: ");
    if (scanf("%99s", categoriaBuscada) != 1) {
        ...
    }
    encontrados = busquedaSecuencialCategoria(categorias, cargados,
                                              categoriaBuscada, posiciones,
                                              &compCat);
```
Pide la categoría (`%99s` lee una palabra de hasta 99 letras) y hace la búsqueda secuencial.

### 4.10 Paso 7: mostrar y guardar resultados

```c
    printf("\n");
    escribirResultados(stdout, ...);
```
Escribe el informe en la pantalla.

```c
    resultados = fopen(ARCHIVO_RESULTADOS, "w");
    if (resultados != NULL) {
        escribirResultados(resultados, ...);
    } else {
        printf("Error: no se pudo crear %s\n", ARCHIVO_RESULTADOS);
    }
```
Crea `resultados.txt` y escribe **el mismo informe** dentro. Si no se puede crear, avisa.

### 4.11 Paso 8: liberar memoria y terminar

```c
    liberarMemoria(cargados, ids, nombres, categorias, cantidades, precios,
                   posiciones);
```
Devuelve toda la memoria dinámica.

```c
    escribirCierre(stdout);
    if (resultados != NULL) {
        escribirCierre(resultados);
        fclose(resultados);
        printf("\nResultados guardados en %s\n", ARCHIVO_RESULTADOS);
    }

    return 0;
}
```
Escribe la confirmación en pantalla y en el archivo, cierra `resultados.txt` y termina con `return 0` (todo bien).

---

## 5. `resultados.txt` (ejecutando con ID 107 y categoría Medicion)

```
OK>OK
5 registros cargados en memoria dinamica.

-- Catalogo ordenado por ID (Insertion Sort) --
ID: 101 | Cable HDMI 2.0 | Conectividad | Stock: 45 | Precio: $5990
ID: 102 | Pasta Termica 4g | Refrigeracion | Stock: 30 | Precio: $4500
ID: 104 | Fuente de poder 500W | Energia | Stock: 12 | Precio: $34990
ID: 107 | Soldador Cautin 60W | Taller | Stock: 6 | Precio: $15990
ID: 109 | Multimetro Digital | Medicion | Stock: 8 | Precio: $24990

-- Busqueda Binaria Iterativa (ID = 107) --
Resultado: Encontrado en indice 3 (comparaciones: 3)
->Soldador Cautin 60W (15990, Stock: 6)

-- Busqueda (Categoria = "Medicion") --
Resultado: Encontrado en indice 4 (comparaciones: 5)
->Multimetro Digital (24990, Stock: 8)
OK>OK
Memoria liberada correctamente.
Fin del programa.
```

| Lo que pide el enunciado | Dónde aparece |
|---|---|
| Cantidad de registros cargados | `5 registros cargados en memoria dinamica.` |
| Catálogo ordenado por ID | Las 5 líneas `ID: ...` en orden 101, 102, 104, 107, 109 |
| Resultado de la búsqueda binaria | `Encontrado en indice 3` |
| Resultado de la búsqueda por categoría | `Encontrado en indice 4` |
| Comparaciones de cada búsqueda | `(comparaciones: 3)` y `(comparaciones: 5)` |
| Confirmación de liberación de memoria | `Memoria liberada correctamente.` |

---

## 6. Recorrido completo del programa

```
./catalogo
   ├─ abrirCatalogo ............... abre catalogo.txt (o lo crea)
   ├─ leerCantidad ................ lee "5"
   ├─ crearArregloEnteros/Textos .. malloc de los arreglos
   ├─ leerArticulos ............... llena los arreglos (malloc para cada texto)
   ├─ mostrarCatalogo ............. catálogo original
   ├─ insertionSort ............... ordena por ID
   ├─ scanf ID → busquedaBinaria .. 107 → índice 3, 3 comparaciones
   ├─ scanf categoría → busquedaSecuencialCategoria .. "Medicion" → índice 4, 5 comparaciones
   ├─ escribirResultados .......... pantalla y resultados.txt
   ├─ liberarMemoria .............. free de todo
   └─ escribirCierre .............. "Memoria liberada correctamente."
```

---

## 7. Preguntas típicas de interrogación

**¿Por qué memoria dinámica?**
Porque la cantidad de artículos se conoce recién al leer el archivo. Se pide exactamente esa memoria con `malloc` y al final se devuelve con `free`.

**¿Qué son los arreglos paralelos?**
Cinco arreglos donde la posición `i` es el mismo artículo. Por eso, al ordenar, hay que mover los cinco juntos.

**¿Por qué Insertion Sort?**
Porque el catálogo es pequeño, e inserción es buena alternativa para arreglos pequeños o casi ordenados.
Mejor caso O(n), promedio y peor caso O(n²). Bubble Sort y Selection Sort también están implementados;
Selection siempre hace O(n²) comparaciones aunque el arreglo ya esté ordenado.

**¿Cuándo se puede usar la búsqueda binaria?**
Solo cuando el arreglo está **ordenado** por el dato que se busca. Por eso se busca por ID después de ordenar por ID. Es O(log n).

**¿Por qué la búsqueda por categoría es secuencial?**
Porque el arreglo está ordenado por ID, no por categoría, así que la binaria descartaría mitades equivocadas.
La secuencial no necesita orden. Es O(n).

**¿Cómo se cuentan las comparaciones en la binaria?**
Cada vez que se compara con el valor buscado: primero `==` y, si no es igual, `<`. Para 107: 104 == 107 (1), 107 < 104 (2), 107 == 107 (3) → 3.

**¿Por qué 5 comparaciones en la categoría?**
Porque revisa los 5 artículos (no se detiene en el primero, por si hay más de esa categoría).

**¿Iterativa o recursiva?**
Iterativa: usa un `while`. Una recursiva sería una función que se llama a sí misma.

**¿Por qué `strcmp` y no `==` para textos?**
Porque `==` compararía direcciones de memoria y no las letras. `strcmp` devuelve 0 si los textos son iguales.

**¿Por qué primero se liberan los textos y después los arreglos?**
Porque las direcciones de los textos están guardadas dentro de `nombres` y `categorias`. Si se liberan esos arreglos primero, se pierden esas direcciones y los textos quedarían sin liberar.

**Si solo se hace una búsqueda, ¿conviene ordenar?** (Ejercicio 6 de la clase)
Para una sola búsqueda, ordenar puede no convenir (ordenar cuesta O(n²) con inserción y la secuencial es O(n)).
Aquí se ordena porque el enunciado lo pide y porque, si se hicieran muchas búsquedas, ordenar una vez y buscar con binaria conviene.
