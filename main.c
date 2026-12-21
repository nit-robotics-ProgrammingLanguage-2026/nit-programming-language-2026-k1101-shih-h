#include <stdio.h>

#define MAX_N 100000

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1) return 0;

    if (n < 0 || n > MAX_N) return 0;

    if (n < 2)
    {
        printf("0\n");
        return 0;
    }

    /* 0: 素数候補, 1: 合成数（スタック溢れを防ぐため static 配列を使用） */
    static unsigned char is_composite[MAX_N + 1];
    is_composite[0] = 1;
    is_composite[1] = 1;

    /* i * i のオーバーフローを避けつつ、i の倍数を除外する */
    for (int i = 2; i <= n / i; i++)
    {
        if (is_composite[i] == 0)
        {
            for (int multiple = i * i; multiple <= n; multiple += i)
            {
                is_composite[multiple] = 1;
            }
        }
    }

    int count = 0;
    for (int i = 2; i <= n; i++)
    {
        if (is_composite[i] == 0)
        {
            count++;
        }
    }

    printf("%d\n", count);
    return 0;
}