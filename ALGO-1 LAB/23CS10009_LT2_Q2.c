/*Name:B.Hari Lakshman Prasad
\Roll No:23CS10009*/

#include <stdio.h>
#include <stdlib.h>

struct node{
    int val;
    struct node* left;
    struct node* right;
};

typedef struct node Node;

Node* newNode(int val){
    Node* node=(Node*)malloc(sizeof(Node));
    node->val=val;
    node->left=node->right=NULL;
    return node;
}

int dfs(Node* root,int x){ //no of paths from the root having the value x
    if(root==NULL) return 0;
    int l=dfs(root->left,x-root->val);
    int r=dfs(root->right,x-root->val);
    return (root->val==x)+l+r;
}



void count_paths(Node* root,int x,int* paths){   //This uses above function to calculate for every possible node
    if(root==NULL) return;
    *paths+=dfs(root,x);
    count_paths(root->left,x,paths);
    count_paths(root->right,x,paths);
}

int main(){
    int x;
    printf("x: ");
    scanf("%d",&x);

    //Building Tree
    Node *root = newNode(-8);
    root->left = newNode(2);
    root->right = newNode(7);
    root->left->left = newNode(8);
    root->left->right = newNode(4);
    root->right->left = newNode(-1);
    root->right->right = newNode(6);
    root->left->right->left = newNode(2);
    root->right->left->left = newNode(7);
    root->right->left->right = newNode(7);
    root->right->right->right = newNode(1);

    int num_paths=0;
    count_paths(root,x,&num_paths);
    printf("Number of paths =%d\n",num_paths);
}