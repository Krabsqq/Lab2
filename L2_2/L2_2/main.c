#define CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include "Prototype.h"

int main() {
    // Îãîëîøóºìî çì³íí³ äëÿ ìåæ ³íòåãðóâàííÿ, âèáîðó ìåòîäó òà òî÷íîñò³
    double a, b;
    int choice;
    double epsilon;

    a = -3.0;
    b = 0.0;

    printf("a = %.2lf, b = %.2lf\n", a, b);

    // Âèâîäèìî ìåíþ âèáîðó ìåòîäó
    printf("Choose a method for refinement loop:\n");
    printf("1 - Left rectangle\n");
    printf("2 - Trapezoid\n");
    printf("3 - Simpson\n");
    printf("4 - Right rectangle\n");
    printf("Your choice: ");

    if (scanf_s("%d", &choice) != 1) {
        printf("Input error.\n");
        return 1;
    }

    // Çàïèòóºìî êîðèñòóâà÷à ïðî áàæàíó òî÷í³ñòü
    printf("Enter desired accuracy epsilon (between 0.0001 and 0.001): ");
    if (scanf_s("%lf", &epsilon) != 1) {
        printf("Input error.\n");
        return 1;
    }

    // Ïåðåâ³ðÿºìî êîðåêòí³ñòü ââåäåíî¿ òî÷íîñò³
    if (epsilon < 0.0001 || epsilon > 0.001) {
        printf("Accuracy is out of allowed range.\n");
        return 1;
    }

    // Îãîëîøóºìî ìàñèâ çíà÷åíü n äëÿ òàáëèö³
    int n_values[] = { 10, 100, 1000, 10000 };
    int table_size = sizeof(n_values) / sizeof(n_values[0]);

    // Îãîëîøóºìî ìàñèâè äëÿ ðåçóëüòàò³â êîæíîãî ìåòîäó
    double left_rect_results[4];
    double trapezoid_results[4];
    double simpson_results[4];
    double right_rect_results[4];

    // Îá÷èñëþºìî ³íòåãðàëè ìåòîäîì ë³âèõ ïðÿìîêóòíèê³â äëÿ âñ³õ çíà÷åíü n
    for (int i = 0; i < table_size; i++) {
        left_rect_results[i] = rectangle_method_left(a, b, n_values[i]);
    }

    // Îá÷èñëþºìî ³íòåãðàëè ìåòîäîì òðàïåö³é äëÿ âñ³õ çíà÷åíü n
    for (int i = 0; i < table_size; i++) {
        trapezoid_results[i] = trapezoid_method(a, b, n_values[i]);
    }

    // Îá÷èñëþºìî ³íòåãðàëè ìåòîäîì Ñ³ìïñîíà äëÿ âñ³õ çíà÷åíü n
    for (int i = 0; i < table_size; i++) {
        simpson_results[i] = simpson_method(a, b, n_values[i]);
    }

    // Îá÷èñëþºìî ³íòåãðàëè ìåòîäîì ïðàâèõ ïðÿìîêóòíèê³â äëÿ âñ³õ çíà÷åíü n
    for (int i = 0; i < table_size; i++) {
        right_rect_results[i] = rectangle_method_right(a, b, n_values[i]);
    }

    // Âèâîäèìî çàãîëîâîê òàáëèö³
    printf("\nTable of integral values for different methods and n:\n");
    printf("---------------------------------------------------------------\n");
    printf("| Method            | n=10       | n=100      | n=1000     | n=10000    |\n");
    printf("---------------------------------------------------------------\n");

    // Âèâîäèìî ðåçóëüòàòè äëÿ ìåòîäó ë³âèõ ïðÿìîêóòíèê³â
    printf("| Left rectangle    | %-10.8lf | %-10.8lf | %-10.8lf | %-10.8lf |\n",
        left_rect_results[0], left_rect_results[1], left_rect_results[2], left_rect_results[3]);

    // Âèâîäèìî ðåçóëüòàòè äëÿ ìåòîäó òðàïåö³é
    printf("| Trapezoid         | %-10.8lf | %-10.8lf | %-10.8lf | %-10.8lf |\n",
        trapezoid_results[0], trapezoid_results[1], trapezoid_results[2], trapezoid_results[3]);

    // Âèâîäèìî ðåçóëüòàòè äëÿ ìåòîäó Ñ³ìïñîíà
    printf("| Simpson           | %-10.8lf | %-10.8lf | %-10.8lf | %-10.8lf |\n",
        simpson_results[0], simpson_results[1], simpson_results[2], simpson_results[3]);

    // Âèâîäèìî ðåçóëüòàòè äëÿ ìåòîäó ïðàâèõ ïðÿìîêóòíèê³â
    printf("| Right rectangle   | %-10.8lf | %-10.8lf | %-10.8lf | %-10.8lf |\n",
        right_rect_results[0], right_rect_results[1], right_rect_results[2], right_rect_results[3]);

    // Âèâîäèìî íèæíþ ìåæó òàáëèö³
    printf("---------------------------------------------------------------\n");

    // Âñòàíîâëþºìî ïàðàìåòðè äëÿ ïðîöåñó óòî÷íåííÿ
    int initial_n = 2;
    int max_steps = 100;

    // Îãîëîøóþ çì³ííó òà ïðèñâîþþ çíà÷åííÿ ôóíêö³¿ äëÿ óòî÷íåííÿ ³íòåãðàëà
    int steps = refine_integral(choice, a, b, initial_n, epsilon, max_steps);

    // Âèâîäèìî ô³íàëüí³ ðåçóëüòàòè
    printf("\nDesired accuracy epsilon = %.6lf reached after %d steps.\n", epsilon, steps);

    // Çàâåðøóºìî ïðîãðàìó
    return 0;
}