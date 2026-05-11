#include <iostream>
#include "Funciones_matematicas.hpp"

// Constante PI ya definida en Funciones_matematicas.hpp

// 1. Funcion para calcular el valor absoluto
double valorAbsoluto(double x) {
    if (x < 0.0) {
        return -x;
    } else {
        return x;
    }
}

// Funcion auxiliar para calcular la potencia de un numero (base^exponente)
double potencia(double base, int exponente) {
    double resultado = 1.0;
    for (int i = 0; i < exponente; i++) {
        resultado = resultado * base;
    }
    return resultado;
}

// Funcion auxiliar para calcular el factorial de un numero
double factorial(int n) {
    double resultado = 1.0;
    for (int i = 1; i <= n; i++) {
        resultado = resultado * i;
    }
    return resultado;
}

// 2. Aproximacion de la raiz cuadrada usando el metodo de Babilonia
double raizCuadrada(double x) {
    if (x < 0.0) {
        return -1.0; // Retorna -1 para indicar que hay un error con numeros negativos
    }
    if (x == 0.0) {
        return 0.0;
    }
    
    double estimacion = x;
    double estimacionAnterior = 0.0;
    
    // Iteramos hasta que la diferencia sea muy pequeña
    for (int i = 0; i < 20; i++) {
        estimacionAnterior = estimacion;
        estimacion = (estimacion + x / estimacion) / 2.0;
        
        // Si la estimacion casi no cambia, detenemos el ciclo
        if (valorAbsoluto(estimacion - estimacionAnterior) < 0.00001) {
            break;
        }
    }
    return estimacion;
}

// 3. Aproximacion de la exponencial (e^x) usando la serie de Taylor
double exponencial(double x) {
    double suma = 0.0;
    // Utilizamos 20 terminos para tener una buena aproximacion
    for (int i = 0; i < 20; i++) {
        suma = suma + (potencia(x, i) / factorial(i));
    }
    return suma;
}

// Funcion auxiliar para reducir el angulo entre -PI y PI
// Esto mejora muchisimo la precision de las series de Taylor para el seno y el coseno
double normalizarAngulo(double angulo) {
    while (angulo > PI) {
        angulo = angulo - 2.0 * PI;
    }
    while (angulo < -PI) {
        angulo = angulo + 2.0 * PI;
    }
    return angulo;
}

// 4. Normalizar un valor en un rango minimo y maximo (Min-Max scaling)
double normalizar(double valor, double minimo, double maximo) {
    if (minimo == maximo) {
        return 0.0; // Para evitar division por cero
    }
    return (valor - minimo) / (maximo - minimo);
}

// 5. Aproximacion del seno usando la serie de Taylor
double seno(double x) {
    x = normalizarAngulo(x);
    double suma = 0.0;
    int signo = 1;
    
    // Usamos 10 terminos. La serie solo utiliza exponentes impares: 1, 3, 5...
    for (int i = 0; i < 10; i++) {
        int exponente = 2 * i + 1;
        suma = suma + signo * (potencia(x, exponente) / factorial(exponente));
        signo = signo * -1; // Alternamos el signo entre positivo y negativo
    }
    return suma;
}

// 6. Aproximacion del coseno usando la serie de Taylor
double coseno(double x) {
    x = normalizarAngulo(x);
    double suma = 0.0;
    int signo = 1;
    
    // Usamos 10 terminos. La serie solo utiliza exponentes pares: 0, 2, 4...
    for (int i = 0; i < 10; i++) {
        int exponente = 2 * i;
        suma = suma + signo * (potencia(x, exponente) / factorial(exponente));
        signo = signo * -1; // Alternamos el signo entre positivo y negativo
    }
    return suma;
}

void run() {
    std::cout << "--- Pruebas de Funciones Matematicas ---\n\n";
    
    std::cout << "Valor Absoluto de -5.5: " << valorAbsoluto(-5.5) << "\n";
    std::cout << "Raiz Cuadrada de 16.0: " << raizCuadrada(16.0) << "\n";
    std::cout << "Exponencial de 1.0 (e^1): " << exponencial(1.0) << "\n";
    
    // Prueba de la funcion de normalizar
    std::cout << "Normalizar el valor 50 en un rango de [0, 100]: " << normalizar(50.0, 0.0, 100.0) << "\n";
    
    std::cout << "\nSeno de PI/2 (deberia ser aprox 1): " << seno(PI / 2.0) << "\n";
    std::cout << "Coseno de PI (deberia ser aprox -1): " << coseno(PI) << "\n";
    std::cout << "Seno de 0: " << seno(0.0) << "\n";
    std::cout << "Coseno de 0: " << coseno(0.0) << "\n";

}
