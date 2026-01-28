/*Name: B.Hari Lakshman Prasad
Roll no:23CS10009
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void swap(int *a,int *b){
    int temp=*b;
    *b=*a;
    *a=temp;
}

//Improved Quicksort

void partition(int *A, int p, int r, int *p1, int *p2) {
    int pivot = A[p];
    int i = p, j = p, k = r;
    
    while (j <= k) {
        if (A[j] < pivot) {
            swap(&A[i], &A[j]);
            i++;
            j++;
        } else if (A[j] > pivot) {
            swap(&A[j], &A[k]);
            k--;
        } else {
            j++;
        }
    }
    
    *p1 = i - 1;
    *p2 = k + 1;
}

void quicksort(int *A,int p,int r){
    if (p>=r) return;
        int a,b;
        partition(A,p,r,&a,&b);
        quicksort(A,p,a);
        quicksort(A,b,r);
}

int main(){
    int n;
    printf("n:");
    scanf("%d",&n);
    int A[n];
    printf("Enter the elements:\n");
    for(int i=0;i<n;i++){
        scanf("%d",&A[i]);
    }
    quicksort(A,0,n-1);
    printf("Elements after sorting: ");
    for(int i=0;i<n;i++){
        printf("%d ",A[i]);
    }
    printf("\n");
    return 0;
}
