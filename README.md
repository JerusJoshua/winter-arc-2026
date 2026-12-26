# Winter Arc Portfolio

ECE learning projects in C, prepared for the Winter Arc.

## Projects

### Marks Calculator

[Source](marks.c) · [Grading rules](GRADING.md) · [Example](EXAMPLE.md)

Reads five marks and prints the total, average and sample grade.

```sh
cc -std=c11 -Wall -Wextra marks.c -o marks
./marks
```

The earlier Python version is also available in [marks.py](marks.py).

### Voltage Summary

[Source](voltage_summary.c) · [Instructions and example](VOLTAGE.md)

Reads voltage measurements and reports the minimum, maximum and mean. The new concept is calculating a running summary without storing all readings.

```sh
cc -std=c11 -Wall -Wextra voltage_summary.c -o voltage_summary
./voltage_summary
```

## Learning links

- [LeetCode profile](https://leetcode.com/u/JerusJoshua/)
- [LinkedIn](https://www.linkedin.com/in/jerus-joshua-npr-ece)
- [2027 reflection prompts and proposed goals](2027.md)

## Credit

AI assistance was used to draft the programs and documentation. Review, run and adapt the examples. Add your actual course certificates, project demo and activity results when available.

[30 accepted LeetCode practice problems](LEETCODE.md)
