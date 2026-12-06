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

/* =====================================================================
 *  ARCHIVO DE ENTRADA
 * ===================================================================== */

/* Retorna 1 si el archivo existe (se puede abrir para lectura), 0 si no. */
int existeArchivo(const char *nombreArchivo)
{
    FILE *archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        return 0;
    }
    fclose(archivo);
    return 1;
}

/* Crea el archivo catalogo.txt con los datos del enunciado.
 * Primera linea: cantidad de articulos. Luego un registro por linea:
 * id;nombre;categoria;cantidad;precio
 * Retorna 1 si se creo correctamente, 0 si hubo error. */
int crearArchivoCatalogo(const char *nombreArchivo)
{
    FILE *archivo = fopen(nombreArchivo, "w");
    if (archivo == NULL) {
        return 0;
    }
    fprintf(archivo, "5\n");
    fprintf(archivo, "104;Fuente de poder 500W;Energia;12;34990\n");
    fprintf(archivo, "101;Cable HDMI 2.0;Conectividad;45;5990\n");
    fprintf(archivo, "109;Multimetro Digital;Medicion;8;24990\n");
    fprintf(archivo, "102;Pasta Termica 4g;Refrigeracion;30;4500\n");
    fprintf(archivo, "107;Soldador Cautin 60W;Taller;6;15990\n");
    fclose(archivo);
    return 1;
}

/* Lee la primera linea del archivo (cantidad de registros).
 * Retorna la cantidad (> 0) o -1 si la linea no es valida. */
int leerCantidadRegistros(FILE *archivo)
{
    char linea[MAX_LINEA];
    int cantidad;
    char extra;

    if (fgets(linea, MAX_LINEA, archivo) == NULL) {
        return -1;
    }
    /* Debe haber exactamente un entero positivo en la linea */
    if (sscanf(linea, "%d %c", &cantidad, &extra) != 1 || cantidad <= 0) {
        return -1;
    }
    return cantidad;
}

/* =====================================================================
 *  MEMORIA DINAMICA
 * ===================================================================== */

/* Reserva los arreglos paralelos para n articulos.
 * nombres y categorias son arreglos de punteros (char *) inicializados en
 * NULL con calloc; cada cadena se reserva luego con copiarTexto().
 * Retorna 1 si todo se reservo, 0 si fallo (en ese caso no deja memoria
 * reservada). */
int reservarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                    int **cantidades, int **precios)
{
    *ids        = (int *)  malloc(n * sizeof(int));
    *nombres    = (char **)calloc(n, sizeof(char *));
    *categorias = (char **)calloc(n, sizeof(char *));
    *cantidades = (int *)  malloc(n * sizeof(int));
    *precios    = (int *)  malloc(n * sizeof(int));

    if (*ids == NULL || *nombres == NULL || *categorias == NULL ||
        *cantidades == NULL || *precios == NULL) {
        liberarMemoria(0, ids, nombres, categorias, cantidades, precios);
        return 0;
    }
    return 1;
}

/* Libera cada cadena (nombre y categoria) de los n articulos y luego los
 * cinco arreglos. Deja todos los punteros en NULL para evitar punteros
 * colgantes. free(NULL) es seguro, por lo que se puede llamar aunque
 * alguna reserva haya fallado. */
void liberarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                    int **cantidades, int **precios)
{
    int i;

    if (*nombres != NULL) {
        for (i = 0; i < n; i++) {
            free((*nombres)[i]);
        }
    }
    if (*categorias != NULL) {
        for (i = 0; i < n; i++) {
            free((*categorias)[i]);
        }
    }

    free(*ids);
    free(*nombres);
    free(*categorias);
    free(*cantidades);
    free(*precios);

    *ids = NULL;
    *nombres = NULL;
    *categorias = NULL;
    *cantidades = NULL;
    *precios = NULL;
}

/* Reserva memoria exacta para una copia del texto y la retorna
 * (equivalente a strdup, que no es parte del estandar C99). */
char *copiarTexto(const char *texto)
{
    char *copia = (char *)malloc(strlen(texto) + 1);
    if (copia != NULL) {
        strcpy(copia, texto);
    }
    return copia;
}

/* =====================================================================
 *  CARGA DE DATOS
 * ===================================================================== */

/* Elimina el salto de linea final ("\n" o "\r\n") de una cadena. */
void quitarSaltoLinea(char *texto)
{
    texto[strcspn(texto, "\r\n")] = '\0';
}

/* Separa una linea con formato id;nombre;categoria;cantidad;precio.
 * Retorna 1 si la linea es valida, 0 si no lo es. */
int procesarLinea(char *linea, int *id, char *nombre, char *categoria,
                  int *cantidad, int *precio)
{
    char extra;
    int leidos;

    quitarSaltoLinea(linea);
    leidos = sscanf(linea, "%d;%99[^;];%99[^;];%d;%d %c",
                    id, nombre, categoria, cantidad, precio, &extra);

    /* Deben leerse exactamente 5 campos (6 indicaria texto sobrante) */
    if (leidos != 5) {
        return 0;
    }
    if (*id <= 0 || *cantidad < 0 || *precio < 0) {
        return 0;
    }
    return 1;
}

/* Lee catalogo.txt y almacena los registros en los arreglos dinamicos.
 * Las lineas invalidas, vacias o con ID repetido se informan y se omiten.
 * Al terminar, *n contiene la cantidad de registros cargados correctamente.
 * Retorna 1 si se cargo al menos un registro, 0 si hubo error. */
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

    *n = 0;
    archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir %s\n", nombreArchivo);
        return 0;
    }

    declarados = leerCantidadRegistros(archivo);
    if (declarados <= 0) {
        printf("Error: la primera linea de %s debe ser la cantidad de "
               "registros (entero positivo).\n", nombreArchivo);
        fclose(archivo);
        return 0;
    }

    if (!reservarMemoria(declarados, ids, nombres, categorias,
                         cantidades, precios)) {
        printf("Error: no se pudo reservar memoria dinamica.\n");
        fclose(archivo);
        return 0;
    }

    while (cargados < declarados && fgets(linea, MAX_LINEA, archivo) != NULL) {
        numLinea++;

        quitarSaltoLinea(linea);
        if (linea[0] == '\0') {
            continue;   /* linea vacia: se ignora */
        }

        if (!procesarLinea(linea, &id, nombre, categoria, &cantidad, &precio)) {
            printf("Advertencia: linea %d con formato invalido, se omite.\n",
                   numLinea);
            continue;
        }

        /* Se descartan IDs duplicados (el ID debe identificar al articulo) */
        repetido = 0;
        for (i = 0; i < cargados; i++) {
            if ((*ids)[i] == id) {
                repetido = 1;
            }
        }
        if (repetido) {
            printf("Advertencia: linea %d tiene ID %d repetido, se omite.\n",
                   numLinea, id);
            continue;
        }

        (*ids)[cargados]        = id;
        (*nombres)[cargados]    = copiarTexto(nombre);
        (*categorias)[cargados] = copiarTexto(categoria);
        (*cantidades)[cargados] = cantidad;
        (*precios)[cargados]    = precio;
        cargados++;

        if ((*nombres)[cargados - 1] == NULL ||
            (*categorias)[cargados - 1] == NULL) {
            printf("Error: no se pudo reservar memoria para un texto.\n");
            fclose(archivo);
            liberarMemoria(cargados, ids, nombres, categorias,
                           cantidades, precios);
            return 0;
        }
    }
    fclose(archivo);

    if (cargados < declarados) {
        printf("Advertencia: se declararon %d registros pero solo %d son "
               "validos.\n", declarados, cargados);
    }

    *n = cargados;
    if (cargados == 0) {
        liberarMemoria(0, ids, nombres, categorias, cantidades, precios);
        return 0;
    }
    return 1;
}

/* =====================================================================
 *  VISUALIZACION
 * ===================================================================== */

/* Muestra un articulo (posicion i) en el flujo indicado. */
void mostrarArticulo(FILE *salida, int i, const int ids[], char *nombres[],
                     char *categorias[], const int cantidades[],
                     const int precios[])
{
    fprintf(salida, "ID: %d | %s | %s | Stock: %d | Precio: $%d\n",
            ids[i], nombres[i], categorias[i], cantidades[i], precios[i]);
}

/* Muestra todo el catalogo en el flujo indicado (stdout o archivo). */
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

/* =====================================================================
 *  ORDENAMIENTO
 *  Como los datos estan en arreglos paralelos, al mover un ID se deben
 *  mover tambien los demas campos de la misma posicion.
 * ===================================================================== */

/* Intercambia los articulos de las posiciones i y j en todos los arreglos.
 * En nombres y categorias solo se intercambian punteros (no se copian
 * las cadenas). */
void intercambiar(int i, int j, int ids[], char *nombres[], char *categorias[],
                  int cantidades[], int precios[])
{
    int auxEntero;
    char *auxTexto;

    auxEntero = ids[i];        ids[i] = ids[j];               ids[j] = auxEntero;
    auxTexto  = nombres[i];    nombres[i] = nombres[j];       nombres[j] = auxTexto;
    auxTexto  = categorias[i]; categorias[i] = categorias[j]; categorias[j] = auxTexto;
    auxEntero = cantidades[i]; cantidades[i] = cantidades[j]; cantidades[j] = auxEntero;
    auxEntero = precios[i];    precios[i] = precios[j];       precios[j] = auxEntero;
}

/* INSERTION SORT (algoritmo utilizado por el programa).
 * Se selecciona porque:
 *  - Es eficiente para arreglos pequenos, como este catalogo.
 *  - Es ESTABLE (no altera el orden relativo de elementos iguales).
 *  - Es adaptativo: si el catalogo ya viene casi ordenado su costo se
 *    acerca a O(n); peor caso O(n^2). Trabaja "in situ" (memoria O(1)).
 * Toma cada articulo y lo inserta en su lugar dentro de la parte ya
 * ordenada, desplazando hacia la derecha los de ID mayor. */
void insertionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[])
{
    int i, j;
    int idActual, cantidadActual, precioActual;
    char *nombreActual, *categoriaActual;

    for (i = 1; i < n; i++) {
        idActual        = ids[i];
        nombreActual    = nombres[i];
        categoriaActual = categorias[i];
        cantidadActual  = cantidades[i];
        precioActual    = precios[i];

        j = i - 1;
        while (j >= 0 && ids[j] > idActual) {
            ids[j + 1]        = ids[j];
            nombres[j + 1]    = nombres[j];
            categorias[j + 1] = categorias[j];
            cantidades[j + 1] = cantidades[j];
            precios[j + 1]    = precios[j];
            j--;
        }

        ids[j + 1]        = idActual;
        nombres[j + 1]    = nombreActual;
        categorias[j + 1] = categoriaActual;
        cantidades[j + 1] = cantidadActual;
        precios[j + 1]    = precioActual;
    }
}

/* SELECTION SORT (alternativa implementada, no utilizada en main).
 * Busca el menor ID del tramo no ordenado y lo coloca al inicio.
 * Siempre O(n^2) comparaciones, pero hace a lo mas n-1 intercambios;
 * conviene cuando mover datos es costoso. No es estable. */
void selectionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[])
{
    int i, j, posMenor;

    for (i = 0; i < n - 1; i++) {
        posMenor = i;
        for (j = i + 1; j < n; j++) {
            if (ids[j] < ids[posMenor]) {
                posMenor = j;
            }
        }
        if (posMenor != i) {
            intercambiar(i, posMenor, ids, nombres, categorias,
                         cantidades, precios);
        }
    }
}

/* BUBBLE SORT (alternativa implementada, no utilizada en main).
 * Compara pares vecinos y los intercambia si estan desordenados.
 * Estable; con la bandera "huboCambio" termina antes si ya esta
 * ordenado (mejor caso O(n)), peor caso O(n^2). */
void bubbleSort(int n, int ids[], char *nombres[], char *categorias[],
                int cantidades[], int precios[])
{
    int i, j, huboCambio = 1;

    for (i = 0; i < n - 1 && huboCambio; i++) {
        huboCambio = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (ids[j] > ids[j + 1]) {
                intercambiar(j, j + 1, ids, nombres, categorias,
                             cantidades, precios);
                huboCambio = 1;
            }
        }
    }
}

/* =====================================================================
 *  BUSQUEDA
 * ===================================================================== */

/* BUSQUEDA BINARIA ITERATIVA por ID.
 * REQUISITO: el arreglo ids debe estar ORDENADO ascendentemente (por eso
 * se llama despues de insertionSort). Si no estuviera ordenado, descartar
 * la mitad del arreglo no seria correcto.
 * Complejidad O(log n).
 * Se cuenta cada comparacion de claves: la de igualdad (ids[medio] == id)
 * y, si no es igual, la que decide la mitad (ids[medio] < id).
 * Retorna el indice encontrado o -1 si no existe. */
int busquedaBinariaIterativa(int n, const int ids[], int idBuscado,
                             int *comparaciones)
{
    int inicio = 0, fin = n - 1, medio;

    *comparaciones = 0;
    while (inicio <= fin) {
        medio = inicio + (fin - inicio) / 2;

        (*comparaciones)++;
        if (ids[medio] == idBuscado) {
            return medio;
        }

        (*comparaciones)++;
        if (ids[medio] < idBuscado) {
            inicio = medio + 1;     /* se descarta la mitad izquierda */
        } else {
            fin = medio - 1;        /* se descarta la mitad derecha */
        }
    }
    return -1;
}

/* BUSQUEDA SECUENCIAL por categoria.
 * El arreglo esta ordenado por ID, NO por categoria, por lo que la
 * busqueda binaria no es aplicable: hay que recorrer el arreglo completo
 * (ademas pueden existir varios articulos de la misma categoria).
 * Complejidad O(n). Guarda en indices[] las posiciones encontradas.
 * Retorna la cantidad de articulos encontrados. */
int busquedaSecuencialCategoria(int n, char *categorias[],
                                const char *categoriaBuscada,
                                int indices[], int *comparaciones)
{
    int i, encontrados = 0;

    *comparaciones = 0;
    for (i = 0; i < n; i++) {
        (*comparaciones)++;
        if (strcmp(categorias[i], categoriaBuscada) == 0) {
            indices[encontrados] = i;
            encontrados++;
        }
    }
    return encontrados;
}

/* =====================================================================
 *  REPORTES DE BUSQUEDA
 * ===================================================================== */

/* Escribe el resultado de la busqueda binaria por ID. */
void reportarBusquedaID(FILE *salida, int idBuscado, int indice,
                        int comparaciones, char *nombres[],
                        const int cantidades[], const int precios[])
{
    fprintf(salida, "-- Busqueda Binaria Iterativa (ID = %d) --\n", idBuscado);
    if (indice >= 0) {
        fprintf(salida, "Resultado: Encontrado en indice %d (comparaciones: %d)\n",
                indice, comparaciones);
        fprintf(salida, "->%s (%d, Stock: %d)\n",
                nombres[indice], precios[indice], cantidades[indice]);
    } else {
        fprintf(salida, "Resultado: No encontrado (comparaciones: %d)\n",
                comparaciones);
    }
}

/* Escribe el resultado de la busqueda secuencial por categoria. */
void reportarBusquedaCategoria(FILE *salida, const char *categoria,
                               const int indices[], int encontrados,
                               int comparaciones, char *nombres[],
                               const int cantidades[], const int precios[])
{
    int k, i;

    fprintf(salida, "-- Busqueda (Categoria = \"%s\") --\n", categoria);
    if (encontrados == 0) {
        fprintf(salida, "Resultado: No encontrado (comparaciones: %d)\n",
                comparaciones);
    } else if (encontrados == 1) {
        i = indices[0];
        fprintf(salida, "Resultado: Encontrado en indice %d (comparaciones: %d)\n",
                i, comparaciones);
        fprintf(salida, "->%s (%d, Stock: %d)\n",
                nombres[i], precios[i], cantidades[i]);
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
