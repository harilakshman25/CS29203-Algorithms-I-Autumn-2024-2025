/* Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/

#include <stdlib.h>
#include <stdio.h>

const int MAX_TAKE = 4, INF = 1e9;

int max(int x, int y)
{
    return (x > y ? x : y);
}

int *initArr(int n, int def_value)
{
    int *ret = (int *)malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++)
        ret[i] = def_value;
    return ret;
}

int **initDp(int n, int m, int def_value)
{
    int **dp = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
        dp[i] = initArr(m, def_value);
    return dp;
}

int main()
{
    int n;
    scanf("%d", &n);

    if (n < 4)
        return 0;

    int *arr = initArr(n, 0);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    int **dp = initDp(n, MAX_TAKE, -INF);

    dp[n - 1][0] = arr[n - 1];
    for (int i = n - 2; i >= 0; i--)
        dp[i][0] = max(dp[i + 1][0], arr[i]);

    for (int take = 1; take < MAX_TAKE; take++)
    {
        for (int i = n - 1 - take; i >= 0; i--)
        {
            dp[i][take] = max(dp[i + 1][take], dp[i + 1][take - 1] + (take % 2 ? -arr[i] : arr[i]));
        }
    }

    printf("%d", dp[0][MAX_TAKE-1]);
    return 0;
}