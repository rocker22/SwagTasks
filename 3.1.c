#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <stdbool.h>

/**
 * @brief   Считывает вещественное число с клавиатуры.
 * @param   message Указатель на строку-приглашение (может быть NULL).
 * @return  Считанное вещественное число типа double.
 */
double getValue(const char* message);

/**
 * @brief   Проверяет корректность шага табулирования.
 * @param   step Значение шага табулирования.
 * @return  Функция не возвращает значений (void).
 */
void checkStep(const double step);

/**
 * @brief   Проверяет корректность границ отрезка табулирования.
 * @param   xbegin Начальное значение аргумента x.
 * @param   xend   Конечное значение аргумента x.
 * @return  Функция не возвращает значений (void).
 */
void checkSegment(const double xbegin, const double xend);

/**
 * @brief   Проверяет принадлежность аргумента области определения функции (ООФ).
 * @param   x Значение аргумента функции.
 * @return  true, если функция определена в точке x; иначе false.
 */
bool isOOF(const double x);

/**
 * @brief   Вычисляет значение заданной математической функции в точке x.
 * @param   x Значение аргумента функции (должно принадлежать ООФ).
 * @return  Вычисленное значение функции y(x).
 */
double getY(const double x);

/**
 * @brief   Считывает целое положительное (натуральное) число с клавиатуры.
 * @param   message Указатель на строку-приглашение (может быть NULL).
 * @return  Считанное натуральное число типа int.
 */
int getNaturalValue(const char* message);

/**
 * @brief   Вычисляет сумму цифр натурального числа.
 * @param   number Исходное натуральное число.
 * @return  Сумма цифр переданного числа.
 */
int getDigitsSum(int number);

/**
 * @brief   Проверяет выполнение заданных условий делимости и суммы цифр.
 * @param   number Исходное натуральное число.
 * @param   a      Заданное натуральное число A (делитель и порог суммы).
 * @return  true, если оба условия выполняются одновременно; иначе false.
 */
bool checkNumberCondition(const int number, const int a);


/**
 * @brief Точка входа в программу.
 * @return Код завершения программы (0 при успешном выполнении).
 */
int main()
{
    printf("Task 1\n");
    double xbegin = getValue("Enter segment start: ");
    double xend = getValue("Enter segment end: ");
    double step = getValue("Enter step: ");
    
    checkStep(step);
    checkSegment(xbegin, xend);
    
    for (double x = xbegin; x <= xend + DBL_EPSILON; x += step)
    {
        if (isOOF(x))
        {
            printf("x = %lf, y = %lf\n", x, getY(x));
        }
        else
        {
            printf("x = %lf, y is not defined\n", x);
        }
    }

    printf("\nTask 2\n");
    int number = getNaturalValue("Enter a natural number: ");
    int a = getNaturalValue("Enter a natural number A: ");

    if (checkNumberCondition(number, a))
    {
        printf("Result: TRUE (sum of digits > %d and %d is divisible by %d)\n", a, number, a);
    }
    else
    {
        printf("Result: FALSE (conditions are not met)\n");
    }
    
    return 0;
}

double getValue(const char* message)
{
    if (message != NULL)
    {
        printf("%s\n", message);
    }
    double value = 0;
    if (scanf("%lf", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }
    return value;
}

void checkStep(const double step)
{
    if (step <= 0)
    {
        printf("Error, step has to be positive\n");
        exit(1);
    }
}

void checkSegment(const double xbegin, const double xend)
{
    if (xbegin > xend)
    {
        printf("Error, segment begin has to be less or equal segment end\n");
        exit(1);
    }
}

bool isOOF(const double x)
{
    return (fabs(cos(x)) >= FLT_EPSILON);
}

double getY(const double x)
{
    double t = tan(x);
    return t - (1.0 / 3.0) * pow(t, 3) + (1.0 / 5.0) * pow(t, 5) - (1.0 / 3.0);
}

int getNaturalValue(const char* message)
{
    if (message != NULL)
    {
        printf("%s\n", message);
    }
    int value = 0;
    if (scanf("%d", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }
    if (value <= 0)
    {
        printf("Error, number has to be natural (> 0)\n");
        exit(1);
    }
    return value;
}

int getDigitsSum(int number)
{
    int sum = 0;
    while (number > 0)
    {
        sum += number % 10;
        number /= 10;
    }
    return sum;
}

bool checkNumberCondition(const int number, const int a)
{
    return (getDigitsSum(number) > a) && (number % a == 0);
}

