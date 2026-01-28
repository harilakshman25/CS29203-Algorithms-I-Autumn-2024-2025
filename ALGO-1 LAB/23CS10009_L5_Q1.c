/*Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/

#include <stdio.h>
#include <stdlib.h>


struct node {
    int key;
    int height;
    struct node* right;
    struct node* left;
};

typedef struct node Node;

int max(int a, int b) {
    return (a > b) ? a : b;
}

Node* newnode(int key) {
    Node* temp = (Node*)malloc(sizeof(Node));
    temp->key = key;
    temp->right = NULL;
    temp->left = NULL;
    temp->height =0; 
    return temp;
}

int getHeight(Node* node) {
    if (node == NULL) return -1;  // Height of an empty subtree is -1
    return node->height;
}

Node* getmax(Node* node) {
    if (node->right != NULL) return getmax(node->right);
    else return node;
}

Node* getmin(Node* node) {
    if (node->left != NULL) return getmin(node->left);
    else return node;
}

void printInorder(Node* node) { // LNR
    if (node == NULL) return;
    printInorder(node->left);
    printf("%d ", node->key);
    printInorder(node->right);
}

void printPreorder(Node* node) { // NLR
    if (node == NULL) return;
    printf("%d ", node->key);
    printPreorder(node->left);
    printPreorder(node->right);
}

void printPostorder(Node* node) { // LRN
    if (node == NULL) return;
    printPostorder(node->left);
    printPostorder(node->right);
    printf("%d ", node->key);
}

void printTree(Node* node, int level) {
    if (node == NULL) return;
    printTree(node->left, level + 1);
    printf("%d [%d] ", node->key, level);
    printTree(node->right, level + 1);
}


Node* insert(Node* node, int key) {
    if (node == NULL) 
        return newnode(key);  // Insert a new node

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else {
        printf("The key is already present\n");
        return node;  // Duplicate key not allowed
    }

    // Update the height of the current node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    return node;
}


int temp=0; //Holds the sum in every recursion

void convert_Tree(Node* root){   //Function for modifying the Tree
     if (!root) return ;
     convert_Tree(root->right);
     temp+=root->key;
     root->key=temp;
     convert_Tree(root->left);
}

void printCurrentLevel(Node* root, int level) {
    if (root == NULL) {
        printf("-1 "); // Print -1 for missing nodes
        return;
    }
    if (level == 0) {
        printf("%d ", root->key); // Print the node's key
    } else {
        printCurrentLevel(root->left, level - 1);
        printCurrentLevel(root->right, level - 1);
    }
}

// Function to print level-order traversal
void printLevelOrder(Node* root) {
    int height = getHeight(root);
    for (int i = 0; i <= height; i++) {
        printCurrentLevel(root, i);
    }
}


int main(){
   int n;

   printf("Enter the number of nodes in the Tree:");
   scanf("%d",&n);

   int Tree[n];

   Node* root=NULL;

   printf("Enter the tree nodes: ");
   for(int i=0;i<n;i++){
      scanf("%d",&Tree[i]);
      root=insert(root,Tree[i]);
   }

   printf("Intially: ");
   printTree(root,0);

   printf("\n");
    
   convert_Tree(root); //Modifying the tree

   printf("After Modification: ");
   printTree(root,0);
   printf("\n");
   
   printf("Inorder traversal of the modified tree is: ");
   printInorder(root);
   printf("\n");
   
   printf("The Output of the Modified Tree:");
   printLevelOrder(root);

   return 0;  
}

