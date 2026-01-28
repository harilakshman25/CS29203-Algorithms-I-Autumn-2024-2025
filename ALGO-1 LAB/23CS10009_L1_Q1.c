/*Name:B.Hari Lakshman Prasad
Roll no:23CS10009
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(){
   int n;
   int *a;
   int flag1=1,flag3=1,flag2=1,flag4=1;
   int p1,p2,p3,s1,s2,s3;
   printf("Enter the no of frames n:");
   scanf("%d",&n);
   a=(int*) malloc(sizeof(int)*n);
   if (a==NULL){
     printf("Memory allocation Failed\n");
     return 0;
   }
   printf("Enter the Sequence of Frames for validation:\n");
   for(int i=0;i<n;i++){
    scanf("%d",&a[i]);
   }
   //Brute Force
   for(int i=1;i<n-1;i++){
    for(int j=i+1;j<n;j++){
     for (int k=j+1;k<n+1;k++){
        s1=i,s2=j,s3=k;
        for(int l=0;l<n;l++){
            if(a[l]==s1){
                p1=l;
                break;
            }
        }
        for(int l=0;l<n;l++){
            if(a[l]==s2){
                p2=l;
                break;
            }
        }
        for(int l=0;l<n;l++){
            if(a[l]==s3){
                p3=l;
                break;
            }
        }
        if (p1>p3 && p2>p1){
            flag1=0;
            break;
        }
        if (!flag1) break;
     }
     if (!flag1) break;
    }
    if (!flag1) break;
   }

   if (flag1) printf("Method(a):Valid Sequence\n");
   else printf("Method(a):Invalid Sequence\n");


   //slightly better brute force
   for(int i=0;i<n-2;i++){
    for(int j=i+1;j<n-1;j++){
     for (int k=j+1;k<n;k++){
        if ((a[i]>a[k])&& (a[k]>a[j])){
            flag2=0;
            break;
        }
        }
        if (!flag2) break;
    }
    if (!flag2) break;
   }
   if (flag2) printf("Method(b):Valid Sequence\n");
   else printf("Method(b):Invalid Sequence\n");


   //More better solution
   int check;
   for (int i=0;i<n-1;i++){
     check=INT_MAX;
     for (int j=i+1;j<n;j++){
        if (a[j]<a[i]){
            if (check>a[j]){
              check=a[j];
            }
           else{
             flag3=0;
             break;
           }
     }
   }
   if (!flag3) break;
   }


   if (flag3) printf("Method(c):Valid Sequence\n");
   else printf("Method(c):Invalid Sequence\n");

   //Linear solution
    int stack[n], top = -1, b= 1;     //Implementing a stack based approach
    for(int i = 0 ; i <n ; i++)
    {
        while(b <= a[i])
        {
            stack[++top] = b;              // If we have a current largest element lets say "5", the stack has elements from 1 to 5 and a is 6,
            b++;                           // Then 5 gets popped, and if any element except 4 comes up from 1 to 3 that means as per the given constraint,
        }                                  // 4 will definity appear later on thus making the arrangement invalid, so return 0.
        if(top == -1){
           flag4=0;
           break;
        }
            
        
        if(stack[top] != a[i]){
           flag4=0;
           break;
        }
            
        int ele = stack[top--];             //Popping
    }
    
    if (flag4) {
        printf("Method(d):Valid Sequence\n");
    } else {
        printf("Method(d):Invalid Sequence\n");
    }
   free(a);
   return 0;
}