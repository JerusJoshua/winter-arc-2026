#include <stdio.h>

int main(void) {
    int count;
    double value, sum = 0, minimum = 0, maximum = 0;
    printf("Number of voltage readings: ");
    if (scanf("%d", &count) != 1 || count < 1 || count > 1000) {
        puts("Enter a count between 1 and 1000.");
        return 1;
    }
    for (int i = 0; i < count; ++i) {
        printf("Reading %d (V): ", i + 1);
        if (scanf("%lf", &value) != 1 || !(value >= -1000000 && value <= 1000000)) {
            puts("Invalid voltage reading.");
            return 1;
        }
        if (i == 0 || value < minimum) minimum = value;
        if (i == 0 || value > maximum) maximum = value;
        sum += value;
    }
    printf("Minimum: %.3f V\nMaximum: %.3f V\nAverage: %.3f V\n",
           minimum, maximum, sum / count);
    return 0;
}
