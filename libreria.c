#include <stdio.h>
#include <string.h>
#include "libreria.h"

static void limpiarEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static int leerEntero(int *valor) {
    char linea[100];
    if (fgets(linea, sizeof(linea), stdin) == NULL) return 0;
    return sscanf(linea, "%d", valor) == 1;
}

static int leerDoble(double *valor) {
    char linea[100];
    if (fgets(linea, sizeof(linea), stdin) == NULL) return 0;
    return sscanf(linea, "%lf", valor) == 1;
}

void inicializarLibros(Libro libros[], int *cantidad) {
    *cantidad = 5;

    libros[0].id = 1001;
    strcpy(libros[0].titulo, "Cien anos de soledad");
    strcpy(libros[0].autor, "Gabriel Garcia Marquez");
    libros[0].precio = 18.50;
    libros[0].stock = 6;

    libros[1].id = 1002;
    strcpy(libros[1].titulo, "Huasipungo");
    strcpy(libros[1].autor, "Jorge Icaza");
    libros[1].precio = 12.00;
    libros[1].stock = 2;

    libros[2].id = 1003;
    strcpy(libros[2].titulo, "El principito");
    strcpy(libros[2].autor, "Saint-Exupery");
    libros[2].precio = 9.75;
    libros[2].stock = 10;

    libros[3].id = 1004;
    strcpy(libros[3].titulo, "Rayuela");
    strcpy(libros[3].autor, "Julio Cortazar");
    libros[3].precio = 21.00;
    libros[3].stock = 4;

    libros[4].id = 1005;
    strcpy(libros[4].titulo, "Pedro Paramo");
    strcpy(libros[4].autor, "Juan Rulfo");
    libros[4].precio = 11.25;
    libros[4].stock = 1;
}

int buscarLibro(Libro libros[], int cantidad, int id) {
    int i;
    for (i = 0; i < cantidad; i++) {
        if (libros[i].id == id) return i;
    }
    return -1;
}

int registrarLibro(Libro libros[], int *cantidad) {
    Libro nuevo;
    int i;

    if (*cantidad >= MAX_LIBROS) {
        printf("No hay espacio para mas libros.\n");
        return 0;
    }

    printf("Codigo (cuatro cifras): ");
    if (!leerEntero(&nuevo.id) || nuevo.id < 1000 || nuevo.id > 9999) {
        printf("Codigo no valido. Debe tener cuatro cifras.\n");
        return 0;
    }
    if (buscarLibro(libros, *cantidad, nuevo.id) != -1) {
        printf("Ese codigo ya esta registrado.\n");
        return 0;
    }

    printf("Titulo: ");
    if (fgets(nuevo.titulo, TAM_TEXTO, stdin) == NULL) return 0;
    nuevo.titulo[strcspn(nuevo.titulo, "\n")] = '\0';

    printf("Autor: ");
    if (fgets(nuevo.autor, TAM_TEXTO, stdin) == NULL) return 0;
    nuevo.autor[strcspn(nuevo.autor, "\n")] = '\0';

    printf("Precio: ");
    if (!leerDoble(&nuevo.precio) || nuevo.precio <= 0.0) {
        printf("Precio no valido. Debe ser mayor que cero.\n");
        return 0;
    }

    printf("Stock inicial: ");
    if (!leerEntero(&nuevo.stock) || nuevo.stock < 0) {
        printf("Stock no valido. No puede ser negativo.\n");
        return 0;
    }

    libros[*cantidad] = nuevo;
    (*cantidad)++;
    printf("Libro registrado correctamente.\n");
    return 1;
}

int venderLibros(Libro libros[], int cantidad,
                 double *totalVendido, int *cantidadVentas,
                 int *cantidadLibrosVendidos, int vendidosPorId[], int ventasPorId[]) {
    int id, indice, cantidadPedida, i;
    double subtotal, descuento, total;

    printf("Codigo del libro: ");
    if (!leerEntero(&id)) {
        printf("Codigo no valido.\n");
        return 0;
    }

    indice = buscarLibro(libros, cantidad, id);
    if (indice == -1) {
        printf("El codigo no existe.\n");
        return 0;
    }

    printf("Cantidad a comprar: ");
    if (!leerEntero(&cantidadPedida) || cantidadPedida <= 0) {
        printf("Cantidad no valida. Debe ser mayor que cero.\n");
        return 0;
    }

    if (cantidadPedida > libros[indice].stock) {
        printf("No hay suficiente stock. Disponible: %d. Venta cancelada.\n", libros[indice].stock);
        return 0;
    }

    subtotal = libros[indice].precio * cantidadPedida;
    descuento = 0.0;
    if (cantidadPedida >= 3) descuento = subtotal * 0.10;
    total = subtotal - descuento;

    libros[indice].stock -= cantidadPedida;
    *totalVendido += total;
    (*cantidadVentas)++;
    (*cantidadLibrosVendidos) += cantidadPedida;

    for (i = 0; i < cantidad; i++) {
        if (libros[i].id == id) {
            vendidosPorId[i] += cantidadPedida;
            ventasPorId[i]++;
            break;
        }
    }

    printf("Valor sin descuento: $%.2f\n", subtotal);
    printf("Descuento: $%.2f\n", descuento);
    printf("Total a cobrar: $%.2f\n", total);
    printf("Stock restante: %d\n", libros[indice].stock);
    return 1;
}

int reponerEjemplares(Libro libros[], int cantidad) {
    int id, indice, cantidadSuma;

    printf("Codigo del libro: ");
    if (!leerEntero(&id)) {
        printf("Codigo no valido.\n");
        return 0;
    }

    indice = buscarLibro(libros, cantidad, id);
    if (indice == -1) {
        printf("El codigo no existe.\n");
        return 0;
    }

    printf("Cantidad recibida: ");
    if (!leerEntero(&cantidadSuma) || cantidadSuma <= 0) {
        printf("Cantidad no valida. Debe ser mayor que cero.\n");
        return 0;
    }

    libros[indice].stock += cantidadSuma;
    printf("Nuevo stock de %s: %d\n", libros[indice].titulo, libros[indice].stock);
    return 1;
}

void consultarLibro(Libro libros[], int cantidad) {
    int id, indice;

    printf("Codigo del libro: ");
    if (!leerEntero(&id)) {
        printf("Codigo no valido.\n");
        return;
    }

    indice = buscarLibro(libros, cantidad, id);
    if (indice == -1) {
        printf("El codigo no existe.\n");
        return;
    }

    printf("Codigo: %d\n", libros[indice].id);
    printf("Titulo: %s\n", libros[indice].titulo);
    printf("Autor: %s\n", libros[indice].autor);
    printf("Precio: $%.2f\n", libros[indice].precio);
    printf("Stock: %d\n", libros[indice].stock);
}

void mostrarLibros(Libro libros[], int cantidad) {
    int i;
    if (cantidad == 0) {
        printf("No hay libros registrados.\n");
        return;
    }

    printf("\n--- Lista completa ---\n");
    for (i = 0; i < cantidad; i++) {
        printf("%d | %s | %s | $%.2f | Stock: %d\n",
               libros[i].id, libros[i].titulo, libros[i].autor,
               libros[i].precio, libros[i].stock);
    }
}

void mostrarStockBajo(Libro libros[], int cantidad) {
    int i, encontrados = 0;

    printf("\n--- Libros que deben pedirse ---\n");
    for (i = 0; i < cantidad; i++) {
        if (libros[i].stock <= 2) {
            printf("%d | %s | Stock: %d\n",
                   libros[i].id, libros[i].titulo, libros[i].stock);
            encontrados = 1;
        }
    }
    if (!encontrados) printf("No hay libros con stock bajo.\n");
}

void mostrarCierre(Libro libros[], int cantidad, double totalVendido,
                   int cantidadVentas, int cantidadLibrosVendidos,
                   int vendidosPorId[], int ventasPorId[]) {
    int i, indiceMasVendido = -1, mayor = -1;

    printf("\n--- Cierre de caja ---\n");
    printf("Total vendido: $%.2f\n", totalVendido);
    printf("Cantidad de ventas: %d\n", cantidadVentas);
    printf("Libros vendidos: %d\n", cantidadLibrosVendidos);

    for (i = 0; i < cantidad; i++) {
        if (vendidosPorId[i] > mayor) {
            mayor = vendidosPorId[i];
            indiceMasVendido = i;
        }
    }
    printf("\n--- Cierre de caja ---\n");
    printf("Total vendido: $%.2f\n", totalVendido);
    printf("Cantidad de ventas: %d\n", cantidadVentas);
    printf("Libros vendidos: %d\n", cantidadLibrosVendidos);

    for (i = 0; i < cantidad; i++) {
        if (vendidosPorId[i] > mayor) {
            mayor = vendidosPorId[i];
            indiceMasVendido = i;
        }
    }

    if (indiceMasVendido != -1 && mayor > 0) {
        printf("Libro mas vendido: %s (%d ejemplares)\n",
               libros[indiceMasVendido].titulo, mayor);
    } else {
        printf("Libro mas vendido: no hubo ventas hoy.\n");
    }

    mostrarStockBajo(libros, cantidad);
