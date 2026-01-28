/* Name: B. Hari Lakshman Prasad
   Roll No: 23CS10009 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/* Function to return the minimum of two integers */
int min(int a, int b) {
    return (a > b) ? b : a;
}

/* Function to return the maximum of two integers */
int max(int a, int b) {
    return (a > b) ? a : b;
}

/* Function to initialize a 2D array with a default value */
int **initdp(int m, int n, int def_value) {
    int **dp = (int **)malloc(sizeof(int *) * m);
    for (int i = 0; i < m; i++) {
        dp[i] = (int *)malloc(sizeof(int) * n);
        for (int j = 0; j < n; j++) {
            dp[i][j] = def_value;
        }
    }
    return dp;
}

/* Function to find the maximum value in an array segment from index i to j */
int max_ij(int *arr, int i, int j) {
    int max = arr[i];
    for (int k = i + 1; k <= j; k++) {
        max = (max < arr[k]) ? arr[k] : max;
    }
    return max;
}

/* Function to find the minimum value in an array segment from index i to j */
int min_ij(int *arr, int i, int j) {
    int min = arr[i];
    for (int k = i + 1; k <= j; k++) {
        min = (min > arr[k]) ? arr[k] : min;
    }
    return min;
}

/* Recursive function to compute the minimum number of deletions required */
int rec_del(int *S, int i, int j) {
    /* Base case: if segment has one element or the segment condition is met */
    if ((i == j) || (2 * min_ij(S, i, j) > max_ij(S, i, j))) return 0;
    
    /* Compute the minimum deletions needed by considering two cases:
       1. Removing the first element
       2. Removing the last element */
    return 1 + min(rec_del(S, i + 1, j), rec_del(S, i, j - 1));
}

/* Dynamic programming function to compute the minimum number of deletions required */
int dp_del(int *S, int i, int j, int **dp) {
    /* Base case: if segment has one element or the segment condition is met */
    if ((i == j) || (2 * min_ij(S, i, j) > max_ij(S, i, j))) return 0;
    
    /* Return the precomputed value if already computed */
    if (dp[i][j] != INT_MAX) return dp[i][j];
    
    /* Compute the minimum deletions needed by considering two cases:
       1. Removing the first element
       2. Removing the last element */
    int del1 = dp_del(S, i + 1, j, dp);
    int del2 = dp_del(S, i, j - 1, dp);

    dp[i][j] = 1 + min(del1, del2); // Store and return the computed value
    return dp[i][j];
}

int main() {
    int n;
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int *s = (int *)malloc(sizeof(int) * n);
    printf("Enter the elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &s[i]);
    }

    /* Compute and display the minimum number of deletions using recursion */
    printf("++++ Recursive approach:\n");
    printf("   Minimum number of deletions: %d\n", rec_del(s, 0, n - 1));

    /* Initialize the DP table */
    int **dp = initdp(n, n, INT_MAX);

    /* Compute and display the minimum number of deletions using dynamic programming */
    printf("++++ Dynamic approach:\n");
    printf("   Minimum number of deletions: %d\n", dp_del(s, 0, n - 1, dp));

    
    for (int i = 0; i < n; i++) {
        free(dp[i]);
    }
    free(dp);
    free(s);

    return 0;
}
