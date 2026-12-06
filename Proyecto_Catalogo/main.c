/*
 * =====================================================================
 *  Proyecto de Programacion 2 - INF-123 Programacion S3
 *  Gestion de un catalogo mediante algoritmos de ordenamiento y
 *  busqueda en C.
 *
 *  Numero de grupo : ____
 *  Integrante(s)   : ______________________________
 *
 *  Comando de compilacion:
 *      gcc -Wall -o catalogo main.c funciones.c
 *
 *  Comando de ejecucion:
 *      ./catalogo
 *  (el programa pide el ID y la categoria a buscar; para el ejemplo
 *   del enunciado ingresar 107 y Medicion)
 * =====================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include "funciones.h"

int main()
{
    FILE *archivo, *resultados;

    /* Arreglos paralelos (memoria dinamica): la posicion i es un articulo */
    int *ids, *cantidades, *precios;
    char **nombres, **categorias;
    int *posiciones;    /* posiciones encontradas en la busqueda por categoria */

    int n, cargados;
    int idBuscado, posID, compID;
    int encontrados, compCat;
    char categoriaBuscada[MAX_TEXTO];

    /* 1. Crear el archivo (si no existe) y leer la cantidad de registros */
    archivo = abrirCatalogo(ARCHIVO_CATALOGO);
    if (archivo == NULL) {
        printf("Error: no se pudo abrir %s\n", ARCHIVO_CATALOGO);
        return 1;
    }

    n = leerCantidad(archivo);
    if (n <= 0) {
        printf("Error: la primera linea debe ser la cantidad de articulos.\n");
        fclose(archivo);
        return 1;
    }

    /* 2. Reservar memoria dinamica y cargar los articulos */
    ids = crearArregloEnteros(n);
    cantidades = crearArregloEnteros(n);
    precios = crearArregloEnteros(n);
    posiciones = crearArregloEnteros(n);
    nombres = crearArregloTextos(n);
    categorias = crearArregloTextos(n);

    if (ids == NULL || cantidades == NULL || precios == NULL ||
        posiciones == NULL || nombres == NULL || categorias == NULL) {
        printf("Error: no se pudo reservar memoria dinamica.\n");
        liberarMemoria(0, ids, nombres, categorias, cantidades, precios,
                       posiciones);
        fclose(archivo);
        return 1;
    }

    cargados = leerArticulos(archivo, n, ids, nombres, categorias,
                             cantidades, precios);
    fclose(archivo);

    if (cargados < n) {
        printf("Advertencia: se esperaban %d articulos y se cargaron %d.\n",
               n, cargados);
    }

    /* 3. Mostrar el catalogo tal como viene en el archivo */
    printf("-- Catalogo original --\n");
    mostrarCatalogo(stdout, cargados, ids, nombres, categorias,
                    cantidades, precios);

    /* 4. Ordenar por ID de menor a mayor */
    insertionSort(cargados, ids, nombres, categorias, cantidades, precios);

    /* 5. Busqueda binaria por ID (el arreglo ya esta ordenado) */
    printf("\nIngrese el ID a buscar: ");
    if (scanf("%d", &idBuscado) != 1) {
        printf("Error: el ID debe ser un numero entero.\n");
        liberarMemoria(cargados, ids, nombres, categorias, cantidades,
                       precios, posiciones);
        return 1;
    }
    posID = busquedaBinaria(ids, cargados, idBuscado, &compID);

    /* 6. Busqueda secuencial por categoria */
    printf("Ingrese la categoria a buscar: ");
    if (scanf("%99s", categoriaBuscada) != 1) {
        printf("Error: no se leyo la categoria.\n");
        liberarMemoria(cargados, ids, nombres, categorias, cantidades,
                       precios, posiciones);
        return 1;
    }
    encontrados = busquedaSecuencialCategoria(categorias, cargados,
                                              categoriaBuscada, posiciones,
                                              &compCat);

    /* 7. Mostrar los resultados en pantalla y guardarlos en resultados.txt */
    printf("\n");
    escribirResultados(stdout, cargados, ids, nombres, categorias,
                       cantidades, precios, idBuscado, posID, compID,
                       categoriaBuscada, posiciones, encontrados, compCat);

    resultados = fopen(ARCHIVO_RESULTADOS, "w");
    if (resultados != NULL) {
        escribirResultados(resultados, cargados, ids, nombres, categorias,
                           cantidades, precios, idBuscado, posID, compID,
                           categoriaBuscada, posiciones, encontrados, compCat);
    } else {
        printf("Error: no se pudo crear %s\n", ARCHIVO_RESULTADOS);
    }

    /* 8. Liberar la memoria dinamica */
    liberarMemoria(cargados, ids, nombres, categorias, cantidades, precios,
                   posiciones);

    escribirCierre(stdout);
    if (resultados != NULL) {
        escribirCierre(resultados);
        fclose(resultados);
        printf("\nResultados guardados en %s\n", ARCHIVO_RESULTADOS);
    }

    return 0;
}
