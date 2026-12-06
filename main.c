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
 *      gcc -Wall -Wextra -std=c99 -o catalogo main.c funciones.c
 *
 *  Comando de ejecucion:
 *      ./catalogo                      (busca ID 107 y categoria "Medicion")
 *      ./catalogo <ID> "<Categoria>"   (ej: ./catalogo 102 "Taller")
 *
 *  Archivos:
 *      main.c, funciones.h, funciones.c  -> codigo fuente
 *      catalogo.txt                      -> entrada (se crea si no existe)
 *      resultados.txt                    -> salida generada por el programa
 * =====================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"

#define ID_POR_DEFECTO        107
#define CATEGORIA_POR_DEFECTO "Medicion"

/* Lee los argumentos opcionales de la linea de comandos.
 * Retorna 1 si son validos, 0 si el ID no es un entero positivo. */
static int leerArgumentos(int argc, char *argv[], int *idBuscado,
                          const char **categoria)
{
    char *fin;
    long valor;

    *idBuscado = ID_POR_DEFECTO;
    *categoria = CATEGORIA_POR_DEFECTO;

    if (argc >= 2) {
        valor = strtol(argv[1], &fin, 10);
        if (*fin != '\0' || valor <= 0) {
            printf("Error: el ID \"%s\" debe ser un entero positivo.\n", argv[1]);
            return 0;
        }
        *idBuscado = (int)valor;
    }
    if (argc >= 3) {
        *categoria = argv[2];
    }
    return 1;
}

/* Escribe en el flujo indicado (pantalla o archivo) el reporte completo:
 * registros cargados, catalogo ordenado y resultado de ambas busquedas. */
static void escribirReporte(FILE *salida, int n, const int ids[],
                            char *nombres[], char *categorias[],
                            const int cantidades[], const int precios[],
                            int idBuscado, int indiceID, int compID,
                            const char *categoria, const int indicesCat[],
                            int encontradosCat, int compCat)
{
    fprintf(salida, "OK>OK\n");
    fprintf(salida, "%d registros cargados en memoria dinamica.\n\n", n);

    fprintf(salida, "-- Catalogo ordenado por ID (Insertion Sort) --\n");
    mostrarCatalogo(salida, n, ids, nombres, categorias, cantidades, precios);
    fprintf(salida, "\n");

    reportarBusquedaID(salida, idBuscado, indiceID, compID,
                       nombres, cantidades, precios);
    fprintf(salida, "\n");

    reportarBusquedaCategoria(salida, categoria, indicesCat, encontradosCat,
                              compCat, nombres, cantidades, precios);
}

/* Escribe el mensaje final de liberacion de memoria. */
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

int main(int argc, char *argv[])
{
    /* Arreglos paralelos (memoria dinamica): la posicion i es un articulo */
    int  *ids = NULL;
    char **nombres = NULL;
    char **categorias = NULL;
    int  *cantidades = NULL;
    int  *precios = NULL;
    int  *indicesCat = NULL;      /* posiciones encontradas por categoria */
    int  n = 0;

    int idBuscado, indiceID, compID;
    int encontradosCat, compCat;
    int memoriaLiberada;
    const char *categoria;
    FILE *resultados;

    if (!leerArgumentos(argc, argv, &idBuscado, &categoria)) {
        return 1;
    }

    /* 1. Crear el archivo (si no existe) y leer los registros */
    if (!existeArchivo(ARCHIVO_CATALOGO)) {
        printf("No existe %s, se creara con los datos de ejemplo.\n",
               ARCHIVO_CATALOGO);
        if (!crearArchivoCatalogo(ARCHIVO_CATALOGO)) {
            printf("Error: no se pudo crear %s\n", ARCHIVO_CATALOGO);
            return 1;
        }
    }

    /* 2. Almacenar la informacion usando memoria dinamica */
    if (!cargarCatalogo(ARCHIVO_CATALOGO, &n, &ids, &nombres, &categorias,
                        &cantidades, &precios)) {
        printf("Error: no se cargaron registros desde %s\n", ARCHIVO_CATALOGO);
        return 1;
    }

    /* 3. Mostrar el catalogo tal como fue leido */
    printf("-- Catalogo original (orden del archivo) --\n");
    mostrarCatalogo(stdout, n, ids, nombres, categorias, cantidades, precios);
    printf("\n");

    /* 4. Ordenar por ID ascendente (Insertion Sort) */
    insertionSort(n, ids, nombres, categorias, cantidades, precios);

    /* 5. Busqueda binaria iterativa por ID (el arreglo ya esta ordenado) */
    indiceID = busquedaBinariaIterativa(n, ids, idBuscado, &compID);

    /* 6. Busqueda secuencial por categoria */
    indicesCat = (int *)malloc(n * sizeof(int));
    if (indicesCat == NULL) {
        printf("Error: no se pudo reservar memoria dinamica.\n");
        liberarMemoria(n, &ids, &nombres, &categorias, &cantidades, &precios);
        return 1;
    }
    encontradosCat = busquedaSecuencialCategoria(n, categorias, categoria,
                                                 indicesCat, &compCat);

    /* 7. Mostrar resultados en pantalla y en resultados.txt */
    resultados = fopen(ARCHIVO_RESULTADOS, "w");
    if (resultados == NULL) {
        printf("Error: no se pudo crear %s\n", ARCHIVO_RESULTADOS);
    }

    escribirReporte(stdout, n, ids, nombres, categorias, cantidades, precios,
                    idBuscado, indiceID, compID, categoria, indicesCat,
                    encontradosCat, compCat);
    if (resultados != NULL) {
        escribirReporte(resultados, n, ids, nombres, categorias, cantidades,
                        precios, idBuscado, indiceID, compID, categoria,
                        indicesCat, encontradosCat, compCat);
    }

    /* 8. Liberar la memoria dinamica */
    free(indicesCat);
    indicesCat = NULL;
    liberarMemoria(n, &ids, &nombres, &categorias, &cantidades, &precios);

    memoriaLiberada = (ids == NULL && nombres == NULL && categorias == NULL &&
                       cantidades == NULL && precios == NULL &&
                       indicesCat == NULL);

    escribirCierre(stdout, memoriaLiberada);
    if (resultados != NULL) {
        escribirCierre(resultados, memoriaLiberada);
        fclose(resultados);
        printf("\nResultados guardados en %s\n", ARCHIVO_RESULTADOS);
    }

    return 0;
}
