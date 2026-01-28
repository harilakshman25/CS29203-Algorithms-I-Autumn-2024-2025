/*Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    int vnum;
    Node** adjList;
} Graph;


Node *createNode(int val) {
    Node *vertex = (Node *)malloc(sizeof(Node));
    vertex->data = val;
    vertex->next = NULL;
    return vertex;
}

Graph *createGraph(int num_vertices) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->vnum = num_vertices;
    g->adjList = (Node **)malloc((g->vnum) * sizeof(Node *));
    for (int i = 0; i < g->vnum; i++) {
        g->adjList[i] = NULL;
    }
    return g;
}

void addEdge(Graph *g, int src, int dest) {
    Node *newNode1 = createNode(dest);
    newNode1->next = g->adjList[src];
    g->adjList[src] = newNode1;

    Node *newNode2 = createNode(src);
    newNode2->next = g->adjList[dest];
    g->adjList[dest] = newNode2;
}

void createGraphfromlevelorder(Graph* graph,int arr[],int n){
      int queue[n];
      int front=0,rear=0;
      queue[rear++]=arr[0];
      int idx=1;
      while(front<rear){
          int temp=queue[front++];
             
             if(idx<n && arr[idx]!=-1){
                queue[rear++]=arr[idx];
                addEdge(graph,temp,arr[idx]);
             }idx++;

             if(idx<n && arr[idx]!=-1){
                queue[rear++]=arr[idx];
                addEdge(graph,temp,arr[idx]);
             }idx++;
      }
}

//Basically the question is asking for BFS traversal and after every level increment the time stamp
int countSpreadTime(Graph* graph,int src){
     int n=graph->vnum;

     int cur_time=0;

     int queue[n];
     int front=0,rear=0;
     queue[rear++]=src;

     int* spread=(int*)calloc(n,sizeof(int)); //spread array for whether or not already spread

     while(front<rear){
        int levelsize=rear-front;
        for(int i=0;i<levelsize;i++){
            int temp=queue[front++];

            spread[temp]=1;                  //mark as spread so that it would not get added again in the queue

            Node* ptr=graph->adjList[temp];   //ptr for traversing the neighbours;
                while(ptr){
                    int neigh=ptr->data;
                    if(!spread[neigh]){       //Insert only if it is not already spread in the queue
                        queue[rear++]=neigh;
                    }
                    ptr=ptr->next;
                }
        }
        cur_time++;                         //Increment after every level
     }
     free(spread);
     return (cur_time==0)?0:cur_time-1;      /*The spread would be complete beacause of the tree structure
                                               for any other graph we cannot guarantee*/
}

int main(){
    int num_nodes;
    printf("No of nodes in the tree: ");
    scanf("%d",&num_nodes);

    int Tree[num_nodes];

    int max=INT_MIN;  //To find the max_size of the adjacency matrix or adjacency list
    
    printf("The tree nodes:");

    for(int i=0;i<num_nodes;i++){
        scanf("%d",&Tree[i]);
        if(Tree[i]>max) max=Tree[i];
    }

    /*Here vnum is not exactly no of vertices in the graph but for 
    indexing we need to allocate the space for maximum source id
    assuming the userID's are small if not then we can use hashing */

    int vnum=max+1;    

    int source_ID;

    printf("Enter the ID of starting node:");
    scanf("%d",&source_ID);



    Graph* graph=createGraph(vnum);     //Initialize graph
    createGraphfromlevelorder(graph,Tree,num_nodes); 

    int spreadTime=countSpreadTime(graph,source_ID);

    printf("Total unit of time required is: %d\n",spreadTime);

   return 0;
}
