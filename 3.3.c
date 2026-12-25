#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

/**
 * @brief   Считывает вещественное число с клавиатуры и проверяет корректность ввода.
 * @param   prompt Сообщение-подсказка для пользователя.
 * @return  Считанное значение типа double.
 */
double inputDouble(const char *prompt);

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
 * @brief   Проверяет корректность заданной точности вычислений.
 * @param   eps Точность вычисления суммы ряда.
 * @return  Функция не возвращает значений (void).
 */
void checkEpsilon(const double eps);

/**
 * @brief   Вычисляет точное значение функции y(x) = (e^x + e^(-x)) / 2.
 * @param   x Значение аргумента функции.
 * @return  Вычисленное значение функции y(x).
 */
double getY(const double x);

/**
 * @brief   Вычисляет сумму функционального ряда в точке x с заданной точностью.
 * @param   x   Значение аргумента функции.
 * @param   eps Заданная точность вычислений (порог точности приближения к y(x)).
 * @return  Вычисленная сумма ряда S(x).
 */
double getSeriesSum(const double x, const double eps);

/**
 * @brief   Точка входа в программу. Табулирует функцию и сумму её ряда на заданном отрезке.
 * @return  Код завершения программы (0 при успешном выполнении).
 */
int main()
{
    double xBegin = inputDouble("Enter X_BEGIN: ");
    double xEnd = inputDouble("Enter X_END: ");
    double step = inputDouble("Enter STEP: ");
    double eps = inputDouble("Enter EPS: ");

    checkStep(step);
    checkSegment(xBegin, xEnd);
    checkEpsilon(eps);

    printf("%-12s | %-15s | %-15s\n", "x", "y(x)", "S(x)");
    printf("-----------------------------------------------\n");

    for (double x = xBegin; x <= xEnd + DBL_EPSILON; x += step)
    {
        double exactValue = getY(x);
        double seriesValue = getSeriesSum(x, eps);
        printf("%-12.6lf | %-15.6lf | %-15.6lf\n", x, exactValue, seriesValue);
    }

    return 0;
}

double inputDouble(const char *prompt)
{
    double value = 0.0;
    printf("%s", prompt);
    if (scanf("%lf", &value) != 1)
    {
        printf("Error, invalid input\n");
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

void checkEpsilon(const double eps)
{
    if (eps <= 0)
    {
        printf("Error, epsilon has to be positive\n");
        exit(1);
    }
}

double getY(const double x)
{
    return (exp(x) + exp(-x)) / 2.0;
}

double getSeriesSum(const double x, const double eps)
{
    double sum = 0.0;
    double term = 1.0; // Нулевой член ряда (n = 0)
    int n = 1;

    do
    {
        sum += term;
        term *= (x * x) / ((2.0 * n - 1.0) * (2.0 * n));
        n++;
    } while (!(fabs(getY(x) - sum) < eps));

    return sum;
}
