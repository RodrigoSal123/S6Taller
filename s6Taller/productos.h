#ifndef PRODUCTOS_H
#define PRODUCTOS_H

#define MAX_PRODUCTOS 10
#define MAX_NOMBRE 50

void ingresarDatos(char nombres[][MAX_NOMBRE], float precios[], int n);
float calcularTotal(const float precios[], int n);
float calcularPromedio(const float precios[], int n);
int indiceMasCaro(const float precios[], int n);
int indiceMasBarato(const float precios[], int n);
float buscarProducto(const char nombres[][MAX_NOMBRE], const float precios[], int n, const char nombreBuscado[]);

#endif