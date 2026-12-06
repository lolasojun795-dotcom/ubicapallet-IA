/*
 * funciones.c
 * Proyecto de Programacion 2 - INF-123 Programacion S3
 * Gestion de un catalogo mediante algoritmos de ordenamiento y busqueda en C.
 *
 * Grupo: ____
 * Integrante(s): ______________________________
 *
 * Implementacion de las funciones declaradas en funciones.h.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"

/* ===================== ARCHIVO DE ENTRADA ===================== */

/* Crea catalogo.txt con los datos del enunciado.
   Primera linea: cantidad de articulos.
   Luego un articulo por linea: id;nombre;categoria;cantidad;precio */
void crearArchivoCatalogo(char nombreArchivo[])
{
    FILE *archivo = fopen(nombreArchivo, "w");

    if (archivo == NULL) {
        printf("Error: no se pudo crear %s\n", nombreArchivo);
        return;
    }
    fprintf(archivo, "5\n");
    fprintf(archivo, "104;Fuente de poder 500W;Energia;12;34990\n");
    fprintf(archivo, "101;Cable HDMI 2.0;Conectividad;45;5990\n");
    fprintf(archivo, "109;Multimetro Digital;Medicion;8;24990\n");
    fprintf(archivo, "102;Pasta Termica 4g;Refrigeracion;30;4500\n");
    fprintf(archivo, "107;Soldador Cautin 60W;Taller;6;15990\n");
    fclose(archivo);
}

/* Abre catalogo.txt para leer. Si no existe, primero lo crea.
   Retorna el archivo abierto, o NULL si no se pudo abrir. */
FILE *abrirCatalogo(char nombreArchivo[])
{
    FILE *archivo = fopen(nombreArchivo, "r");

    if (archivo == NULL) {
        printf("No existe %s, se creara con los datos de ejemplo.\n",
               nombreArchivo);
        crearArchivoCatalogo(nombreArchivo);
        archivo = fopen(nombreArchivo, "r");
    }
    return archivo;
}

/* Lee la primera linea del archivo: la cantidad de articulos.
   Retorna la cantidad, o 0 si no se pudo leer. */
int leerCantidad(FILE *archivo)
{
    int n;

    if (fscanf(archivo, "%d", &n) != 1) {
        return 0;
    }
    return n;
}

/* Lee hasta n articulos del archivo y los guarda en los arreglos.
   Formato de cada linea: id;nombre;categoria;cantidad;precio
   %99[^;] lee texto (con espacios) hasta encontrar un ';'.
   Retorna cuantos articulos se cargaron correctamente. */
int leerArticulos(FILE *archivo, int n, int ids[], char *nombres[],
                  char *categorias[], int cantidades[], int precios[])
{
    int i = 0;
    char nombre[MAX_TEXTO];
    char categoria[MAX_TEXTO];

    while (i < n && fscanf(archivo, "%d;%99[^;];%99[^;];%d;%d", &ids[i],
                           nombre, categoria, &cantidades[i],
                           &precios[i]) == 5) {

        /* memoria dinamica justa para cada texto (+1 por el '\0') */
        nombres[i] = (char *) malloc(strlen(nombre) + 1);
        categorias[i] = (char *) malloc(strlen(categoria) + 1);

        if (nombres[i] == NULL || categorias[i] == NULL) {
            printf("Error: no hay memoria suficiente.\n");
            free(nombres[i]);
            free(categorias[i]);
            return i;
        }

        strcpy(nombres[i], nombre);
        strcpy(categorias[i], categoria);
        i++;
    }
    return i;
}

/* ===================== MEMORIA DINAMICA ===================== */

/* Reserva un arreglo de n enteros. Retorna NULL si no hay memoria. */
int *crearArregloEnteros(int n)
{
    return (int *) malloc(n * sizeof(int));
}

/* Reserva un arreglo de n textos (n punteros a char).
   Cada texto se reserva despues, al leerlo del archivo. */
char **crearArregloTextos(int n)
{
    return (char **) malloc(n * sizeof(char *));
}

/* Libera toda la memoria dinamica: primero cada texto y luego
   los arreglos. n es la cantidad de articulos cargados. */
void liberarMemoria(int n, int ids[], char *nombres[], char *categorias[],
                    int cantidades[], int precios[], int posiciones[])
{
    int i;

    for (i = 0; i < n; i++) {
        free(nombres[i]);
        free(categorias[i]);
    }
    free(ids);
    free(nombres);
    free(categorias);
    free(cantidades);
    free(precios);
    free(posiciones);
}

/* ===================== MOSTRAR DATOS ===================== */

/* Escribe el articulo de la posicion i.
   salida puede ser stdout (pantalla) o un archivo. */
void mostrarArticulo(FILE *salida, int i, int ids[], char *nombres[],
                     char *categorias[], int cantidades[], int precios[])
{
    fprintf(salida, "ID: %d | %s | %s | Stock: %d | Precio: $%d\n",
            ids[i], nombres[i], categorias[i], cantidades[i], precios[i]);
}

/* Escribe todos los articulos del catalogo. */
void mostrarCatalogo(FILE *salida, int n, int ids[], char *nombres[],
                     char *categorias[], int cantidades[], int precios[])
{
    int i;

    for (i = 0; i < n; i++) {
        mostrarArticulo(salida, i, ids, nombres, categorias,
                        cantidades, precios);
    }
}

/* ===================== ORDENAMIENTO ===================== */
/* Como los datos estan en arreglos paralelos, cuando se mueve un ID
   tambien hay que mover los demas datos de esa misma posicion. */

/* Intercambia el articulo i con el articulo j en los 5 arreglos. */
void intercambiar(int i, int j, int ids[], char *nombres[], char *categorias[],
                  int cantidades[], int precios[])
{
    int aux;
    char *auxTexto;

    aux = ids[i];
    ids[i] = ids[j];
    ids[j] = aux;

    auxTexto = nombres[i];
    nombres[i] = nombres[j];
    nombres[j] = auxTexto;

    auxTexto = categorias[i];
    categorias[i] = categorias[j];
    categorias[j] = auxTexto;

    aux = cantidades[i];
    cantidades[i] = cantidades[j];
    cantidades[j] = aux;

    aux = precios[i];
    precios[i] = precios[j];
    precios[j] = aux;
}

/* INSERTION SORT (es el que usa el programa).
   Se elige porque es util para arreglos pequenos o casi ordenados,
   como este catalogo. Mejor caso O(n); promedio y peor caso O(n^2).
   Toma cada articulo y lo inserta en su lugar dentro de la parte
   izquierda (ya ordenada), desplazando a la derecha los ID mayores. */
void insertionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[])
{
    int i, j;
    int actual, cantidadActual, precioActual;
    char *nombreActual, *categoriaActual;

    for (i = 1; i < n; i++) {
        actual = ids[i];
        nombreActual = nombres[i];
        categoriaActual = categorias[i];
        cantidadActual = cantidades[i];
        precioActual = precios[i];

        j = i - 1;
        while (j >= 0 && ids[j] > actual) {
            ids[j + 1] = ids[j];
            nombres[j + 1] = nombres[j];
            categorias[j + 1] = categorias[j];
            cantidades[j + 1] = cantidades[j];
            precios[j + 1] = precios[j];
            j--;
        }

        ids[j + 1] = actual;
        nombres[j + 1] = nombreActual;
        categorias[j + 1] = categoriaActual;
        cantidades[j + 1] = cantidadActual;
        precios[j + 1] = precioActual;
    }
}

/* SELECTION SORT (implementado, no se usa en main).
   Busca el menor de la parte no ordenada y lo intercambia con el
   primero de esa parte. O(n^2) en todos los casos; como maximo
   n-1 intercambios. */
void selectionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[])
{
    int i, j, menor;

    for (i = 0; i < n - 1; i++) {
        menor = i;
        for (j = i + 1; j < n; j++) {
            if (ids[j] < ids[menor]) {
                menor = j;
            }
        }
        if (menor != i) {
            intercambiar(i, menor, ids, nombres, categorias,
                         cantidades, precios);
        }
    }
}

/* BUBBLE SORT (implementado, no se usa en main).
   Compara elementos vecinos y los intercambia si estan desordenados.
   Promedio y peor caso O(n^2). */
void bubbleSort(int n, int ids[], char *nombres[], char *categorias[],
                int cantidades[], int precios[])
{
    int i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (ids[j] > ids[j + 1]) {
                intercambiar(j, j + 1, ids, nombres, categorias,
                             cantidades, precios);
            }
        }
    }
}

/* ===================== BUSQUEDA ===================== */

/* BUSQUEDA BINARIA ITERATIVA por ID. O(log n).
   Requiere que el arreglo este ORDENADO por ID (por eso se llama
   despues de insertionSort).
   Cuenta cada comparacion con el valor buscado: la de igualdad y,
   si no es igual, la que decide hacia que mitad seguir.
   Retorna la posicion encontrada, o -1 si no esta. */
int busquedaBinaria(int ids[], int n, int buscado, int *comparaciones)
{
    int inicio = 0, fin = n - 1, medio;

    *comparaciones = 0;
    while (inicio <= fin) {
        medio = inicio + (fin - inicio) / 2;

        *comparaciones = *comparaciones + 1;
        if (ids[medio] == buscado) {
            return medio;
        }

        *comparaciones = *comparaciones + 1;
        if (buscado < ids[medio]) {
            fin = medio - 1;
        } else {
            inicio = medio + 1;
        }
    }
    return -1;
}

/* BUSQUEDA SECUENCIAL por categoria. O(n).
   Se usa secuencial porque el arreglo esta ordenado por ID y NO por
   categoria, asi que la busqueda binaria no sirve aqui.
   Revisa todo el arreglo porque puede haber varios articulos de la
   misma categoria; guarda sus posiciones en posiciones[].
   Retorna cuantos articulos encontro. */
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

/* ===================== RESULTADOS ===================== */

/* Escribe el informe completo en salida (pantalla o resultados.txt). */
void escribirResultados(FILE *salida, int n, int ids[], char *nombres[],
                        char *categorias[], int cantidades[], int precios[],
                        int idBuscado, int posID, int compID,
                        char categoriaBuscada[], int posiciones[],
                        int encontrados, int compCat)
{
    int k, p;

    fprintf(salida, "OK>OK\n");
    fprintf(salida, "%d registros cargados en memoria dinamica.\n\n", n);

    fprintf(salida, "-- Catalogo ordenado por ID (Insertion Sort) --\n");
    mostrarCatalogo(salida, n, ids, nombres, categorias, cantidades, precios);

    /* Resultado de la busqueda binaria */
    fprintf(salida, "\n-- Busqueda Binaria Iterativa (ID = %d) --\n", idBuscado);
    if (posID != -1) {
        fprintf(salida, "Resultado: Encontrado en indice %d (comparaciones: %d)\n",
                posID, compID);
        fprintf(salida, "->%s (%d, Stock: %d)\n",
                nombres[posID], precios[posID], cantidades[posID]);
    } else {
        fprintf(salida, "Resultado: No encontrado (comparaciones: %d)\n", compID);
    }

    /* Resultado de la busqueda por categoria */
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
}

/* Escribe el mensaje final, despues de liberar la memoria. */
void escribirCierre(FILE *salida)
{
    fprintf(salida, "OK>OK\n");
    fprintf(salida, "Memoria liberada correctamente.\n");
    fprintf(salida, "Fin del programa.\n");
}
