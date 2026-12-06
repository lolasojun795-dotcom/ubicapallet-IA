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

#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

#define ARCHIVO_CATALOGO   "catalogo.txt"
#define ARCHIVO_RESULTADOS "resultados.txt"
#define MAX_LINEA          256
#define MAX_TEXTO          100

/* ---------- Archivo de entrada ---------- */
int  crearArchivoCatalogo(const char *nombreArchivo);
int  existeArchivo(const char *nombreArchivo);
int  leerCantidadRegistros(FILE *archivo);

/* ---------- Memoria dinamica ---------- */
int  reservarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                     int **cantidades, int **precios);
void liberarMemoria(int n, int **ids, char ***nombres, char ***categorias,
                    int **cantidades, int **precios);
char *copiarTexto(const char *texto);

/* ---------- Carga de datos ---------- */
int  cargarCatalogo(const char *nombreArchivo, int *n, int **ids,
                    char ***nombres, char ***categorias,
                    int **cantidades, int **precios);
int  procesarLinea(char *linea, int *id, char *nombre, char *categoria,
                   int *cantidad, int *precio);
void quitarSaltoLinea(char *texto);

/* ---------- Visualizacion ---------- */
void mostrarCatalogo(FILE *salida, int n, const int ids[], char *nombres[],
                     char *categorias[], const int cantidades[],
                     const int precios[]);
void mostrarArticulo(FILE *salida, int i, const int ids[], char *nombres[],
                     char *categorias[], const int cantidades[],
                     const int precios[]);

/* ---------- Ordenamiento (por ID ascendente) ---------- */
void intercambiar(int i, int j, int ids[], char *nombres[], char *categorias[],
                  int cantidades[], int precios[]);
void insertionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[]);
void selectionSort(int n, int ids[], char *nombres[], char *categorias[],
                   int cantidades[], int precios[]);
void bubbleSort(int n, int ids[], char *nombres[], char *categorias[],
                int cantidades[], int precios[]);

/* ---------- Busqueda ---------- */
int  busquedaBinariaIterativa(int n, const int ids[], int idBuscado,
                              int *comparaciones);
int  busquedaSecuencialCategoria(int n, char *categorias[],
                                 const char *categoriaBuscada,
                                 int indices[], int *comparaciones);

/* ---------- Reportes de busqueda ---------- */
void reportarBusquedaID(FILE *salida, int idBuscado, int indice,
                        int comparaciones, char *nombres[],
                        const int cantidades[], const int precios[]);
void reportarBusquedaCategoria(FILE *salida, const char *categoria,
                               const int indices[], int encontrados,
                               int comparaciones, char *nombres[],
                               const int cantidades[], const int precios[]);

#endif
