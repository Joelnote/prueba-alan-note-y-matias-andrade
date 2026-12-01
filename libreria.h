#ifndef LIBRERIA_H
#define LIBRERIA_H

#define MAX_LIBROS 50
#define TAM_TEXTO 100

typedef struct {
    int id;
    char titulo[TAM_TEXTO];
    char autor[TAM_TEXTO];
    double precio;
    int stock;
} Libro;

void inicializarLibros(Libro libros[], int *cantidad);
int buscarLibro(Libro libros[], int cantidad, int id);
int registrarLibro(Libro libros[], int *cantidad);
int venderLibros(Libro libros[], int cantidad,
                 double *totalVendido, int *cantidadVentas,
                 int *cantidadLibrosVendidos, int vendidosPorId[], int ventasPorId[]);
int reponerEjemplares(Libro libros[], int cantidad);
void consultarLibro(Libro libros[], int cantidad);
void mostrarLibros(Libro libros[], int cantidad);
void mostrarStockBajo(Libro libros[], int cantidad);
void mostrarCierre(Libro libros[], int cantidad, double totalVendido,
                   int cantidadVentas, int cantidadLibrosVendidos,
                   int vendidosPorId[], int ventasPorId[]);

#endif
