def read_marks():
    marks = []
    for i in range(1, 6):
        while True:
            try:
                mark = float(input(f"Subject {i} marks (0-100): "))
                if 0 <= mark <= 100:
                    marks.append(mark)
                    break
            except ValueError:
                pass
            print("Enter a number between 0 and 100.")
    return marks


def calculate(marks):
    total = sum(marks)
    average = total / len(marks)
    grade = "A" if average >= 80 else "B" if average >= 60 else "C" if average >= 40 else "F"
    return total, average, grade


def main():
    total, average, grade = calculate(read_marks())
    print(f"Total: {total:.2f}/500")
    print(f"Average: {average:.2f}%")
    print(f"Grade: {grade}")


if __name__ == "__main__":
    main()
