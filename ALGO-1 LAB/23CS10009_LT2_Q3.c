/*Name:B.Hari Lakshman Prasad
\Roll No:23CS10009*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int  min(int a,int b){
    return (a>b)?b:a;
}

int rec_solve(int* arr,int n,int t){
    if(t<=0 ||t<arr[0]) return INT_MAX;
    int min_coins=0;
    int temp=t,flag=0;
    for(int i=0;i<n;i++){
        if(t>arr[i]){
            flag=1;
            temp=min(temp,rec_solve(arr,n,t-arr[i]));
        }
    }
    min_coins=flag+temp;
    return min_coins;
}

int main(){
   int num_denom,target;
   printf("No of Denominations: ");
   scanf("%d",&num_denom);

   int coins[num_denom];
   
   printf("Coin Denominations: ");
   for(int i=0;i<num_denom;i++){
      scanf("%d",&coins[i]);
   }

   printf("Enter the Target Value: ");
   scanf("%d",&target);

   printf("The minimum number of coins required to get the desired change is: %d\n",rec_solve(coins,num_denom,target));
}