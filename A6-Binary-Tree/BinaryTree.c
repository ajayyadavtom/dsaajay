#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *root = NULL;
struct Node *queue[100];
int front = 0, rear = 0;

// Insert one value into the tree in level order (fills left to right, level by level)
void insert(int val) {
    struct Node *newNode = (struct Node *) malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->left = newNode->right = NULL;

    if (root == NULL) {
        root = newNode;
        queue[rear++] = root;
        return;
    }
    struct Node *temp = queue[front];
    if (temp->left == NULL) {
        temp->left = newNode;
    } else if (temp->right == NULL) {
        temp->right = newNode;
        front++;
    }
    queue[rear++] = newNode;
}


// Create the binary tree by reading n elements in level order
void createTree() {
    int n, val;
    root = NULL;
    front = rear = 0;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter %d elements (level order):\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        insert(val);
    }
    printf("Binary tree created.\n");
}

void preorder(struct Node *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void postorder(struct Node *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

int main() {
    int choice;

    do {
        printf("\n----- BINARY TREE MENU -----\n");
        printf("1. Create Binary Tree\n");
        printf("2. Display Preorder Traversal\n");
        printf("3. Display Inorder Traversal\n");
        printf("4. Display Postorder Traversal\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createTree(); break;
            case 2:
                if (root == NULL) printf("Tree is empty.\n");
                else { printf("Preorder: "); preorder(root); printf("\n"); }
                break;
            case 3:
                if (root == NULL) printf("Tree is empty.\n");

                else { printf("Inorder: "); inorder(root); printf("\n"); }
                break;
            case 4:
                if (root == NULL) printf("Tree is empty.\n");
                else { printf("Postorder: "); postorder(root); printf("\n"); }
                break;
            case 5: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
