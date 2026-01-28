/* Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define max_len 10000

int min_del(char *s){
    int len=strlen(s);
    int del[len]; // del[i] for storing deletions upto i th index

    del[0]=0;
    int count_b=0;

    if (s[0]=='b') count_b=1; 

    for(int i=1;i<len;i++)
    {
        if (s[i]=='b'){  //if the character is b then inc count
           count_b+=1;
           del[i]=del[i-1];
        }
        else {
         del[i]=(del[i-1]+1<count_b)?del[i-1]+1:count_b; //decideing whether to delete a or b
        }
    }
    return del[len-1];
}

int main(){
    char S[max_len];

    printf("Enter the string :");
    scanf("%s",S);

    printf("Minimum number of deletion needed is:%d\n",min_del(S));

    return 0;
}