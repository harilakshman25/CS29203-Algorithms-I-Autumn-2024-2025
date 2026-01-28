/* Name:B.Hari Lakshman Prasad
  Roll no:23CS10009*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};


// Create a new node
struct Node* newNode(int val) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data=val;
    newNode->left = newNode->right = NULL;
    return newNode;
}



void preOrder(struct Node* head){
    if(head!=NULL){
    printf("%d ",head->data);
    preOrder(head->left);
    preOrder(head->right);
    }
}

void inOrder(struct Node* head){
    if(head!=NULL){
        inOrder(head->left);
        printf("%d ",head->data);
        inOrder(head->right);
  }
}

void postOrder(struct Node* head){
    if(head!=NULL){
        postOrder(head->left);
        postOrder(head->right);
        printf("%d ",head->data);
    }
}

int max(int a, int b){
    return (a>b)?a:b;
}

int getHeight(struct Node* head){
    if(head==NULL) return -1;
    int left=getHeight(head->left);
    int right=getHeight(head->right);
    return max(left,right)+1;
}

struct Node* buildTree(int *pre,int *L,int *i,int num){
      if(*i>=num) return NULL;
      struct Node* root=(struct Node*)malloc(sizeof(struct Node));
      root->data=pre[*i];
      if(*i<num){
       if(L[(*i)]==1){(*i)++; return root;} //if node is a leaf node
      }
      (*i)++;
      root->left=buildTree(pre,L,i,num);   //else call build recursively
      root->right=buildTree(pre,L,i,num);
      return root;
}

int main(){
    int num_nodes;
    printf("Enter the no of nodes: ");
    scanf("%d",&num_nodes);
    int pre[num_nodes],L[num_nodes];
    printf("pre= ");
    for(int i=0;i<num_nodes;i++){
        scanf("%d",&pre[i]);
    }
    printf("L= ");
    for(int i=0;i<num_nodes;i++){
        scanf("%d",&L[i]);
    }
    printf("\n");
    int i=0;
    struct Node* node=buildTree(pre,L,&i,num_nodes);
    printf("The reconstructed tree's traversals are as follows:\n");

    printf("Inorder: ");
    inOrder(node);
    printf("\n");

    printf("Preorder: ");
    preOrder(node);
    printf("\n");

    printf("Postorder: ");
    postOrder(node);
    printf("\n");

    printf("\n");
    return 0;
}