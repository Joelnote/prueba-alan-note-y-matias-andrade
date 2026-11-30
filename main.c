#include <stdio.h>
#include "libreria.h"

static int leerOpcion(int *opcion) {
    char linea[100];
    if (fgets(linea, sizeof(linea), stdin) == NULL) return 0;
    return sscanf(linea, "%d", opcion) == 1;
}

int main(void) {
    Libro libros[MAX_LIBROS];
    int vendidosPorId[MAX_LIBROS] = {0};
    int ventasPorId[MAX_LIBROS] = {0};
    int cantidad = 0;
    int opcion;
    int cantidadVentas = 0;
    int cantidadLibrosVendidos = 0;
    double totalVendido = 0.0;

    inicializarLibros(libros, &cantidad);

    do {
        printf("\n===== Libreria El Tintero =====\n");
        printf("1. Registrar libro nuevo\n");
        printf("2. Vender libros\n");
        printf("3. Reponer ejemplares\n");
        printf("4. Consultar un libro\n");
        printf("5. Mostrar todos los libros\n");
        printf("6. Mostrar libros con stock bajo\n");
        printf("7. Cierre de caja\n");
        printf("0. Salir\n");
        printf("Opcion: ");

        if (!leerOpcion(&opcion)) {
            printf("Opcion no valida.\n");
            continue;
        }

        switch (opcion) {
            case 1:
                registrarLibro(libros, &cantidad);
                break;
            case 2:
                venderLibros(libros, cantidad, &totalVendido,
                             &cantidadVentas, &cantidadLibrosVendidos,
                             vendidosPorId, ventasPorId);
                break;
            case 3:
                reponerEjemplares(libros, cantidad);
                break;
            case 4:
                consultarLibro(libros, cantidad);
                break;
            case 5:
                mostrarLibros(libros, cantidad);
                break;
            case 6:
                mostrarStockBajo(libros, cantidad);
                break;
            case 7:
                mostrarCierre(libros, cantidad, totalVendido,
                              cantidadVentas, cantidadLibrosVendidos,
                              vendidosPorId, ventasPorId);
                break;
            case 0:
                printf("Saliendo del programa.\n");
                break;
            default:
                printf("Opcion no valida. Use una opcion del menu.\n");
                break;
        }
    } while (opcion != 0);

    return 0;
}
