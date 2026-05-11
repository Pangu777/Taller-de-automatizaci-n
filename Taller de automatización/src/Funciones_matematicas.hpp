#pragma once
// Constante PI para las funciones trigonometricas
const double PI = 3.14159265358979323846;

// 1. Funcion para calcular el valor absoluto
double valorAbsoluto(double x);

// 2. Aproximacion de la raiz cuadrada usando el metodo de Babilonia
double raizCuadrada(double x);

// 3. Aproximacion de la exponencial (e^x) usando la serie de Taylor
double exponencial(double x);

// 4. Normalizar un valor en un rango minimo y maximo (Min-Max scaling)
double normalizar(double valor, double minimo, double maximo);

// 5. Aproximacion del seno usando la serie de Taylor
double seno(double x);

// 6. Aproximacion del coseno usando la serie de Taylor
double coseno(double x);

// Funcion principal de pruebas
void run();