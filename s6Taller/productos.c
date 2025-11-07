#include <stdio.h>
#include <string.h>
#include "productos.h"

void ingresarDatos(char nombres[][MAX_NOMBRE], float precios[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Producto %d - Nombre: ", i + 1);
        if (fgets(nombres[i], MAX_NOMBRE, stdin) == NULL) {
            nombres[i][0] = '\0';
        } else {
            size_t len = strlen(nombres[i]);
            if (len > 0 && nombres[i][len - 1] == '\n') nombres[i][len - 1] = '\0';
        }

        printf("Producto %d - Precio: ", i + 1);
        while (scanf("%f", &precios[i]) != 1) {
            int c;
            while ((c = getchar()) != EOF && c != '\n');
            printf("Entrada invalida. Ingrese un numero para el precio: ");
        }
        int c;
        while ((c = getchar()) != EOF && c != '\n');
    }
}

float calcularTotal(const float precios[], int n) {
    float suma = 0.0f;
    for (int i = 0; i < n; i++) suma += precios[i];
    return suma;
}

float calcularPromedio(const float precios[], int n) {
    if (n == 0) return 0.0f;
    return calcularTotal(precios, n) / n;
}

int indiceMasCaro(const float precios[], int n) {
    if (n == 0) return -1;
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (precios[i] > precios[idx]) idx = i;
    }
    return idx;
}

int indiceMasBarato(const float precios[], int n) {
    if (n == 0) return -1;
    int idx = 0;
    for (int i = 1; i < n; i++) {
        if (precios[i] < precios[idx]) idx = i;
    }
    return idx;
}

float buscarProducto(const char nombres[][MAX_NOMBRE], const float precios[], int n, const char nombreBuscado[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(nombres[i], nombreBuscado) == 0) {
            return precios[i];
        }
    }
    return -1.0f;
}
