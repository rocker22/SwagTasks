#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <math.h>

/**
 * @brief Считывает вещественное число с клавиатуры с проверкой корректности ввода.
 * @param message Приглашение ко вводу, выводимое пользователю.
 * @return Введенное вещественное число типа double.
 */
double getValue(const char* message);

/**
 * @brief Считывает целое число с клавиатуры с проверкой корректности ввода.
 * @param message Приглашение ко вводу, выводимое пользователю.
 * @return Введенное целое число типа int.
 */
int getInt(const char* message);

/**
 * @brief Проверяет, что целое число является строго положительным.
 * @param n Проверяемое целое число.
 */
void checkPositive(const int n);

/**
 * @brief Проверяет, что заданная точность e является строго положительной.
 * @param e Проверяемое значение точности.
 */
void checkEpsilon(const double e);

/**
 * @brief Вычисляет рекуррентный множитель для перехода к следующему члену ряда.
 * @param k Индекс текущего члена последовательности.
 * @return Значение коэффициента умножения для получения (k + 1)-го члена.
 */
double getCoef(const int k);

/**
 * @brief Вычисляет сумму членов последовательности от k = 0 до n.
 * @param n Верхняя граница индекса суммирования.
 * @return Вычисленная частичная сумма ряда.
 */
double sumN(const int n);

/**
 * @brief Вычисляет сумму членов последовательности, по модулю не меньших заданного e.
 * @param e Пороговое значение модуля члена ряда.
 * @return Сумма слагаемых, удовлетворяющих условию |a_k| >= e.
 */
double sumE(const double e);

/**
 * @brief Точка входа в программу.
 * @return Код завершения программы (0 при успешном выполнении).
 */
int main(void)
{
    int n = getInt("Enter n: ");
    checkPositive(n);
    double e = getValue("Enter e: ");
    checkEpsilon(e);

    printf("Sum for n = %d is: %lf\n", n, sumN(n));
    printf("Sum of elements >= %lf is: %lf\n", e, sumE(e));

    return 0;
}

double getValue(const char* message)
{
    if (message != NULL)
    {
        printf("%s", message);
    }
    double value = 0.0;
    if (scanf("%lf", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }
    return value;
}

int getInt(const char* message)
{
    if (message != NULL)
    {
        printf("%s", message);
    }
    int value = 0;
    if (scanf("%d", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }
    return value;
}

void checkPositive(const int n)
{
    if (n <= 0)
    {
        printf("Error, n has to be positive\n");
        exit(1);
    }
}

void checkEpsilon(const double e)
{
    if (e <= 0.0)
    {
        printf("Error, e has to be positive\n");
        exit(1);
    }
}

double getCoef(const int k)
{
    return -1.0 / ((2.0 * k + 1.0) * (2.0 * k + 2.0));
}

double sumN(const int n)
{
    double a = 1.0;
    double result = a;
    for (int i = 0; i < n; i++)
    {
        a *= getCoef(i);
        result += a;
    }
    return result;
}

double sumE(const double e)
{
    double a = 1.0;
    double result = 0.0;
    for (int i = 0; fabs(a) >= e - DBL_EPSILON; i++)
    {
        result += a;
        a *= getCoef(i);
    }
    return result;
}
