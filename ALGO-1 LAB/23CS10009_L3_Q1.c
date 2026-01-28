/*
Name:B.Hari Lakshman Prasad
Roll No:23CS10009
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct{
    float start;
    float end;
}Student;


void swap(Student *student1,Student *student2){
     
     float temp_end=student1->end;
     student1->end=student2->end;
     student2->end=temp_end;

     float temp_start=student1->start;
     student1->start=student2->start;
     student2->start=temp_start;
}

int partition(Student* students,int p,int r){
    float pivot=students[p].end;
    int j=p,k=r;
    while(j<k){
        while(students[j].end<=pivot && j<r){
           j++;
        }
        
        while(students[k].end>pivot){
            k--;
        }
        if (j<k){
            swap(&students[j],&students[k]);
        }       
    }
    swap(&students[p],&students[k]);
    return k;
}

void quicksort(Student *students,int p,int r){ //sorting based on end times
    if (p>=r) return ; 
    int q=partition(students,p,r);
    quicksort(students,p,q-1);
    quicksort(students,q+1,r);
}

void Volunteers(Student *students,int num_students,int *num_volunteers){
    //qsort(students,num_students,sizeof(Student),compare_end);
    quicksort(students,0,num_students-1);
    int cur_volunteers=0;
    float *volunteers_end_time=(float*)malloc(sizeof(float)*num_students); //To store the current end times of the cur_volunteers
    for(int i=0;i<num_students;i++){
        int j=0;
        while(j<cur_volunteers && volunteers_end_time[j]>students[i].start){ //check which volunteer end times with student start time
            j++;
        }

        if (j<cur_volunteers){
            volunteers_end_time[j]=students[i].end;
        }
        else {
            volunteers_end_time[++cur_volunteers-1]=students[i].end;
        }
    }
    free(volunteers_end_time);
    *num_volunteers=cur_volunteers;
}

int main(){
    int NUM_STUDENTS;

    printf("Enter the no of students:");
    scanf("%d",&NUM_STUDENTS);

    Student students[NUM_STUDENTS];  //student struct having start and end times attributes

    printf("Enter the start time array:");
    for(int i=0;i<NUM_STUDENTS;i++){
        scanf("%f",&students[i].start);
    }

    printf("Enter the end time array:");
    for(int i=0;i<NUM_STUDENTS;i++){
        scanf("%f",&students[i].end);
    }

    int min_volunteers;
    Volunteers(students,NUM_STUDENTS,&min_volunteers); //TC=O(nlogn)
    printf("Minimum no of volunteers:%d\n",min_volunteers);
    return 0;
}



