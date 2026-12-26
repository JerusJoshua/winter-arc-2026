# Voltage Summary

A command line C program that reads a series of voltage measurements and reports their minimum, maximum and mean.

New concept: processing a variable number of readings in a loop without storing the full array.

Compile and run:

```sh
cc -std=c11 -Wall -Wextra voltage_summary.c -o voltage_summary
./voltage_summary
```

Example: enter count 3, then 1.2, 1.5 and 1.8. The expected minimum is 1.200 V, maximum 1.800 V and average 1.500 V.

AI assistance was used to draft this example. Review the code and try your own readings.
