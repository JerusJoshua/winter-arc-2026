#include <stdio.h>

int main(void) {
    double total = 0, mark;
    for (int i = 1; i <= 5; ++i) {
        printf("Subject %d marks (0-100): ", i);
        if (scanf("%lf", &mark) != 1 || !(mark >= 0 && mark <= 100)) {
            puts("Invalid mark.");
            return 1;
        }
        total += mark;
    }
    double average = total / 5;
    char grade = average >= 80 ? 'A' : average >= 60 ? 'B' : average >= 40 ? 'C' : 'F';
    printf("Total: %.2f/500\nAverage: %.2f%%\nGrade: %c\n", total, average, grade);
    return 0;
}
