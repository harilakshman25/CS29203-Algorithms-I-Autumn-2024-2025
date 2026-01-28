/*Name: B.Hari Lakshman Prasad
Roll no:23CS10009
*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
int min_arr(int *A,int n){
    int min=A[0];
    for(int i=0;i<n;i++){
        if (A[i]<min){
            min=A[i];
        }
    }
    return min;
}

int possible(int *bus,int buses,int trips,int time){
    int trips_possible=0;
    for(int i=0;i<buses;i++){
        trips_possible+=time/bus[i]; //trips possible with given time 
    }
    if (trips_possible>trips) return 0; //we might need this if there is no exact time possible
    else if (trips_possible==trips) return 1; //when the time is exactly sufficient
    else return 2; //when the time is sufficient
}


int main(){
    int trips,buses;
    printf("Enter the number of trips:");
    scanf("%d",&trips);

    printf("Enter the number of buses:");
    scanf("%d",&buses);

    int bus[buses];

    printf("Enter the array bus[]:\n");
    for(int i=0;i<buses;i++){
        scanf("%d",&bus[i]);
    }
    int minimum=min_arr(bus,buses); // The one having the minimum hrs/trip
    int max_time=trips*minimum; //maximum time we might need for the trips
    int time[max_time];
    for(int i=1;i<=max_time;i++) {
        time[i-1]=i;
    }


   /* what we are looking for is the least time.So from the possible function mentioned above the time array
   would have possibilities like this 2 2 2 ...2 1 0..0 0 in this case we need to return the time value with possb 1
   or might look this also 2.....2 0.....0 in this case we need to return the first "time" with 0 */

   //so we can observe that the needed index is (highest index of 2 )+1 if present otherwise 0 

   //Note: time array  is already in sorted order
    
    //binary search for the time possible from the above conditions
    int l=0,r=max_time-1,h=-1;
    while (l<=r){
        int mid=l+(r-l)/2;
        int check=possible(bus,buses,trips,time[mid]);
        if (check==2){
           h=mid;             //This would check for the highest index of 2
           l=mid+1;
        }
        else if(check<2){
            r=mid-1;
        }
    }
    int index=(h!=-1)?h+1:0; //if h is not changed then it would mean there are no two's so the first index would be the answer 
    printf("Minimum Time required is %d\n",time[index]);
}