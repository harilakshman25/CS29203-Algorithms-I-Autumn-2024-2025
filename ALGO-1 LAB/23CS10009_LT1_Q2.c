/*Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
}

void printarr(int *arr,int n){
    for(int i=0;i<n;i++) printf("%d ",arr[i]);
    printf("\n");
}

int partiton(int *arr,int p,int r){
   int pivot=arr[p],s=p,e=r;
   while (s<e){
        while (pivot>=arr[s] && s<r) s++;
        while(pivot<arr[e]) e--;
        if(s<e) swap(&arr[s],&arr[e]);
   }
   swap(&arr[p],&arr[e]);
   return e;
}

void quicksort(int *arr,int p,int r){
  if(p>=r) return;
  int q=partiton(arr,p,r);
  quicksort(arr,p,q-1);
  quicksort(arr,q+1,r);
}

int max_games(int *Jump, int *Member, int Num_games, int Num_members, int Num_drinks, int Drink_energy) {
    quicksort(Jump, 0, Num_games - 1);   // Sorting Jump
    quicksort(Member, 0, Num_members - 1);  // Sorting Member

    int games_won = 0, i = 0, j = 0;

    while (i < Num_members && j < Num_games) {
        if (Member[i] >= Jump[j] || (Num_drinks > 0 && Member[i] + Drink_energy >= Jump[j])) {
            games_won++;
            if (Member[i] < Jump[j]) Num_drinks--;  // Drink used
            j++;  // Move to next game
        }
        i++;  // Move to the next member
    }
    return games_won;
}





int main(){
    int num_games;
    int num_members;
    int num_drinks;
    int drink_energy;
    
    //...........................Jump Array...........................//

    printf("Number of games in the game:");
    scanf("%d",&num_games);

    int jump[num_games];
    printf("Enter the Jump Lenghts of the games(num_games=%d):",num_games);
    for(int i=0;i<num_games;i++){
       scanf("%d",&jump[i]);
    }
    
    //..................................................................//



    //.........................Team_array............................................//

    printf("Number of members in the Kgp_team:");
    scanf("%d",&num_members);

    int member[num_members];
    printf("Enter the Jump Lenghts of the Team members(num_games=%d):",num_members);
    for(int i=0;i<num_members;i++){
       scanf("%d",&member[i]);
    }

    //..............................................................................//

    printf("Enter the number of drinks available:");
    scanf("%d",&num_drinks);

    printf("Enter the energy of each drink i.e extra distance:");
    scanf("%d",&drink_energy);
    

   printf("Maximum number of games that can be win is %d\n",max_games(jump,member,num_games,num_members,num_drinks,drink_energy));

   return 0;
}