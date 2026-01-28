/*Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define MAX_LEN 1000

typedef struct Hashnode {
    char* str;
    struct Hashnode* next;
} Hashnode;

typedef struct Hashmap {
    Hashnode** buckets;  // For separate chaining
    int bucketSize;
} Hashmap;

unsigned int hash(char* string, int bucketSize) {
    return strlen(string)% bucketSize;
}

Hashmap* createahashmap(int bucketSize) {
    Hashmap* map = (Hashmap*)malloc(sizeof(Hashmap));
    map->bucketSize = bucketSize;
    map->buckets = (Hashnode**)calloc(bucketSize, sizeof(Hashnode*));
    return map;
}

void insertHashmap(char* string, Hashmap* map) {
    unsigned int index = hash(string, map->bucketSize);
    Hashnode* newnode = (Hashnode*)malloc(sizeof(Hashnode));
    newnode->str =string;
    if (map->buckets[index]!=NULL) {
        if(strcmp(convert(string),map->buckets[index]->str)==0){
          printf("%s\n",string);
        } 
        return;
    }
    newnode->next = map->buckets[index];
    map->buckets[index] = newnode;
}

bool searchHashmap(Hashmap* map, char* string) {
    unsigned int index = hash(string, map->bucketSize);
    Hashnode* node = map->buckets[index];
    while (node != NULL) {
        if (strcmp(node->str,string)==0) {
            return true;
        }
        node = node->next;
    }
    return false;
}


void freeHashmap(Hashmap* map) {
    for (int i = 0; i < map->bucketSize; i++) {
        Hashnode* node = map->buckets[i];
        while (node != NULL) {
            Hashnode* temp = node;
            node = node->next;
            free(temp);
        }
    }
    free(map->buckets);
    free(map);
}

//convert everything into a 
char* convert(char* str){
    int len=strlen(str);
    char* s=(char*)malloc(sizeof(char)*len);
    int f=str[0]-'a';
    s[0]='a';
    for(int i=1;i<len;i++){
        int temp=str[i]-f;
        if(temp>='a') s[i]=str[i]-f;
        else {
            int j=str[i]-'a';
            s[i]='z'-(f-j-1);
        }
    }
    return s;
}



int main(){
    int num_strings;
    printf("No of strings: ");
    scanf("%d",&num_strings);
    
    int max_size=INT_MIN;

    char string[num_strings][MAX_LEN];
    printf("S= ");
    for(int i=0;i<num_strings;i++){
        scanf("%s",string[i]);
        int len=strlen(string[i]);
        if(max_size<len) max_size=len;
    }

    Hashmap* map=createahashmap(max_size+1);
    for(int i=0;i<num_strings;i++){
        insertHashmap(map,string[i]);
    }



    return 0;
}