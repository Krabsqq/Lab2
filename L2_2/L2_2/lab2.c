#define CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include "lab2.h"

// Викликаю функцію для рішення підінтегрального виразу: f(x) = 1/sqrt(25 + 3*x)
double integrand(double x) {
    // Обчислюємо значення функції в точці x
    double denominator = 25.0 + 3.0 * x;
    double result = 1.0 / sqrt(denominator);
    return result;
}

// Викликаю функцію для методу лівих прямокутників
double rectangle_method_left(double a, double b, int n) {
    // Обчислюємо крок інтегрування
    double h = (b - a) / n;
    // Ініціалізуємо суму
    double sum = 0.0;

    // Проходимо по всіх проміжках
    for (int i = 0; i < n; i++) {
        // Обчислюємо координату лівої границі
        double x = a + i * h;
        // Додаємо значення функції до суми
        sum += integrand(x);
    }

    // Повертаємо результат - суму помножену на крок
    return sum * h;
}

// Викликаю функцію для метоу правих прямокутників
double rectangle_method_right(double a, double b, int n) {
    // Обчислюємо крок інтегрування
    double h = (b - a) / n;
    // Ініціалізуємо суму
    double sum = 0.0;

    // Проходимо по всіх проміжках
    for (int i = 1; i <= n; i++) {
        // Обчислюємо координату правої границі
        double x = a + i * h;
        // Додаємо значення функції до суми
        sum += integrand(x);
    }

    // Повертаємо результат - суму помножену на крок
    return sum * h;
}

// Викликаю функцію для методу трапецій
double trapezoid_method(double a, double b, int n) {
    // Обчислюємо крок інтегрування
    double h = (b - a) / n;
    // Ініціалізуємо змінну для суми значень на кінцях проміжку
    double sum = (integrand(a) + integrand(b)) / 2.0;

    // Проходимо по внутрішніх точках
    for (int i = 1; i < n; i++) {
        // Обчислюємо координату поточної точки
        double x = a + i * h;
        // Додаємо значення функції до суми
        sum += integrand(x);
    }

    // Повертаємо результат - суму помножену на крок
    return sum * h;
}

// Метод Сімпсона (парабол)
double simpson_method(double a, double b, int n) {
    // Для методу Сімпсона кількість проміжків має бути парною
    int adjusted_n = n;
    if (n % 2 != 0) {
        adjusted_n = n + 1;
    }

    // Обчислюємо крок інтегрування
    double h = (b - a) / adjusted_n;
    // Ініціалізуємо змінну для суми значень на кінцях проміжку
    double sum = integrand(a) + integrand(b);

    // Проходимо по внутрішніх точках
    for (int i = 1; i < adjusted_n; i++) {
        // Обчислюємо координату поточної точки
        double x = a + i * h;
        // Визначаємо коефіцієнт для поточної точки
        if (i % 2 == 0) {
            // Для парних вузлів - коефіцієнт 2
            sum += 2.0 * integrand(x);
        }
        else {
            // Для непарних вузлів - коефіцієнт 4
            sum += 4.0 * integrand(x);
        }
    }

    // Повертаємо результат за формулою Сімпсона
    return sum * h / 3.0;
}

// Функція уточнення інтеграла
int refine_integral(int method_choice, double a, double b, int initial_n, double epsilon, int max_steps) {
    // Ініціалізуємо змінні для обчислень
    double I1, I2, delta;
    int steps = 0;
    int n = initial_n;

    // Виконуємо цикл уточнення
    while (steps < max_steps) {
        // Обчислюємо інтеграли для n та n+2 обраним методом
        switch (method_choice) {
        case 1:  // Ліві прямокутники
            I1 = rectangle_method_left(a, b, n);           
            I2 = rectangle_method_left(a, b, n + 2);
            break;
        case 2:  // Метод трапецій
            I1 = trapezoid_method(a, b, n);
            I2 = trapezoid_method(a, b, n + 2);
            break;
        case 3:  // Метод Сімпсона
            I1 = simpson_method(a, b, n);
            I2 = simpson_method(a, b, n + 2);
            break;
        case 4:  // Праві прямокутники
            I1 = rectangle_method_right(a, b, n);
            I2 = rectangle_method_right(a, b, n + 2);
            break;
        default:  // Невірний вибір методу
            printf("Invalid method selection.\n");
            return 0;
        }

        // Обчислюємо різницю між двома наближеннями
		delta = fabs(I1 - I2); //fabs - модуль числа

        // Виводимо інформацію про поточну ітерацію
        printf("Step %d: n=%d, I1=%.8lf, I2=%.8lf, Delta=%.8lf\n", steps + 1, n, I1, I2, delta);

        // Збільшуємо лічильник кроків
        steps++;

        // Збільшуємо кількість проміжків на 2
        n += 2;

        // Перевіряємо чи досягнуто необхідної точності
        if (delta <= epsilon) {
            break;
        }
    }

    // Виводимо загальну кількість виконаних ітерацій
    printf("\nNumber of iterations in refinement loop: %d\n", steps);

    // Повертаємо кількість виконаних кроків
    return steps;
}