#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int main() {
    double x, y;

    printf("Enter x: ");
    scanf("%lf", &x);

    if (x >= 10 && x < 100)  //(два амперсанди)
    {
        // ln(x²/10) + 2
        y = log((x * x) / 10.0) + 2;
    }
    else if (x >= 100 && x < 1000) 
    {
        // log₁₀(x) + (x² - 4)/(x³ + 5)
        y = log10(x) + (pow(x,2) - 4) / (pow(x,3) + 5);
    }
    else if (x >= 1800 && x < 2000) 
    {
        // -3sin²(x) + 3
        y = -3 * pow(sin(x), 2) + 3;
    }
    else 
    {
        y = 1;  // для всіх інших значень x
    }

    system("cls");
    printf("x = %.2lf\n", x);
    printf("y = %.6lf\n", y);

    return 0;
}
