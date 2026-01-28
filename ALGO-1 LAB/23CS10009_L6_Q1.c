/* Name:B.Hari Lakshman Prasad
  Roll no:23CS10009*/

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <math.h>


struct Node {
    char arr[100];
    struct Node* left;
    struct Node* right;
};


// Create a new node
struct Node* newNode(char* alp) {
    struct Node* newnode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newnode->arr,alp);
    newnode->left = newnode->right = NULL;
    return newnode;
}


int arthimetic(struct Node* root){

    if(root==NULL) return 0; // if the tree is empty
    
    if (root->left==NULL && root->right==NULL) return atoi(root->arr);

    int left=arthimetic(root->left);  // the value from left subtree
    int right=arthimetic(root->right); //the value from right subtree
    
    //Now depending upon the operator do the arthimetic operation for the subtree by taking the values
    // left and right

    if (strcmp(root->arr,"+")==0) return left+right;
    else if(strcmp(root->arr,"-")==0) return left-right;
    else if(strcmp(root->arr,"/")==0) return left/right;
    else if(strcmp(root->arr,"*")==0) return left*right;
    else if(strcmp(root->arr,"^")==0) return (int)pow(left,right);

}


int main(){
    struct Node *root = newNode("+");
    root->left = newNode("*");
    root->right = newNode("/");
    root->left->left = newNode("-");
    root->left->right = newNode("5");
    root->right->left = newNode("21");
    root->right->right = newNode("7");
    root->left->left->left = newNode("10");
    root->left->left->right = newNode("5");

    int result=0;
    result=arthimetic(root);
    printf("Value of expression is : %d\n",result);
    return 0;
}