#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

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
 * @param   eps Заданная точность вычислений (порог отбрасывания членов ряда).
 * @return  Вычисленная сумма ряда S(x).
 */
double getSeriesSum(const double x, const double eps);

/**
 * @brief   Точка входа в программу. Табулирует функцию и сумму её ряда на заданном отрезке.
 * @return  Код завершения программы (0 при успешном выполнении).
 */
int main()
{
    const double X_BEGIN = 0.1;
    const double X_END = 1.0;
    const double STEP = 0.1;
    const double EPS = 1e-4;

    checkStep(STEP);
    checkSegment(X_BEGIN, X_END);
    checkEpsilon(EPS);

    printf("%-12s | %-15s | %-15s\n", "x", "y(x)", "S(x)");
    printf("-----------------------------------------------\n");

    for (double x = X_BEGIN; x <= X_END + DBL_EPSILON; x += STEP)
    {
        double exactValue = getY(x);
        double seriesValue = getSeriesSum(x, EPS);
        printf("%-12.6lf | %-15.6lf | %-15.6lf\n", x, exactValue, seriesValue);
    }

    return 0;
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

    while (fabs(term) >= eps)
    {
        sum += term;
        term *= (x * x) / ((2.0 * n - 1.0) * (2.0 * n));
        n++;
    }

    return sum;
}
