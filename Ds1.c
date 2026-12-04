#include <stdio.h>
#include <stdlib.h>
 
struct Node {
    int key;
    struct Node *left, *right;
};
 
struct Node* createNode(int key) {
    struct Node *n = (struct Node *) malloc(sizeof(struct Node));
    n->key = key;
    n->left = n->right = NULL;
    return n;
}
 
// Insert a key into the BST (hierarchical structure: smaller keys go left, larger go right)
struct Node* insert(struct Node *root, int key) {
    if (root == NULL) return createNode(key);
    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    return root; // duplicate keys are ignored
}
 
// Inorder traversal displays all information in sorted (ascending) order
void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}
 
// Quick search: at each node, decide to go left, right, or stop - O(log n) on average
struct Node* search(struct Node *root, int key) {
    if (root == NULL || root->key == key) return root;
    if (key < root->key) return search(root->left, key);
    return search(root->right, key);
}
 
int main() {
    struct Node *root = NULL;
    int choice, key;
 
    do {
        printf("\n----- HIERARCHICAL DATA (BST) MENU -----\n");
        printf("1. Insert Key\n");
        printf("2. Display All (Inorder Traversal)\n");
        printf("3. Search for a Key\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
 
        switch (choice) {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d", &key);
                root = insert(root, key);
                printf("Key inserted.\n");
                break;
            case 2:
                if (root == NULL) printf("No data available.\n");
                else { printf("Data in sorted order: "); inorder(root); printf("\n"); }
                break;
            case 3:
                printf("Enter key to search: ");
                scanf("%d", &key);
                if (search(root, key) != NULL)
                    printf("Key %d found.\n", key);
                else
                    printf("Key %d not found.\n", key);
                break;
            case 4: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
 
    return 0;
}
