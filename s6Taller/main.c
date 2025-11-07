#include <stdio.h>
#include <string.h>
#include "productos.h"

void mostrarMenu() {
    printf("\n--- MENU ---\n");
    printf("1. Ingresar datos de productos\n");
    printf("2. Mostrar total del inventario\n");
    printf("3. Mostrar producto mas caro y mas barato\n");
    printf("4. Mostrar precio promedio\n");
    printf("5. Buscar producto por nombre\n");
    printf("6. Listar productos\n");
    printf("0. Salir\n");
    printf("Seleccione una opcion: ");
}

int main(void) {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    float precios[MAX_PRODUCTOS];
    int n = 0;
    int opcion;

    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        nombres[i][0] = '\0';
        precios[i] = 0.0f;
    }

    while (1) {
        mostrarMenu();
        if (scanf("%d", &opcion) != 1) {
            int c;
            while ((c = getchar()) != EOF && c != '\n');
            printf("Opcion invalida.\n");
            continue;
        }
        int c;
        while ((c = getchar()) != EOF && c != '\n');

        if (opcion == 0) {
            printf("Saliendo...\n");
            break;
        }

        switch (opcion) {
            case 1:
                do {
                    printf("Ingrese numero de productos a registrar (1-%d): ", MAX_PRODUCTOS);
                    if (scanf("%d", &n) != 1) {
                        int d;
                        while ((d = getchar()) != EOF && d != '\n');
                        n = 0;
                    }
                    while ((c = getchar()) != EOF && c != '\n');
                } while (n < 1 || n > MAX_PRODUCTOS);
                ingresarDatos(nombres, precios, n);
                break;

            case 2:
                if (n == 0) {
                    printf("No hay productos registrados.\n");
                } else {
                    float total = calcularTotal(precios, n);
                    printf("Precio total del inventario: %.2f\n", total);
                }
                break;

            case 3:
                if (n == 0) {
                    printf("No hay productos registrados.\n");
                } else {
                    int idxMax = indiceMasCaro(precios, n);
                    int idxMin = indiceMasBarato(precios, n);
                    if (idxMax >= 0) {
                        printf("Producto mas caro: %s - %.2f\n", nombres[idxMax], precios[idxMax]);
                    }
                    if (idxMin >= 0) {
                        printf("Producto mas barato: %s - %.2f\n", nombres[idxMin], precios[idxMin]);
                    }
                }
                break;

            case 4:
                if (n == 0) {
                    printf("No hay productos registrados.\n");
                } else {
                    float prom = calcularPromedio(precios, n);
                    printf("Precio promedio: %.2f\n", prom);
                }
                break;

            case 5:
                if (n == 0) {
                    printf("No hay productos registrados.\n");
                } else {
                    char buscado[MAX_NOMBRE];
                    printf("Ingrese el nombre del producto a buscar: ");
                    if (fgets(buscado, MAX_NOMBRE, stdin) == NULL) buscado[0] = '\0';
                    size_t len = strlen(buscado);
                    if (len > 0 && buscado[len - 1] == '\n') buscado[len - 1] = '\0';
                    float precio = buscarProducto(nombres, precios, n, buscado);
                    if (precio >= 0.0f) {
                        printf("Producto encontrado: %s - %.2f\n", buscado, precio);
                    } else {
                        printf("Producto '%s' no encontrado.\n", buscado);
                    }
                }
                break;

            case 6:
                if (n == 0) {
                    printf("No hay productos registrados.\n");
                } else {
                    printf("\nListado de productos:\n");
                    for (int i = 0; i < n; i++) {
                        printf("%d. %s - %.2f\n", i + 1, nombres[i], precios[i]);
                    }
                }
                break;

            default:
                printf("Opcion no valida.\n");
                break;
        }
    }

    return 0;
}