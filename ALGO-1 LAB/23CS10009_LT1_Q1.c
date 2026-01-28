/*Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int f(int x){
    return 3*x-100;
}

int min_int(){
   int i=1;
   while (!(f(i)>=0)) i*=2; //stop when we reach a point when a function is >=0

   //Now we can guarantee that the our min_int will be in the interval [i/2,i]
   /*Lets do a binary search in this interval, our function will be like this in the above interval
     [-,-,-,-,.....,0,0,0,0,...,+,+,....]*/
   //our goal is to find first occurence of non negative int

   int l=i/2,r=i; //bounds of our search interval
   while(l<r){
     int m=l+(r-l)/2;
     if (f(m)<0){
        if (f(m+1)>=0) return m+1;  
        else l=m+1;
     }
     else r=m-1;
   }
   return l;
}

int main(){
    //function f(X)=3X-100
    printf("The min value at which the given function is +ve is :%d\n",min_int());
    return 0;
}