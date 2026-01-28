/*
Name:B.Hari Lakshman Prasad
Roll No:23CS10009
*/

#include <stdio.h>
#include <stdlib.h>

/*The idea is that if max_parts is more than other_parts then we could not arrange all the remaining parts in b/w max_parts
  so in that case some assignments of the max_parts can not be submitted we submit same as other_parts from max_parts then 
  lastly we manange to submit another part of the max_parts 
  
  If max_parts is less ,then definitely we would be able to arrange all the assignments 
*/
int Weeks(int *parts,int num_assignments){
    int max_parts=parts[0];
    int total_parts=parts[0];
    for(int i=1;i<num_assignments;i++){
       max_parts=(max_parts<parts[i])?parts[i]:max_parts;
       total_parts+=parts[i];
    }
    int other_parts=total_parts-max_parts;
    return (max_parts>other_parts+1)?2*other_parts+1:total_parts;
}

int main(){
    int assignments;
    printf("Enter the no of assignments:");
    scanf("%d",&assignments);

    int parts[assignments];

    printf("Enter no parts for each assignment:");
    for(int i=0;i<assignments;i++){
        scanf("%d",&parts[i]);
    }

    int weeks=Weeks(parts,assignments);
    printf("Total no of weeks needed:%d",weeks);
}
