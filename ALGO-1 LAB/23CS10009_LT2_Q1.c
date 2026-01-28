/*Name:B.Hari Lakshman Prasad
\Roll No:23CS10009*/

#include <stdio.h>
#include <stdlib.h>

int min(int a,int b){
    return (a>b)?b:a;
}

int max(int a,int b){
    return (a>b)?a:b;
}

struct node{
    int val;
    struct node* left;
    struct node* right;
};

typedef struct node Node;

Node* newnode(int val){
    Node* node=(Node*)malloc(sizeof(Node));
    node->val=val;
    node->left=node->right=NULL;
    return node;
}

Node* createTreefromLevelorder(int* arr,int n){
    if(arr[0]==-1 || n==0) return NULL;

     Node** queue=(Node**)malloc(sizeof(Node*)*n);
     int front=0,rear=0;

     Node* root=newnode(arr[0]);

     queue[rear++]=root;

     int i=1;
     while(i<n){

        Node* current=queue[front++];

        if(i<n && arr[i]!=-1){
            current->left=newnode(arr[i]);
            queue[rear++]=current->left;
        }
        i++;

        if(i<n && arr[i]!=-1){
            current->right=newnode(arr[i]);
            queue[rear++]=current->right;
        }
        i++;
     }
     free(queue);
     return root;
}

int find_min(Node* root){    //find minimum in the BST
    if(root==NULL) return -1;
    while(root->left!=NULL){
        root=root->left;
    }
    return root->val;
}


int find_max(Node* root){   //find maximum in the BST
    if(root==NULL) return -1;
    while(root->right!=NULL){
        root=root->right;
    }
    return root->val;
} 

//Inorder Traversal and finding the boundaries 

void find_ls_sl(Node* root,int val,Node* prev,int* left,int* right){   
      if(root==NULL) return;
      find_ls_sl(root->left,val,prev,left,right);                       //left is used to find left side of x 
                                                                        //right is used to find rigt side of x
      if(root->val>=val){
         if(root->val==val){
            *left=val;
            *right=val;
         }
         else if (root->val>val){
            *right=root->val;
            *left=prev->val;
         }
        return;
      }

      prev=root;

      find_ls_sl(root->right,val,prev,left,right);
}



int** generateBoundsinTree(int* s,int n,Node* root){
    //Allocate space for output
    int **res=(int**)malloc(sizeof(int*)*n);
    for(int k=0;k<n;k++){
       res[k]=(int*)malloc(sizeof(int)*2);
    }
    for(int i=0;i<n;i++){
        if (find_min(root)>s[i]) {
            res[i][0]=-1;
            res[i][1]=find_min(root);
        }
        else if(find_max(root)<s[i]){
            res[i][0]=find_max(root);
            res[i][1]=-1;
        }
        else{
            Node* prev=NULL;
            int min,max;
            find_ls_sl(root,s[i],prev,&min,&max);
            res[i][0]=min;
            res[i][1]=max;
        }
    }
    return res;
}

int main(){
    int num_nodes,m;
    printf("Enter the number of nodes in the tree: ");
    scanf("%d",&num_nodes);


    int Tree[num_nodes];

    printf("Enter the tree nodes [ ]: ");
    for(int i=0;i<num_nodes;i++){
        scanf("%d",&Tree[i]);
    }

    Node* root=createTreefromLevelorder(Tree,num_nodes);
    
    printf("Enter the no of elements in the S: ");
    scanf("%d",&m);

    int S[m];

    printf("Enter the array S[ ]: ");
    for(int j=0;j<m;j++){
        scanf("%d",&S[j]);
    }

    int **result=(int**)malloc(sizeof(int*)*m);
    for(int k=0;k<m;k++){
       result[k]=(int*)malloc(sizeof(int)*2);
    }

    result=generateBoundsinTree(S,m,root); //main function 


    printf("K = ");
   printf("[%d,%d]",result[0][0],result[0][1]);
    for(int i=1;i<m;i++){
        printf(",[%d,%d]",result[i][0],result[i][1]);
    }
    printf("\n");
    return 0;    
}