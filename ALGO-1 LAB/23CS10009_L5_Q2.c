/*Name:B.Hari Lakshman Prasad
Roll no:23CS10009*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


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
    if (node == NULL) return -1;  // Height of an empty subtree is 0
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

Node* search(Node* node, int query) {
    if (node == NULL || node->key == query) return node;
    if (node->key > query) return search(node->left, query);
    else return search(node->right, query);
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


Node* AVL_insert(Node* node, int key) {
    if (node == NULL) 
        return newnode(key);  // Insert a new node

    if (key < node->key)
        node->left = AVL_insert(node->left, key);
    else if (key > node->key)
        node->right = AVL_insert(node->right, key);
    else {
        printf("The key is already present\n");
        return node;  // Duplicate key not allowed
    }

    // Update the height of the current node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    return node;
}

int a=-1,b=-1;

bool isBST(Node* root, Node* prev) {
    if (!root) return true;

    if (!isBST(root->left, prev)) return false;

    if (prev != NULL && root->key <= prev->key) {
        if (a == -1) {
            a = prev->key; // Save first invalid node
        }
        b = root->key; // Save the second invalid node
        return false;
    }
    prev = root;

    return isBST(root->right, prev);
}

void interchangeNodes(Node* node1, Node* node2) {
    int temp = node1->key;
    node1->key = node2->key;
    node2->key = temp;
}

void restore_BST(Node* root) {
    Node* node1 = NULL;
    Node* node2 = NULL;

    if (a != -1 && b != -1) {
        // Use search to find the actual nodes in the tree
        node1 = search(root, a);
        node2 = search(root, b);
        if (node1 && node2) {
            interchangeNodes(node1, node2);
        }
    }
}


int main(){
   int n;

   printf("Enter the number of nodes in the Tree:");
   scanf("%d",&n);

   int Tree[n];

   Node* root=NULL;

   printf("Enter the value of nodes: ");
   for(int i=0;i<n;i++){
      scanf("%d",&Tree[i]);
      root=AVL_insert(root,Tree[i]);
   }
   

   printf("Building the BST is done...\n");
   printf("Inorder traversal of the BST is: ");
   printInorder(root);
   printf("\n");

   printf("Interchanging the values of two nodes...\n");
   printf("Inorder traversal of the modified tree is: ");
   interchangeNodes(root->left,root->right->left); //swapping randomly 
   printInorder(root);
   printf("\n");

   printf("Rebuilding the tree is done...\n");
   printf("Inorder traversal of the modified tree is: ");
   restore_BST(root);
   printInorder(root);
   printf("\n");
   
   return 0;  
}

