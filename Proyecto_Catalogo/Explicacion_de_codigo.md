# Explicación del código, línea por línea

**Proyecto de Programación 2: Gestión de un catálogo con ordenamiento y búsqueda en C (INF-123)**

Este documento explica **cada línea** del programa como si nunca hubieras programado.
Primero hay un pequeño glosario con los conceptos básicos. Después se recorre cada
archivo en el orden en que conviene leerlo:

1. `catalogo.txt` (los datos de entrada)
2. `funciones.h` (la "lista" de funciones)
3. `funciones.c` (cómo trabaja cada función)
4. `main.c` (el programa principal, el que coordina todo)
5. `resultados.txt` (lo que el programa escribe al final)

Al final hay una sección de **preguntas típicas de interrogación** con sus respuestas.

---

## 0. Glosario: lo mínimo que hay que saber

| Concepto | Explicación sencilla |
|---|---|
| **Programa en C** | Un texto con instrucciones que un *compilador* (`gcc`) traduce a un archivo ejecutable que el computador entiende. |
| **Compilar** | Traducir el código a un programa ejecutable. Comando: `gcc -Wall -Wextra -std=c99 -o catalogo main.c funciones.c`. |
| **Ejecutar** | Poner a funcionar el programa ya compilado: `./catalogo`. |
| **Comentario** | Texto que el compilador **ignora**; sirve para que las personas entiendan el código. En C se escribe entre `/*` y `*/`. |
| **Variable** | Una "cajita" con nombre donde se guarda un dato. Ej: `int n;` crea una cajita llamada `n` que guarda un número entero. |
| **Tipo de dato** | Qué clase de dato guarda una variable. `int` = número entero (5, 107, -3). `char` = un carácter (una letra). `char *` = un texto (una cadena de letras). `FILE *` = un archivo abierto. `long` = entero que puede ser más grande. |
| **Arreglo** | Una fila de cajitas del mismo tipo, numeradas desde **0**. Si `ids` es un arreglo, `ids[0]` es la primera cajita, `ids[1]` la segunda, etc. |
| **Arreglos paralelos** | Varios arreglos donde la **misma posición** corresponde al **mismo artículo**. `ids[2]`, `nombres[2]`, `categorias[2]`, `cantidades[2]` y `precios[2]` son todos datos del tercer artículo. |
| **Cadena (texto)** | En C un texto es un arreglo de `char` que termina con un carácter especial invisible `'\0'` (el "fin de texto"). |
| **Puntero** | Una variable que guarda una **dirección de memoria** (dónde está guardado otro dato), no el dato en sí. Se declara con `*`, por ejemplo `int *ids`. |
| **`&variable`** | "La dirección de `variable`". Se usa para que una función pueda **modificar** una variable que no es suya. |
| **`*puntero`** | "Lo que hay en la dirección guardada en `puntero`". |
| **Memoria dinámica** | Memoria que se pide **mientras el programa corre**, del tamaño exacto que se necesita (con `malloc` o `calloc`), y que se debe devolver al final con `free`. |
| **`malloc(bytes)`** | Pide al sistema un bloque de memoria de ese tamaño. Devuelve su dirección, o `NULL` si no hubo memoria. |
| **`calloc(cantidad, tamaño)`** | Igual que `malloc`, pero además llena la memoria con ceros (para punteros, significa que todos quedan en `NULL`). |
| **`free(puntero)`** | Devuelve la memoria pedida. Si no se hace, hay una "fuga de memoria". |
| **`NULL`** | Valor especial que significa "este puntero no apunta a nada". |
| **`sizeof(tipo)`** | Cuántos bytes ocupa un tipo. Ej: `sizeof(int)` normalmente es 4. |
| **Función** | Un bloque de código con nombre que hace una tarea. Recibe datos (parámetros) y puede devolver un resultado (`return`). |
| **Prototipo** | La "firma" de una función: su nombre, qué recibe y qué devuelve, sin el código interno. |
| **`void`** | "Nada". Una función `void` no devuelve ningún valor. |
| **`const`** | "Constante": el dato **no se va a modificar** dentro de la función. Es una protección. |
| **`static`** (en una función) | La función solo se puede usar dentro del archivo donde está escrita. |
| **`if` / `else`** | "Si pasa esto, haz esto; si no, haz esto otro". |
| **`for`** | Repetir algo un número conocido de veces. `for (i = 0; i < n; i++)` repite con `i` = 0, 1, 2, …, n-1. |
| **`while`** | Repetir algo **mientras** una condición sea verdadera. |
| **`return`** | Termina la función y entrega un valor a quien la llamó. |
| **`i++`** | Sumar 1 a `i`. `j--` resta 1 a `j`. |
| **`==` / `!=`** | "Es igual a" / "es distinto de". (Un solo `=` es **asignar**, no comparar). |
| **`&&` / `\|\|` / `!`** | "y" / "o" / "no". |
| **`stdout`** | La pantalla (salida estándar). |
| **`printf` / `fprintf`** | `printf` escribe en pantalla. `fprintf` escribe en el flujo que le indiques (pantalla o archivo). |
| **Formatos de `printf`** | `%d` = entero, `%s` = texto, `%c` = un carácter, `\n` = salto de línea, `\"` = comillas dentro de un texto. |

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

- **Línea 1 (`5`)**: cuántos artículos vienen en el archivo.
- **Líneas 2 a 6**: un artículo por línea. Los campos van separados por punto y coma (`;`) en este orden:
  `identificador ; nombre ; categoría ; cantidad (stock) ; precio`.
  Por ejemplo, `104;Fuente de poder 500W;Energia;12;34990` significa: ID 104, nombre
  "Fuente de poder 500W", categoría "Energia", 12 unidades, precio $34990.
- Los artículos **no** vienen ordenados por ID (104, 101, 109, 102, 107). El programa los ordena después.

---

## 2. `funciones.h` (archivo de cabecera)

Un archivo `.h` ("header" o cabecera) es como el **índice** de un libro: dice qué funciones
existen, pero no cómo funcionan. `main.c` y `funciones.c` lo incluyen para "conocer" esas funciones.

```c
/*
 * funciones.h
 * Proyecto de Programacion 2 - INF-123 Programacion S3
 * Gestion de un catalogo mediante algoritmos de ordenamiento y busqueda en C.
 *
 * Grupo: ____
 * Integrante(s): ______________________________
 *
 * Prototipos de las funciones utilizadas por main.c.
 * Cada articulo se representa mediante ARREGLOS PARALELOS (un arreglo por
 * campo), todos reservados con memoria dinamica. La posicion i de cada
 * arreglo corresponde al mismo articulo.
 */
```
Todo esto es un **comentario** (empieza con `/*` y termina con `*/`). El compilador lo ignora.
Dice qué es el archivo, el grupo y los integrantes (que tienes que completar), y aclara que cada
artículo se guarda en arreglos paralelos.

```c
#ifndef FUNCIONES_H
#define FUNCIONES_H
```
- `#ifndef FUNCIONES_H` significa "si **todavía no** está definida la palabra `FUNCIONES_H`…".
- `#define FUNCIONES_H` la define.
- Junto con el `#endif` del final, esto se llama **guarda de inclusión**: evita que el contenido
  del archivo se copie dos veces si alguien lo incluye dos veces (eso daría error de compilación).
  Las líneas que empiezan con `#` son instrucciones para el **preprocesador**, que actúa antes de compilar.

```c
#include <stdio.h>
```
Incluye la biblioteca estándar de entrada/salida. Se necesita aquí porque algunos prototipos usan el
tipo `FILE` (archivo), que está definido en `stdio.h`.

```c
#define ARCHIVO_CATALOGO   "catalogo.txt"
#define ARCHIVO_RESULTADOS "resultados.txt"
#define MAX_LINEA          256
#define MAX_TEXTO          100
```
`#define NOMBRE valor` crea una **constante**: en todo el código, donde diga `NOMBRE` el
compilador pondrá `valor`. Así, si hay que cambiar algo, se cambia en un solo lugar.
- `ARCHIVO_CATALOGO`: nombre del archivo de entrada.
- `ARCHIVO_RESULTADOS`: nombre del archivo de salida.
- `MAX_LINEA`: máximo de caracteres que se leen por línea del archivo (256).
- `MAX_TEXTO`: máximo de caracteres para un nombre o una categoría (100).

```c
/* ---------- Archivo de entrada ---------- */
int  crearArchivoCatalogo(const char *nombreArchivo);
int  existeArchivo(const char *nombreArchivo);
int  leerCantidadRegistros(FILE *archivo);
```
- La primera línea es un comentario que agrupa las funciones relacionadas con el archivo de entrada.
- Cada una de las otras líneas es un **prototipo** (nombre + parámetros + tipo que devuelve, terminado en `;`):
  - `crearArchivoCatalogo`: recibe el nombre del archivo y lo crea con los datos de ejemplo. Devuelve `int` (1 = bien, 0 = error).
  - `existeArchivo`: recibe un nombre y devuelve 1 si el archivo existe, 0 si no.
  - `leerCantidadRegistros`: recibe un archivo abierto y devuelve el número de la primera línea.

```c
/* ---------- Memoria dinamica ---------- */
int  reservarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                     int **cantidades, int **precios);
void liberarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                    int **cantidades, int **precios);
char *copiarTexto(const char *texto);
```
- `reservarMemoria`: pide memoria para los 5 arreglos (para `n` artículos).
  - ¿Por qué `int **ids` (dos asteriscos)? Porque la función tiene que **cambiar** el puntero `ids`
    que vive en `main` (para que apunte a la memoria nueva). Para modificar una variable de otra
    función se le pasa su dirección; la dirección de un `int *` es un `int **`.
  - Lo mismo pasa con `char ***nombres`: `nombres` es un arreglo de textos (`char **`), y para
    modificarlo desde otra función se pasa su dirección (`char ***`).
- `liberarMemoria`: devuelve toda esa memoria. Es `void` porque no devuelve nada.
- `copiarTexto`: crea una copia de un texto en memoria dinámica y devuelve un puntero a esa copia.

```c
/* ---------- Carga de datos ---------- */
int  cargarCatalogo(const char *nombreArchivo, int *n, int **ids,
                    char ***nombres, char ***categorias,
                    int **cantidades, int **precios);
int  procesarLinea(char *linea, int *id, char *nombre, char *categoria,
                   int *cantidad, int *precio);
void quitarSaltoLinea(char *texto);
```
- `cargarCatalogo`: abre el archivo, lee todo y llena los arreglos. En `*n` deja cuántos artículos cargó.
- `procesarLinea`: separa una línea `104;Fuente...;Energia;12;34990` en sus 5 datos.
- `quitarSaltoLinea`: borra el "Enter" (salto de línea) del final de un texto.

```c
/* ---------- Visualizacion ---------- */
void mostrarCatalogo(FILE *salida, int n, const int ids[], char *nombres[],
                     char *categorias[], const int cantidades[],
                     const int precios[]);
void mostrarArticulo(FILE *salida, int i, const int ids[], char *nombres[],
                     char *categorias[], const int cantidades[],
                     const int precios[]);
```
- `mostrarCatalogo`: escribe todos los artículos en `salida` (que puede ser la pantalla o un archivo).
- `mostrarArticulo`: escribe un solo artículo, el de la posición `i`.
- `const int ids[]` significa "un arreglo de enteros que esta función **solo lee**, no modifica".

```c
/* ---------- Ordenamiento (por ID ascendente) ---------- */
void intercambiar(int i, int j, int ids[], char *nombres[], char *categorias[],
                  int cantidades[], int precios[]);
void insertionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[]);
void selectionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[]);
void bubbleSort(int n, int ids[], char *nombres[], char *categorias[],
                int cantidades[], int precios[]);
```
- `intercambiar`: cambia de lugar el artículo `i` con el artículo `j` en los 5 arreglos.
- `insertionSort`, `selectionSort`, `bubbleSort`: tres algoritmos para ordenar por ID de menor a mayor.
  El programa usa `insertionSort`; los otros dos están implementados para comparar.
  Aquí no hay `const` porque estas funciones **sí modifican** los arreglos.

```c
/* ---------- Busqueda ---------- */
int  busquedaBinariaIterativa(int n, const int ids[], int idBuscado,
                              int *comparaciones);
int  busquedaSecuencialCategoria(int n, char *categorias[],
                                 const char *categoriaBuscada,
                                 int indices[], int *comparaciones);
```
- `busquedaBinariaIterativa`: busca un ID. Devuelve la posición donde lo encontró (o -1).
  En `*comparaciones` deja cuántas comparaciones hizo (por eso es un puntero: la función escribe ahí).
- `busquedaSecuencialCategoria`: busca todos los artículos de una categoría. Guarda sus posiciones
  en `indices[]` y devuelve cuántos encontró.

```c
/* ---------- Reportes de busqueda ---------- */
void reportarBusquedaID(FILE *salida, int idBuscado, int indice,
                        int comparaciones, char *nombres[],
                        const int cantidades[], const int precios[]);
void reportarBusquedaCategoria(FILE *salida, const char *categoria,
                               const int indices[], int encontrados,
                               int comparaciones, char *nombres[],
                               const int cantidades[], const int precios[]);
```
Estas dos funciones **escriben** (en pantalla o archivo) el resultado de cada búsqueda, con el formato pedido.

```c
#endif
```
Cierra el `#ifndef` del principio (fin de la guarda de inclusión).

---

## 3. `funciones.c` (el código de cada función)

### 3.1 Encabezado e inclusiones

```c
/*
 * funciones.c
 * ...
 * Implementacion de las funciones declaradas en funciones.h.
 */
```
Comentario inicial: nombre del archivo, grupo, integrantes y para qué sirve.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"
```
- `stdio.h`: para archivos y `printf`/`fprintf`/`fgets`/`sscanf`.
- `stdlib.h`: para memoria dinámica (`malloc`, `calloc`, `free`).
- `string.h`: para trabajar con textos (`strlen`, `strcpy`, `strcmp`, `strcspn`).
- `"funciones.h"`: nuestro propio archivo de cabecera. Se escribe con comillas (no con `< >`)
  porque está en la carpeta del proyecto y no es del sistema.

```c
/* =====================================================================
 *  ARCHIVO DE ENTRADA
 * ===================================================================== */
```
Comentario decorativo que marca el inicio de una sección. (Hay varios así en el archivo; solo
sirven para ordenar visualmente el código.)

### 3.2 `existeArchivo`

```c
/* Retorna 1 si el archivo existe (se puede abrir para lectura), 0 si no. */
int existeArchivo(const char *nombreArchivo)
{
```
- Comentario que explica la función.
- `int existeArchivo(const char *nombreArchivo)`: la función se llama `existeArchivo`, recibe el
  nombre del archivo (texto) y devuelve un entero.
- `{` abre el cuerpo (el código) de la función.

```c
    FILE *archivo = fopen(nombreArchivo, "r");
```
`fopen` intenta **abrir** el archivo. `"r"` significa *read* (leer). Si el archivo existe,
devuelve un puntero al archivo abierto; si no existe, devuelve `NULL`. El resultado se guarda en `archivo`.

```c
    if (archivo == NULL) {
        return 0;
    }
```
Si no se pudo abrir (es `NULL`), el archivo no existe: la función termina y devuelve 0.

```c
    fclose(archivo);
    return 1;
}
```
- Si llegamos aquí, el archivo sí existe. `fclose` lo **cierra** (siempre hay que cerrar lo que se abre).
- Devuelve 1 ("sí existe").
- `}` cierra la función.

### 3.3 `crearArchivoCatalogo`

```c
/* Crea el archivo catalogo.txt con los datos del enunciado.
 * Primera linea: cantidad de articulos. Luego un registro por linea:
 * id;nombre;categoria;cantidad;precio
 * Retorna 1 si se creo correctamente, 0 si hubo error. */
int crearArchivoCatalogo(const char *nombreArchivo)
{
```
Comentario explicativo y comienzo de la función. Recibe el nombre del archivo a crear.

```c
    FILE *archivo = fopen(nombreArchivo, "w");
```
Abre el archivo en modo `"w"` (*write*, escribir). Si no existe, lo **crea**; si existe, lo deja vacío para escribirlo de nuevo.

```c
    if (archivo == NULL) {
        return 0;
    }
```
Si no se pudo crear (por ejemplo, por falta de permisos), devuelve 0 (error).

```c
    fprintf(archivo, "5\n");
    fprintf(archivo, "104;Fuente de poder 500W;Energia;12;34990\n");
    fprintf(archivo, "101;Cable HDMI 2.0;Conectividad;45;5990\n");
    fprintf(archivo, "109;Multimetro Digital;Medicion;8;24990\n");
    fprintf(archivo, "102;Pasta Termica 4g;Refrigeracion;30;4500\n");
    fprintf(archivo, "107;Soldador Cautin 60W;Taller;6;15990\n");
```
Cada `fprintf` escribe una línea dentro del archivo (`\n` = salto de línea). La primera escribe
la cantidad (5) y las demás escriben los 5 artículos del enunciado.

```c
    fclose(archivo);
    return 1;
}
```
Cierra el archivo (así se guarda todo en el disco) y devuelve 1 (éxito).

### 3.4 `leerCantidadRegistros`

```c
/* Lee la primera linea del archivo (cantidad de registros).
 * Retorna la cantidad (> 0) o -1 si la linea no es valida. */
int leerCantidadRegistros(FILE *archivo)
{
    char linea[MAX_LINEA];
    int cantidad;
    char extra;
```
- Recibe un archivo **ya abierto**.
- `char linea[MAX_LINEA];` crea un arreglo de 256 caracteres para guardar el texto de la línea.
- `int cantidad;` guardará el número leído.
- `char extra;` sirve para detectar si hay "basura" después del número (se explica abajo).

```c
    if (fgets(linea, MAX_LINEA, archivo) == NULL) {
        return -1;
    }
```
`fgets` lee **una línea** del archivo y la guarda en `linea` (como máximo 256 caracteres).
Si devuelve `NULL` es porque el archivo estaba vacío: se devuelve -1 (error).

```c
    /* Debe haber exactamente un entero positivo en la linea */
    if (sscanf(linea, "%d %c", &cantidad, &extra) != 1 || cantidad <= 0) {
        return -1;
    }
```
- `sscanf` "lee" datos desde un texto según un formato. `"%d %c"` significa: "un entero, luego
  espacios (si hay), y luego un carácter".
- `sscanf` devuelve **cuántos datos logró leer**:
  - Si la línea es `"5"`, lee solo el entero → devuelve 1 → correcto.
  - Si la línea es `"5abc"`, lee el entero **y** el carácter `a` → devuelve 2 → hay basura → error.
  - Si la línea es `"hola"`, no lee nada → devuelve 0 → error.
- `|| cantidad <= 0`: también es error si el número es 0 o negativo.
- En caso de error devuelve -1.

```c
    return cantidad;
}
```
Si todo estuvo bien, devuelve la cantidad leída.

### 3.5 `reservarMemoria`

```c
/* Reserva los arreglos paralelos para n articulos.
 * ... */
int reservarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                    int **cantidades, int **precios)
{
```
Recibe `n` (cuántos artículos) y las **direcciones** de los 5 punteros de `main`, para poder hacer que apunten a la memoria nueva.

```c
    *ids        = (int *)  malloc(n * sizeof(int));
```
- `n * sizeof(int)`: bytes necesarios para `n` enteros (por ejemplo, 5 × 4 = 20 bytes).
- `malloc(...)` pide esa memoria y devuelve su dirección.
- `(int *)` le dice al compilador "trata esa dirección como dirección de enteros" (se llama *cast*).
- `*ids = ...` guarda la dirección en el puntero `ids` que está en `main`.

```c
    *nombres    = (char **)calloc(n, sizeof(char *));
    *categorias = (char **)calloc(n, sizeof(char *));
```
- Se pide espacio para `n` **punteros a texto** (cada nombre será un texto aparte).
- Se usa `calloc` porque deja todos los punteros en `NULL`. Así, si algo sale mal a mitad de
  camino, se puede liberar sin peligro (hacer `free(NULL)` no hace nada).

```c
    *cantidades = (int *)  malloc(n * sizeof(int));
    *precios    = (int *)  malloc(n * sizeof(int));
```
Igual que `ids`: un arreglo de `n` enteros para el stock y otro para los precios.

```c
    if (*ids == NULL || *nombres == NULL || *categorias == NULL ||
        *cantidades == NULL || *precios == NULL) {
        liberarMemoria(0, ids, nombres, categorias, cantidades, precios);
        return 0;
    }
```
Si **alguna** reserva falló (devolvió `NULL`), se libera lo que sí se alcanzó a reservar (para no
dejar memoria perdida) y se devuelve 0 (error). Se pasa `0` como cantidad porque todavía no hay
textos guardados que liberar.

```c
    return 1;
}
```
Si todo salió bien, devuelve 1.

### 3.6 `liberarMemoria`

```c
void liberarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                    int **cantidades, int **precios)
{
    int i;
```
Recibe cuántos artículos hay (`n`) y las direcciones de los punteros. `int i;` es un contador para los ciclos.

```c
    if (*nombres != NULL) {
        for (i = 0; i < n; i++) {
            free((*nombres)[i]);
        }
    }
```
- Si el arreglo de nombres existe…
- …recorre cada artículo (`i` = 0, 1, …, n-1) y libera el texto de cada nombre.
- `(*nombres)[i]` significa "el nombre número `i`". Los paréntesis son necesarios para que primero
  se tome el arreglo (`*nombres`) y después la posición `[i]`.
- **Importante:** primero se liberan los textos de adentro y después el arreglo que los contiene.
  Si se hiciera al revés, se perdería la dirección de los textos y quedarían sin liberar.

```c
    if (*categorias != NULL) {
        for (i = 0; i < n; i++) {
            free((*categorias)[i]);
        }
    }
```
Lo mismo, pero con los textos de las categorías.

```c
    free(*ids);
    free(*nombres);
    free(*categorias);
    free(*cantidades);
    free(*precios);
```
Libera los 5 arreglos.

```c
    *ids = NULL;
    *nombres = NULL;
    *categorias = NULL;
    *cantidades = NULL;
    *precios = NULL;
}
```
Deja los 5 punteros de `main` en `NULL`. Así no quedan "punteros colgantes" (que apuntan a memoria
ya devuelta). Además `main` usa esto para **confirmar** que la memoria se liberó.

### 3.7 `copiarTexto`

```c
/* Reserva memoria exacta para una copia del texto y la retorna
 * (equivalente a strdup, que no es parte del estandar C99). */
char *copiarTexto(const char *texto)
{
```
Recibe un texto y devuelve (`char *`) una copia guardada en memoria dinámica.

```c
    char *copia = (char *)malloc(strlen(texto) + 1);
```
- `strlen(texto)` cuenta las letras del texto (sin contar el `'\0'` final).
- Se suma `+ 1` para que quepa el `'\0'` que marca el fin del texto.
- Se pide exactamente esa memoria. Por ejemplo, para "Taller" (6 letras) se piden 7 bytes.

```c
    if (copia != NULL) {
        strcpy(copia, texto);
    }
    return copia;
}
```
Si se obtuvo la memoria, `strcpy` copia el texto en ella. Luego se devuelve la copia (o `NULL` si no hubo memoria).

**¿Por qué copiar?** Porque `nombre` y `categoria` en `cargarCatalogo` son variables temporales
que se sobrescriben con cada línea leída. Cada artículo necesita **su propia** copia del texto.

### 3.8 `quitarSaltoLinea`

```c
/* Elimina el salto de linea final ("\n" o "\r\n") de una cadena. */
void quitarSaltoLinea(char *texto)
{
    texto[strcspn(texto, "\r\n")] = '\0';
}
```
- `fgets` deja el "Enter" (`\n`) al final del texto leído. En archivos creados en Windows también
  aparece un `\r` antes.
- `strcspn(texto, "\r\n")` devuelve la **posición** del primer `\r` o `\n` (o el largo del texto si no hay ninguno).
- En esa posición se pone `'\0'`, lo que "corta" el texto ahí. Así queda sin el salto de línea.

### 3.9 `procesarLinea`

```c
int procesarLinea(char *linea, int *id, char *nombre, char *categoria,
                  int *cantidad, int *precio)
{
    char extra;
    int leidos;
```
Recibe la línea de texto y lugares donde dejar los 5 datos. `extra` detecta texto sobrante y `leidos` guarda cuántos datos se leyeron.

```c
    quitarSaltoLinea(linea);
```
Le quita el Enter del final a la línea.

```c
    leidos = sscanf(linea, "%d;%99[^;];%99[^;];%d;%d %c",
                    id, nombre, categoria, cantidad, precio, &extra);
```
`sscanf` separa la línea según este formato:
- `%d` → un entero (el ID), seguido de `;`
- `%99[^;]` → texto de hasta 99 caracteres formado por **cualquier cosa menos `;`** (el nombre), seguido de `;`.
  Se usa esto (y no `%s`) porque `%s` se detiene en los espacios, y los nombres tienen espacios
  ("Cable HDMI 2.0"). El `99` evita escribir fuera del arreglo (que mide 100: 99 letras + `'\0'`).
- `%99[^;]` → lo mismo para la categoría, seguido de `;`
- `%d` → la cantidad, seguida de `;`
- `%d` → el precio
- ` %c` → si después hay algún carácter que no sea espacio, se guarda en `extra` (significa que la línea trae basura).

`id`, `cantidad` y `precio` ya son punteros, por eso no llevan `&`. `nombre` y `categoria` son
arreglos, que ya funcionan como direcciones. Solo `extra` es una variable normal y necesita `&`.

```c
    /* Deben leerse exactamente 5 campos (6 indicaria texto sobrante) */
    if (leidos != 5) {
        return 0;
    }
```
Si no se leyeron exactamente 5 datos, la línea está mal escrita → devuelve 0.

```c
    if (*id <= 0 || *cantidad < 0 || *precio < 0) {
        return 0;
    }
    return 1;
}
```
Además, el ID debe ser positivo y la cantidad y el precio no pueden ser negativos. Si todo está bien, devuelve 1.

### 3.10 `cargarCatalogo` (la función que lee todo el archivo)

```c
int cargarCatalogo(const char *nombreArchivo, int *n, int **ids,
                   char ***nombres, char ***categorias,
                   int **cantidades, int **precios)
{
    FILE *archivo;
    char linea[MAX_LINEA];
    char nombre[MAX_TEXTO], categoria[MAX_TEXTO];
    int id, cantidad, precio;
    int declarados, cargados = 0, numLinea = 1;
    int i, repetido;
```
Variables que se usan:
- `archivo`: el archivo abierto.
- `linea`: el texto de cada línea leída.
- `nombre`, `categoria`, `id`, `cantidad`, `precio`: datos temporales de la línea actual.
- `declarados`: la cantidad que dice la primera línea del archivo.
- `cargados`: cuántos artículos válidos llevamos guardados (empieza en 0).
- `numLinea`: número de línea del archivo, para avisar en qué línea hay un error (empieza en 1 porque la línea 1 es la cantidad).
- `i`: contador. `repetido`: indica si el ID ya existía (1 = sí, 0 = no).

```c
    *n = 0;
    archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir %s\n", nombreArchivo);
        return 0;
    }
```
- Por seguridad parte diciendo "0 artículos cargados".
- Abre el archivo para leer. Si no se puede, muestra un error y devuelve 0.

```c
    declarados = leerCantidadRegistros(archivo);
    if (declarados <= 0) {
        printf("Error: la primera linea de %s debe ser la cantidad de "
               "registros (entero positivo).\n", nombreArchivo);
        fclose(archivo);
        return 0;
    }
```
Lee la primera línea (la cantidad). Si no es un número válido, avisa, cierra el archivo y devuelve 0.
(En C, dos textos seguidos `"..." "..."` se unen en uno solo; aquí se usa solo para que la línea no quede tan larga.)

```c
    if (!reservarMemoria(declarados, ids, nombres, categorias,
                         cantidades, precios)) {
        printf("Error: no se pudo reservar memoria dinamica.\n");
        fclose(archivo);
        return 0;
    }
```
Pide memoria dinámica para `declarados` artículos. El `!` significa "no": "si **no** se pudo reservar…", avisa, cierra y devuelve 0.

```c
    while (cargados < declarados && fgets(linea, MAX_LINEA, archivo) != NULL) {
        numLinea++;
```
- Repite **mientras** falten artículos por cargar **y** `fgets` logre leer otra línea (no se haya terminado el archivo).
- Cada vuelta suma 1 al número de línea.

```c
        quitarSaltoLinea(linea);
        if (linea[0] == '\0') {
            continue;   /* linea vacia: se ignora */
        }
```
Quita el Enter. Si la línea quedó vacía (su primer carácter es el fin de texto), `continue` salta
directamente a la siguiente vuelta del `while`, ignorándola.

```c
        if (!procesarLinea(linea, &id, nombre, categoria, &cantidad, &precio)) {
            printf("Advertencia: linea %d con formato invalido, se omite.\n",
                   numLinea);
            continue;
        }
```
Intenta separar la línea en sus 5 datos (se pasan con `&` para que `procesarLinea` pueda escribir
en ellos). Si la línea está mal escrita, avisa en qué línea y la salta.

```c
        /* Se descartan IDs duplicados (el ID debe identificar al articulo) */
        repetido = 0;
        for (i = 0; i < cargados; i++) {
            if ((*ids)[i] == id) {
                repetido = 1;
            }
        }
```
Revisa si el ID ya estaba entre los cargados: empieza suponiendo que no (`repetido = 0`) y recorre
los ya guardados; si alguno es igual, marca `repetido = 1`. (El ID debe ser único; si hubiera
repetidos, la búsqueda por ID sería ambigua.)

```c
        if (repetido) {
            printf("Advertencia: linea %d tiene ID %d repetido, se omite.\n",
                   numLinea, id);
            continue;
        }
```
Si está repetido, avisa y salta la línea.

```c
        (*ids)[cargados]        = id;
        (*nombres)[cargados]    = copiarTexto(nombre);
        (*categorias)[cargados] = copiarTexto(categoria);
        (*cantidades)[cargados] = cantidad;
        (*precios)[cargados]    = precio;
        cargados++;
```
Guarda el artículo en la posición `cargados` de **cada uno** de los 5 arreglos (eso es lo que los
hace "paralelos"). Los textos se guardan como copias en memoria dinámica. Luego suma 1 a `cargados`.

```c
        if ((*nombres)[cargados - 1] == NULL ||
            (*categorias)[cargados - 1] == NULL) {
            printf("Error: no se pudo reservar memoria para un texto.\n");
            fclose(archivo);
            liberarMemoria(cargados, ids, nombres, categorias,
                           cantidades, precios);
            return 0;
        }
    }
```
Verifica que las copias de texto se hayan podido crear (se mira `cargados - 1` porque ya se sumó 1).
Si falló alguna, avisa, cierra el archivo, libera toda la memoria y devuelve 0.
La llave `}` final cierra el `while`.

```c
    fclose(archivo);
```
Terminada la lectura, cierra el archivo.

```c
    if (cargados < declarados) {
        printf("Advertencia: se declararon %d registros pero solo %d son "
               "validos.\n", declarados, cargados);
    }
```
Si se cargaron menos artículos que los que decía la primera línea, lo avisa.

```c
    *n = cargados;
    if (cargados == 0) {
        liberarMemoria(0, ids, nombres, categorias, cantidades, precios);
        return 0;
    }
    return 1;
}
```
- Deja en `*n` (la variable `n` de `main`) cuántos artículos se cargaron **correctamente**.
- Si no se cargó ninguno, libera la memoria y devuelve 0 (error).
- Si no, devuelve 1 (éxito).

### 3.11 `mostrarArticulo` y `mostrarCatalogo`

```c
void mostrarArticulo(FILE *salida, int i, const int ids[], char *nombres[],
                     char *categorias[], const int cantidades[],
                     const int precios[])
{
    fprintf(salida, "ID: %d | %s | %s | Stock: %d | Precio: $%d\n",
            ids[i], nombres[i], categorias[i], cantidades[i], precios[i]);
}
```
Escribe en `salida` una línea con los datos del artículo `i`. Cada `%d` o `%s` se reemplaza, en
orden, por los valores que van después. Resultado, por ejemplo:
`ID: 101 | Cable HDMI 2.0 | Conectividad | Stock: 45 | Precio: $5990`.
Como `salida` puede ser `stdout` (pantalla) o un archivo, la misma función sirve para ambos.

```c
void mostrarCatalogo(FILE *salida, int n, const int ids[], char *nombres[],
                     char *categorias[], const int cantidades[],
                     const int precios[])
{
    int i;
    for (i = 0; i < n; i++) {
        mostrarArticulo(salida, i, ids, nombres, categorias,
                        cantidades, precios);
    }
}
```
Recorre todos los artículos (de 0 a n-1) y llama a `mostrarArticulo` para cada uno.

### 3.12 `intercambiar`

```c
void intercambiar(int i, int j, int ids[], char *nombres[], char *categorias[],
                  int cantidades[], int precios[])
{
    int auxEntero;
    char *auxTexto;
```
Cambia de lugar los artículos `i` y `j`. Usa dos variables auxiliares: una para enteros y otra para punteros a texto.

```c
    auxEntero = ids[i];        ids[i] = ids[j];               ids[j] = auxEntero;
```
El clásico intercambio en 3 pasos (como cambiar el contenido de dos vasos usando un tercer vaso):
1. guardar `ids[i]` en el auxiliar,
2. poner `ids[j]` en `ids[i]`,
3. poner lo guardado en `ids[j]`.

```c
    auxTexto  = nombres[i];    nombres[i] = nombres[j];       nombres[j] = auxTexto;
    auxTexto  = categorias[i]; categorias[i] = categorias[j]; categorias[j] = auxTexto;
    auxEntero = cantidades[i]; cantidades[i] = cantidades[j]; cantidades[j] = auxEntero;
    auxEntero = precios[i];    precios[i] = precios[j];       precios[j] = auxEntero;
}
```
Lo mismo en los otros 4 arreglos, para que el artículo se mueva **completo**. En los nombres y las
categorías solo se intercambian las **direcciones** de los textos (no se copian letra por letra), lo que es más rápido.

### 3.13 `insertionSort` (el ordenamiento que usa el programa)

**Idea:** es como ordenar cartas en la mano. Se toma una carta y se mete en su lugar dentro de las
que ya están ordenadas, corriendo hacia la derecha las que son mayores.

```c
void insertionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[])
{
    int i, j;
    int idActual, cantidadActual, precioActual;
    char *nombreActual, *categoriaActual;
```
`i` y `j` son contadores. Las variables `...Actual` guardan el artículo que se está insertando ("la carta en la mano").

```c
    for (i = 1; i < n; i++) {
```
Empieza en `i = 1` porque un solo elemento (el de la posición 0) ya está "ordenado". En cada vuelta toma el artículo `i`.

```c
        idActual        = ids[i];
        nombreActual    = nombres[i];
        categoriaActual = categorias[i];
        cantidadActual  = cantidades[i];
        precioActual    = precios[i];
```
Guarda **todos** los datos del artículo `i` (si no, se perderían al correr los demás).

```c
        j = i - 1;
        while (j >= 0 && ids[j] > idActual) {
```
`j` empieza en el artículo de la izquierda. Mientras no se pase del inicio del arreglo (`j >= 0`)
**y** el ID de la posición `j` sea mayor que el que estamos insertando…

```c
            ids[j + 1]        = ids[j];
            nombres[j + 1]    = nombres[j];
            categorias[j + 1] = categorias[j];
            cantidades[j + 1] = cantidades[j];
            precios[j + 1]    = precios[j];
            j--;
        }
```
…se corre ese artículo una posición a la derecha (en los 5 arreglos) y se sigue mirando hacia la izquierda (`j--`).

```c
        ids[j + 1]        = idActual;
        nombres[j + 1]    = nombreActual;
        categorias[j + 1] = categoriaActual;
        cantidades[j + 1] = cantidadActual;
        precios[j + 1]    = precioActual;
    }
}
```
Cuando el `while` se detiene, `j + 1` es el hueco donde va el artículo guardado. Se coloca ahí.
Las llaves cierran el `for` y la función.

**Ejemplo con los IDs del catálogo** `[104, 101, 109, 102, 107]`:

| Vuelta | Se inserta | Resultado |
|---|---|---|
| i = 1 | 101 | `[101, 104, 109, 102, 107]` |
| i = 2 | 109 | `[101, 104, 109, 102, 107]` (ya estaba bien) |
| i = 3 | 102 | `[101, 102, 104, 109, 107]` |
| i = 4 | 107 | `[101, 102, 104, 107, 109]` |

**¿Por qué Insertion Sort?** (está explicado también en el comentario del código)
- Es simple y **muy eficiente para pocos datos**, como este catálogo.
- Es **estable**: si dos elementos son iguales, no cambia su orden relativo.
- Es **adaptativo**: si los datos ya vienen casi ordenados, tarda casi lo mínimo (O(n)). En el peor caso tarda O(n²).
- Ordena **en el mismo arreglo**, sin pedir memoria extra.

### 3.14 `selectionSort` (alternativa, no se usa en `main`)

**Idea:** busca el menor de todos y lo pone primero; luego busca el menor de los que quedan y lo pone segundo; y así sucesivamente.

```c
void selectionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[])
{
    int i, j, posMenor;
```
`posMenor` guarda la posición del menor ID encontrado hasta el momento.

```c
    for (i = 0; i < n - 1; i++) {
        posMenor = i;
```
Para cada posición `i` (menos la última, que queda ordenada sola), se supone al principio que el menor está en `i`.

```c
        for (j = i + 1; j < n; j++) {
            if (ids[j] < ids[posMenor]) {
                posMenor = j;
            }
        }
```
Recorre el resto del arreglo y, si encuentra un ID menor, recuerda su posición.

```c
        if (posMenor != i) {
            intercambiar(i, posMenor, ids, nombres, categorias,
                         cantidades, precios);
        }
    }
}
```
Si el menor no estaba ya en `i`, lo intercambia a esa posición.
Características: siempre hace O(n²) comparaciones, pero hace **pocos intercambios** (máximo n-1). No es estable.

### 3.15 `bubbleSort` (alternativa, no se usa en `main`)

**Idea:** compara vecinos y los intercambia si están al revés; los mayores van "subiendo como burbujas" al final.

```c
void bubbleSort(int n, int ids[], char *nombres[], char *categorias[],
                int cantidades[], int precios[])
{
    int i, j, huboCambio = 1;
```
`huboCambio` indica si en la pasada anterior se intercambió algo. Empieza en 1 para que entre al ciclo la primera vez.

```c
    for (i = 0; i < n - 1 && huboCambio; i++) {
        huboCambio = 0;
```
Hace pasadas mientras queden pasadas por hacer **y** en la anterior haya habido algún cambio.
Al inicio de cada pasada se supone que no habrá cambios.

```c
        for (j = 0; j < n - 1 - i; j++) {
            if (ids[j] > ids[j + 1]) {
                intercambiar(j, j + 1, ids, nombres, categorias,
                             cantidades, precios);
                huboCambio = 1;
            }
        }
    }
}
```
Compara cada par de vecinos (`j` y `j + 1`). Si están desordenados, los intercambia y marca que
hubo un cambio. Se usa `n - 1 - i` porque al final de cada pasada el mayor ya quedó en su lugar y
no hace falta revisarlo de nuevo. Si en una pasada no hubo cambios, el arreglo ya está ordenado y se termina antes.

### 3.16 `busquedaBinariaIterativa`

**Idea:** como buscar una palabra en un diccionario: se abre en la mitad; si la palabra va antes,
se descarta la mitad derecha; si va después, la izquierda; y se repite. **Solo funciona si el
arreglo está ordenado** (por eso se ordena primero con Insertion Sort).

```c
int busquedaBinariaIterativa(int n, const int ids[], int idBuscado,
                             int *comparaciones)
{
    int inicio = 0, fin = n - 1, medio;
```
`inicio` y `fin` delimitan la zona donde todavía puede estar el ID (al principio, todo el arreglo: de 0 a n-1). `medio` será la posición del centro.

```c
    *comparaciones = 0;
```
Pone el contador de comparaciones en 0 (en la variable de `main`, por eso lleva `*`).

```c
    while (inicio <= fin) {
```
Repite mientras la zona de búsqueda no esté vacía. Es **iterativa** porque usa un ciclo `while` (la versión *recursiva* sería una función que se llama a sí misma).

```c
        medio = inicio + (fin - inicio) / 2;
```
Calcula el centro de la zona. La división entre enteros descarta los decimales (por ejemplo, 9/2 = 4).
Se escribe así en vez de `(inicio + fin) / 2` porque evita un posible desborde con números muy grandes (es una buena práctica).

```c
        (*comparaciones)++;
        if (ids[medio] == idBuscado) {
            return medio;
        }
```
Cuenta una comparación y pregunta si el del centro es el buscado. Si lo es, devuelve su posición y termina.

```c
        (*comparaciones)++;
        if (ids[medio] < idBuscado) {
            inicio = medio + 1;     /* se descarta la mitad izquierda */
        } else {
            fin = medio - 1;        /* se descarta la mitad derecha */
        }
    }
```
Si no era igual, cuenta otra comparación y decide hacia qué lado seguir:
- Si el del centro es **menor** que el buscado, este debe estar a la derecha: la zona pasa a empezar en `medio + 1`.
- Si no, debe estar a la izquierda: la zona termina en `medio - 1`.

```c
    return -1;
}
```
Si la zona quedó vacía sin encontrarlo, devuelve -1 ("no existe").

**Ejemplo del enunciado (buscar ID 107)** en `[101, 102, 104, 107, 109]` (posiciones 0 a 4):

| Paso | inicio | fin | medio | ids[medio] | Comparación | Comparaciones acumuladas |
|---|---|---|---|---|---|---|
| 1 | 0 | 4 | 2 | 104 | ¿104 == 107? No | 1 |
| 1 | | | | | ¿104 < 107? Sí → inicio = 3 | 2 |
| 2 | 3 | 4 | 3 | 107 | ¿107 == 107? **Sí** | **3** |

Resultado: encontrado en **índice 3** con **3 comparaciones**, igual que en el enunciado.
Complejidad: O(log n) (cada paso descarta la mitad).

### 3.17 `busquedaSecuencialCategoria`

**Idea:** revisar los artículos uno por uno, desde el primero hasta el último. Se usa búsqueda
secuencial porque el arreglo está ordenado por **ID**, no por categoría, así que la búsqueda binaria
**no se puede usar** aquí. Además puede haber varios artículos de la misma categoría.

```c
int busquedaSecuencialCategoria(int n, char *categorias[],
                                const char *categoriaBuscada,
                                int indices[], int *comparaciones)
{
    int i, encontrados = 0;
```
`encontrados` cuenta cuántos artículos coinciden (empieza en 0).

```c
    *comparaciones = 0;
    for (i = 0; i < n; i++) {
        (*comparaciones)++;
```
Pone el contador en 0 y recorre **todo** el arreglo. Cada vuelta es una comparación.

```c
        if (strcmp(categorias[i], categoriaBuscada) == 0) {
            indices[encontrados] = i;
            encontrados++;
        }
    }
    return encontrados;
}
```
- `strcmp` compara dos textos: devuelve **0 si son iguales**. (Los textos no se pueden comparar con `==`,
  porque eso compararía direcciones de memoria, no letras.)
- Si coincide, guarda la posición `i` en el arreglo `indices` y suma 1 a `encontrados`.
- Al final devuelve cuántos encontró.

**Ejemplo del enunciado (buscar "Medicion")**: revisa las posiciones 0, 1, 2, 3 y 4 (5 comparaciones)
y la encuentra en la posición 4 (Multimetro Digital). Resultado: **índice 4, 5 comparaciones**.
Complejidad: O(n).

### 3.18 `reportarBusquedaID`

```c
void reportarBusquedaID(FILE *salida, int idBuscado, int indice,
                        int comparaciones, char *nombres[],
                        const int cantidades[], const int precios[])
{
    fprintf(salida, "-- Busqueda Binaria Iterativa (ID = %d) --\n", idBuscado);
```
Escribe el título de la sección con el ID que se buscó.

```c
    if (indice >= 0) {
        fprintf(salida, "Resultado: Encontrado en indice %d (comparaciones: %d)\n",
                indice, comparaciones);
        fprintf(salida, "->%s (%d, Stock: %d)\n",
                nombres[indice], precios[indice], cantidades[indice]);
```
Si se encontró (el índice no es -1), escribe la posición y las comparaciones, y en otra línea el
nombre, el precio y el stock del artículo. Ej: `->Soldador Cautin 60W (15990, Stock: 6)`.

```c
    } else {
        fprintf(salida, "Resultado: No encontrado (comparaciones: %d)\n",
                comparaciones);
    }
}
```
Si no se encontró, lo informa junto con las comparaciones que hizo.

### 3.19 `reportarBusquedaCategoria`

```c
void reportarBusquedaCategoria(FILE *salida, const char *categoria,
                               const int indices[], int encontrados,
                               int comparaciones, char *nombres[],
                               const int cantidades[], const int precios[])
{
    int k, i;

    fprintf(salida, "-- Busqueda (Categoria = \"%s\") --\n", categoria);
```
`k` recorre la lista de encontrados e `i` es la posición del artículo. Escribe el título (`\"` pone comillas dentro del texto).

```c
    if (encontrados == 0) {
        fprintf(salida, "Resultado: No encontrado (comparaciones: %d)\n",
                comparaciones);
```
Caso 1: no hubo ninguno.

```c
    } else if (encontrados == 1) {
        i = indices[0];
        fprintf(salida, "Resultado: Encontrado en indice %d (comparaciones: %d)\n",
                i, comparaciones);
        fprintf(salida, "->%s (%d, Stock: %d)\n",
                nombres[i], precios[i], cantidades[i]);
```
Caso 2: hubo exactamente uno (como en el enunciado). Toma su posición y lo escribe con el mismo formato que la búsqueda por ID.

```c
    } else {
        fprintf(salida, "Resultado: %d articulos encontrados (comparaciones: %d)\n",
                encontrados, comparaciones);
        for (k = 0; k < encontrados; k++) {
            i = indices[k];
            fprintf(salida, "->[indice %d] %s (%d, Stock: %d)\n",
                    i, nombres[i], precios[i], cantidades[i]);
        }
    }
}
```
Caso 3: hubo varios. Escribe cuántos fueron y luego una línea por cada uno, indicando su posición.

---

## 4. `main.c` (el programa principal)

### 4.1 Comentario inicial (requisito del enunciado)

```c
/*
 * =====================================================================
 *  Proyecto de Programacion 2 - INF-123 Programacion S3
 *  ...
 *  Numero de grupo : ____
 *  Integrante(s)   : ______________________________
 *
 *  Comando de compilacion:
 *      gcc -Wall -Wextra -std=c99 -o catalogo main.c funciones.c
 *
 *  Comando de ejecucion:
 *      ./catalogo                      (busca ID 107 y categoria "Medicion")
 *      ./catalogo <ID> "<Categoria>"   (ej: ./catalogo 102 "Taller")
 *  ...
 */
```
El enunciado pide este comentario con: **número de grupo, integrantes, comando de compilación y
comando de ejecución**. En el comando de compilación:
- `gcc` es el compilador.
- `-Wall -Wextra` activa avisos (*warnings*) para detectar posibles errores.
- `-std=c99` usa el estándar C99 del lenguaje.
- `-o catalogo` hace que el ejecutable se llame `catalogo`.
- `main.c funciones.c` son los archivos que se compilan juntos (el `.h` no se pone porque ya lo incluyen ellos).

### 4.2 Inclusiones y constantes

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"
```
Las mismas bibliotecas que en `funciones.c`, más nuestro `funciones.h` para poder usar todas las funciones.

```c
#define ID_POR_DEFECTO        107
#define CATEGORIA_POR_DEFECTO "Medicion"
```
Lo que se busca si el usuario no indica otra cosa (son los valores del ejemplo del enunciado).

### 4.3 `leerArgumentos`

```c
static int leerArgumentos(int argc, char *argv[], int *idBuscado,
                          const char **categoria)
{
    char *fin;
    long valor;
```
- Lee lo que el usuario escribió después de `./catalogo` en la terminal.
- `argc` = cuántas palabras se escribieron (contando el nombre del programa).
- `argv` = el arreglo con esas palabras. `argv[0]` es `"./catalogo"`, `argv[1]` es la primera palabra extra, etc.
- `static`: esta función solo se usa dentro de `main.c`.
- `fin` y `valor` se usan para convertir el texto del ID a número.

```c
    *idBuscado = ID_POR_DEFECTO;
    *categoria = CATEGORIA_POR_DEFECTO;
```
Primero pone los valores por defecto (107 y "Medicion").

```c
    if (argc >= 2) {
        valor = strtol(argv[1], &fin, 10);
```
Si el usuario escribió al menos un dato extra, `strtol` convierte ese texto a número (en base 10).
En `fin` deja la dirección del primer carácter que **no** pudo convertir.

```c
        if (*fin != '\0' || valor <= 0) {
            printf("Error: el ID \"%s\" debe ser un entero positivo.\n", argv[1]);
            return 0;
        }
        *idBuscado = (int)valor;
    }
```
- Si `fin` no apunta al final del texto, es porque había letras (por ejemplo `"abc"` o `"10x"`) → error.
- También es error si el número es 0 o negativo.
- Si está bien, se guarda como ID a buscar. `(int)` convierte el `long` a `int`.

```c
    if (argc >= 3) {
        *categoria = argv[2];
    }
    return 1;
}
```
Si escribió un segundo dato, ese es la categoría a buscar. Devuelve 1 (todo bien).

### 4.4 `escribirReporte`

```c
static void escribirReporte(FILE *salida, int n, const int ids[],
                            char *nombres[], char *categorias[],
                            const int cantidades[], const int precios[],
                            int idBuscado, int indiceID, int compID,
                            const char *categoria, const int indicesCat[],
                            int encontradosCat, int compCat)
{
```
Escribe todo el informe en `salida`. Se llama dos veces: una para la pantalla y otra para `resultados.txt`.
Recibe los arreglos y los resultados de las dos búsquedas, que ya se calcularon antes.

```c
    fprintf(salida, "OK>OK\n");
    fprintf(salida, "%d registros cargados en memoria dinamica.\n\n", n);
```
Escribe la marca `OK>OK` (tal como aparece en el formato del enunciado) y cuántos registros se cargaron. `\n\n` deja una línea en blanco.

```c
    fprintf(salida, "-- Catalogo ordenado por ID (Insertion Sort) --\n");
    mostrarCatalogo(salida, n, ids, nombres, categorias, cantidades, precios);
    fprintf(salida, "\n");
```
Título, el catálogo ya ordenado y una línea en blanco.

```c
    reportarBusquedaID(salida, idBuscado, indiceID, compID,
                       nombres, cantidades, precios);
    fprintf(salida, "\n");
```
Resultado de la búsqueda binaria y una línea en blanco.

```c
    reportarBusquedaCategoria(salida, categoria, indicesCat, encontradosCat,
                              compCat, nombres, cantidades, precios);
}
```
Resultado de la búsqueda por categoría.

### 4.5 `escribirCierre`

```c
static void escribirCierre(FILE *salida, int memoriaLiberada)
{
    fprintf(salida, "OK>OK\n");
    if (memoriaLiberada) {
        fprintf(salida, "Memoria liberada correctamente.\n");
    } else {
        fprintf(salida, "Error: la memoria no se libero correctamente.\n");
    }
    fprintf(salida, "Fin del programa.\n");
}
```
Escribe el cierre: la marca `OK>OK`, la confirmación de que la memoria se liberó (o un error si no)
y "Fin del programa.". `if (memoriaLiberada)` es verdadero cuando la variable vale 1.

### 4.6 La función `main`

```c
int main(int argc, char *argv[])
{
```
`main` es donde **empieza** el programa. Recibe los argumentos de la terminal (`argc`, `argv`).
Devuelve un `int`: 0 significa "terminó bien" y otro número significa "hubo error".

```c
    /* Arreglos paralelos (memoria dinamica): la posicion i es un articulo */
    int  *ids = NULL;
    char **nombres = NULL;
    char **categorias = NULL;
    int  *cantidades = NULL;
    int  *precios = NULL;
    int  *indicesCat = NULL;      /* posiciones encontradas por categoria */
    int  n = 0;
```
- Los 5 punteros de los arreglos paralelos. Empiezan en `NULL` porque todavía no tienen memoria; `cargarCatalogo` se la asignará.
- `char **nombres`: un arreglo de textos (cada texto es un `char *`).
- `indicesCat`: arreglo dinámico donde se guardarán las posiciones encontradas en la búsqueda por categoría.
- `n`: cuántos artículos hay.

```c
    int idBuscado, indiceID, compID;
    int encontradosCat, compCat;
    int memoriaLiberada;
    const char *categoria;
    FILE *resultados;
```
- `idBuscado`: el ID a buscar. `indiceID`: dónde se encontró. `compID`: comparaciones de esa búsqueda.
- `encontradosCat`: cuántos de la categoría. `compCat`: comparaciones de esa búsqueda.
- `memoriaLiberada`: 1 si se confirmó la liberación.
- `categoria`: la categoría a buscar.
- `resultados`: el archivo `resultados.txt`.

```c
    if (!leerArgumentos(argc, argv, &idBuscado, &categoria)) {
        return 1;
    }
```
Lee lo que escribió el usuario. Si el ID no es válido, termina el programa con código 1 (error).

#### Paso 1: crear el archivo y leer los registros

```c
    /* 1. Crear el archivo (si no existe) y leer los registros */
    if (!existeArchivo(ARCHIVO_CATALOGO)) {
        printf("No existe %s, se creara con los datos de ejemplo.\n",
               ARCHIVO_CATALOGO);
        if (!crearArchivoCatalogo(ARCHIVO_CATALOGO)) {
            printf("Error: no se pudo crear %s\n", ARCHIVO_CATALOGO);
            return 1;
        }
    }
```
Si `catalogo.txt` no existe, avisa y lo crea con los datos del enunciado. Si ni siquiera se puede crear, termina con error.

#### Paso 2: guardar la información en memoria dinámica

```c
    /* 2. Almacenar la informacion usando memoria dinamica */
    if (!cargarCatalogo(ARCHIVO_CATALOGO, &n, &ids, &nombres, &categorias,
                        &cantidades, &precios)) {
        printf("Error: no se cargaron registros desde %s\n", ARCHIVO_CATALOGO);
        return 1;
    }
```
Lee el archivo y llena los arreglos. Se pasan las direcciones (`&n`, `&ids`, …) para que la función
pueda modificar estas variables de `main`. Si falla, termina con error.

#### Paso 3: mostrar el catálogo

```c
    /* 3. Mostrar el catalogo tal como fue leido */
    printf("-- Catalogo original (orden del archivo) --\n");
    mostrarCatalogo(stdout, n, ids, nombres, categorias, cantidades, precios);
    printf("\n");
```
Muestra en pantalla (`stdout`) el catálogo en el mismo orden en que venía en el archivo.

#### Paso 4: ordenar por ID

```c
    /* 4. Ordenar por ID ascendente (Insertion Sort) */
    insertionSort(n, ids, nombres, categorias, cantidades, precios);
```
Ordena los 5 arreglos juntos por ID de menor a mayor.

#### Paso 5: búsqueda binaria por ID

```c
    /* 5. Busqueda binaria iterativa por ID (el arreglo ya esta ordenado) */
    indiceID = busquedaBinariaIterativa(n, ids, idBuscado, &compID);
```
Busca el ID. Guarda la posición en `indiceID` (o -1) y las comparaciones en `compID`.
Se hace **después** de ordenar, porque la búsqueda binaria lo necesita.

#### Paso 6: búsqueda por categoría

```c
    /* 6. Busqueda secuencial por categoria */
    indicesCat = (int *)malloc(n * sizeof(int));
    if (indicesCat == NULL) {
        printf("Error: no se pudo reservar memoria dinamica.\n");
        liberarMemoria(n, &ids, &nombres, &categorias, &cantidades, &precios);
        return 1;
    }
```
Pide memoria para guardar las posiciones encontradas (como máximo pueden ser `n`, si todos fueran de la misma categoría).
Si no hay memoria, libera lo demás y termina con error.

```c
    encontradosCat = busquedaSecuencialCategoria(n, categorias, categoria,
                                                 indicesCat, &compCat);
```
Hace la búsqueda. Guarda cuántos encontró, sus posiciones (en `indicesCat`) y las comparaciones (en `compCat`).

#### Paso 7: mostrar resultados y guardarlos en `resultados.txt`

```c
    /* 7. Mostrar resultados en pantalla y en resultados.txt */
    resultados = fopen(ARCHIVO_RESULTADOS, "w");
    if (resultados == NULL) {
        printf("Error: no se pudo crear %s\n", ARCHIVO_RESULTADOS);
    }
```
Crea (o sobrescribe) `resultados.txt`. Si no se puede, avisa, pero el programa sigue (al menos muestra los resultados en pantalla).

```c
    escribirReporte(stdout, n, ids, nombres, categorias, cantidades, precios,
                    idBuscado, indiceID, compID, categoria, indicesCat,
                    encontradosCat, compCat);
```
Escribe el informe en la **pantalla**.

```c
    if (resultados != NULL) {
        escribirReporte(resultados, n, ids, nombres, categorias, cantidades,
                        precios, idBuscado, indiceID, compID, categoria,
                        indicesCat, encontradosCat, compCat);
    }
```
Si el archivo se pudo abrir, escribe **el mismo informe** dentro de `resultados.txt`.

#### Paso 8: liberar la memoria dinámica

```c
    /* 8. Liberar la memoria dinamica */
    free(indicesCat);
    indicesCat = NULL;
    liberarMemoria(n, &ids, &nombres, &categorias, &cantidades, &precios);
```
Libera el arreglo de posiciones y luego todos los arreglos del catálogo (incluidos los textos).
Después de esto, todos los punteros quedan en `NULL`.

```c
    memoriaLiberada = (ids == NULL && nombres == NULL && categorias == NULL &&
                       cantidades == NULL && precios == NULL &&
                       indicesCat == NULL);
```
Comprueba que **todos** los punteros quedaron en `NULL`. Si es así, `memoriaLiberada` vale 1; si alguno no, vale 0.

```c
    escribirCierre(stdout, memoriaLiberada);
    if (resultados != NULL) {
        escribirCierre(resultados, memoriaLiberada);
        fclose(resultados);
        printf("\nResultados guardados en %s\n", ARCHIVO_RESULTADOS);
    }
```
Escribe el cierre en pantalla y en el archivo. Luego cierra `resultados.txt` (así queda guardado) y avisa en pantalla dónde quedaron los resultados.

```c
    return 0;
}
```
El programa terminó bien: devuelve 0. La llave cierra `main`.

---

## 5. `resultados.txt` (lo que genera el programa)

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
| Catálogo ordenado por ID ascendente | Las 5 líneas `ID: ...` (101, 102, 104, 107, 109) |
| Resultado de la búsqueda binaria | `Encontrado en indice 3` |
| Resultado de la búsqueda por categoría | `Encontrado en indice 4` |
| Número de comparaciones de cada búsqueda | `(comparaciones: 3)` y `(comparaciones: 5)` |
| Confirmación de liberación de memoria | `Memoria liberada correctamente.` |

---

## 6. Recorrido completo del programa (resumen)

```
./catalogo
   │
   ├─ leerArgumentos ............ ID = 107, categoría = "Medicion"
   ├─ existeArchivo / crearArchivoCatalogo ... asegura que exista catalogo.txt
   ├─ cargarCatalogo
   │     ├─ leerCantidadRegistros .... lee "5"
   │     ├─ reservarMemoria .......... malloc/calloc de los 5 arreglos
   │     └─ por cada línea: procesarLinea + copiarTexto
   ├─ mostrarCatalogo ............ muestra el catálogo original
   ├─ insertionSort .............. ordena por ID
   ├─ busquedaBinariaIterativa ... busca 107 → índice 3, 3 comparaciones
   ├─ busquedaSecuencialCategoria  busca "Medicion" → índice 4, 5 comparaciones
   ├─ escribirReporte ............ en pantalla y en resultados.txt
   ├─ liberarMemoria + free ...... devuelve toda la memoria
   └─ escribirCierre ............. "Memoria liberada correctamente." / "Fin del programa."
```

---

## 7. Preguntas típicas de interrogación (con respuesta)

**¿Por qué se usa memoria dinámica?**
Porque no sabemos de antemano cuántos artículos trae el archivo. Se lee la cantidad y se pide
exactamente esa memoria con `malloc`/`calloc`. Al final se devuelve con `free`.

**¿Qué son los arreglos paralelos?**
Cinco arreglos (`ids`, `nombres`, `categorias`, `cantidades`, `precios`) donde la posición `i` de
todos corresponde al mismo artículo. Por eso, al ordenar, hay que mover los 5 arreglos a la vez.

**¿Por qué Insertion Sort y no otro?**
Porque el catálogo es pequeño, Insertion Sort es simple, estable, no usa memoria extra y es muy
rápido si los datos están casi ordenados. Selection Sort hace siempre O(n²) comparaciones (aunque
pocos intercambios) y no es estable; Bubble Sort es estable pero normalmente hace más intercambios.
Los tres están implementados en `funciones.c`.

**¿Cuándo se puede usar la búsqueda binaria?**
Solo cuando el arreglo está **ordenado** según el dato que se busca. Por eso se busca por ID
después de ordenar por ID. Es O(log n).

**¿Por qué la búsqueda por categoría no es binaria?**
Porque el arreglo está ordenado por ID, no por categoría. Si se aplicara binaria, descartaría
mitades incorrectas. Por eso se usa búsqueda secuencial (O(n)), que además permite encontrar
**todos** los artículos de esa categoría.

**¿Cómo se cuentan las comparaciones en la binaria?**
Se cuenta cada comparación con el ID buscado: la de igualdad (`==`) y, si no es igual, la que
decide el lado (`<`). Para el ID 107: 104 == 107 (1), 104 < 107 (2), 107 == 107 (3) → 3 comparaciones.

**¿Por qué 5 comparaciones en la búsqueda por categoría?**
Porque la búsqueda secuencial revisa los 5 artículos (también sigue después de encontrar uno, por si hay más de esa categoría).

**¿Qué diferencia hay entre búsqueda iterativa y recursiva?**
La iterativa usa un ciclo (`while`); la recursiva es una función que se llama a sí misma con la
mitad del arreglo. Aquí se pidió iterativa.

**¿Cómo sabes que liberaste toda la memoria?**
`liberarMemoria` libera primero cada texto (nombres y categorías), luego los 5 arreglos, y pone
los punteros en `NULL`; `main` comprueba que todos queden en `NULL`. Además se verificó con la
herramienta `valgrind`: 0 errores y 0 bytes sin liberar.

**¿Por qué los textos se comparan con `strcmp` y no con `==`?**
Porque `==` compararía las direcciones de memoria de los textos, no sus letras. `strcmp` compara
letra por letra y devuelve 0 si son iguales.

**¿Por qué hay funciones fuera de `main`?**
Lo exige el enunciado, y además así cada tarea (leer, ordenar, buscar, mostrar, liberar) queda
separada, es más fácil de entender, probar y reutilizar.
