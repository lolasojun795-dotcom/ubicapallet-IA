/*
 * funciones.h
 * Proyecto de Programacion 2 - INF-123 Programacion S3
 * Gestion de un catalogo mediante algoritmos de ordenamiento y busqueda en C.
 *
 * Grupo: ____
 * Integrante(s): ______________________________
 *
 * Prototipos de las funciones del programa.
 * Cada articulo se guarda en ARREGLOS PARALELOS (un arreglo por dato):
 * la posicion i de todos los arreglos corresponde al mismo articulo.
 */

#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

#define ARCHIVO_CATALOGO   "catalogo.txt"
#define ARCHIVO_RESULTADOS "resultados.txt"
#define MAX_TEXTO          100

/* Archivo de entrada */
void crearArchivoCatalogo(char nombreArchivo[]);
FILE *abrirCatalogo(char nombreArchivo[]);
int leerCantidad(FILE *archivo);
int leerArticulos(FILE *archivo, int n, int ids[], char *nombres[],
                  char *categorias[], int cantidades[], int precios[]);

/* Memoria dinamica */
int *crearArregloEnteros(int n);
char **crearArregloTextos(int n);
void liberarMemoria(int n, int ids[], char *nombres[], char *categorias[],
                    int cantidades[], int precios[], int posiciones[]);

/* Mostrar datos */
void mostrarArticulo(FILE *salida, int i, int ids[], char *nombres[],
                     char *categorias[], int cantidades[], int precios[]);
void mostrarCatalogo(FILE *salida, int n, int ids[], char *nombres[],
                     char *categorias[], int cantidades[], int precios[]);

/* Ordenamiento por ID (ascendente) */
void intercambiar(int i, int j, int ids[], char *nombres[], char *categorias[],
                  int cantidades[], int precios[]);
void insertionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[]);
void selectionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[]);
void bubbleSort(int n, int ids[], char *nombres[], char *categorias[],
                int cantidades[], int precios[]);

/* Busqueda */
int busquedaBinaria(int ids[], int n, int buscado, int *comparaciones);
int busquedaSecuencialCategoria(char *categorias[], int n, char buscada[],
                                int posiciones[], int *comparaciones);

/* Resultados */
void escribirResultados(FILE *salida, int n, int ids[], char *nombres[],
                        char *categorias[], int cantidades[], int precios[],
                        int idBuscado, int posID, int compID,
                        char categoriaBuscada[], int posiciones[],
                        int encontrados, int compCat);
void escribirCierre(FILE *salida);

#endif
