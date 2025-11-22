#define CRT_SECURE_NO_WARNINGS
#ifndef LAB2_H
#define LAB2_H

// Викликаю функцію для обчислення підінтегрального виразу
double integrand(double x);

// Викликаю функції для методів інтегрування
double rectangle_method_left(double a, double b, int n);
double rectangle_method_right(double a, double b, int n);
double trapezoid_method(double a, double b, int n);
double simpson_method(double a, double b, int n);

// Викликаю функцію для уточнення інтеграла
int refine_integral(int method_choice, double a, double b, int initial_n, double epsilon, int max_steps);

#endif