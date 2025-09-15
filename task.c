// second.c
#include <stdio.h>
#include <stdlib.h>

char check(long long n, const long long *numbers, int count)
{
    if (!numbers || count <= 0)
        return 0;

    if (n == 0)
    {
        for (int i = 0; i < count; ++i)
        {
            if (numbers[i] == 0)
                return 1;
        }
        return 0;
    }

    for (int i = 0; i < count; ++i)
    {
        long long x = numbers[i];
        if (x % n == 0)
        {
            long long y = x / n;
            if (y % n == 0)
            {
                return 1;
            }
        }
    }
    return 0;
}

int main(int argc, char *argv[])
{
    const char *filename = (argc >= 2) ? argv[1] : "input.txt";

    long long n;
    printf("Введите n: ");
    if (scanf("%lld", &n) != 1)
    {
        printf("Ошибка: не удалось прочитать n.\n");
        return 1;
    }

    FILE *f = fopen(filename, "r");
    if (!f)
    {
        printf("Не удалось открыть файл\n");
        return 2;
    }

    // Читаем все числа из файла в динамический массив (перерастает по мере необходимости)
    long long *arr = NULL;
    int count = 0, cap = 0;

    long long x;
    while (fscanf(f, "%lld", &x) == 1)
    {
        if (count == cap)
        {
            int new_cap = cap ? cap * 2 : 16;
            long long *tmp = (long long *)realloc(arr, (size_t)new_cap * sizeof(long long));
            if (!tmp)
            {
                free(arr);
                fclose(f);
                printf("Ошибка: недостаточно памяти\n");
                return 3;
            }
            arr = tmp;
            cap = new_cap;
        }
        arr[count++] = x;
    }
    fclose(f);
    f = NULL;

    char ok = check(n, arr, count);
    free(arr);
    arr = NULL;

    if (ok)
    {
        printf("YES\n");
    }
    else
    {
        printf("NO\n");
    }
    return 0;
}
