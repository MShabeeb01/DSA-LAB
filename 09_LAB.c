// Includes standard input/output library for printf and scanf.
#include <stdio.h>
// Includes dynamic memory allocation library for malloc and free.
#include <stdlib.h>

// Defines a Binary Search Tree (BST) node storing file size in KB and child pointers.
struct node {
    // Stores file size in KB used as the BST ordering key.
    int size;
    // Pointers to left child (smaller file sizes) and right child (larger file sizes).
    struct node *left, *right;
};

// Allocates and initializes a new BST node with the given file size value.
struct node* create(int value) {
    struct node *newnode;
    newnode = (struct node*)malloc(sizeof(struct node));
    newnode->size = value;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

// Recursively inserts a unique file size into the BST and returns the updated root.
struct node* insert(struct node *root, int value) {
    // Base case: insert new node when an empty spot is reached.
    if (root == NULL) {
        return create(value);
    }
    // Route smaller sizes left, larger sizes right, and reject duplicates.
    if (value < root->size) {
        root->left = insert(root->left, value);
    } else if (value > root->size) {
        root->right = insert(root->right, value);
    } else {
        printf("Duplicate file size not allowed.\n");
    }
    return root;
}

// Traverses the BST in Left -> Root -> Right order (prints sizes in ascending order).
void inorder(struct node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d KB ", root->size);
        inorder(root->right);
    }
}

// Traverses the BST in Root -> Left -> Right order.
void preorder(struct node *root) {
    if (root != NULL) {
        printf("%d KB ", root->size);
        preorder(root->left);
        preorder(root->right);
    }
}

// Traverses the BST in Left -> Right -> Root order.
void postorder(struct node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d KB ", root->size);
    }
}

// Recursively searches for key in the BST; returns 1 if found, 0 otherwise.
int search(struct node *root, int key) {
    if (root == NULL) {
        return 0;
    }
    if (root->size == key) {
        return 1;
    }
    if (key < root->size) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

// Runs the interactive menu for inserting, traversing, and searching file sizes.
int main() {
    struct node *root = NULL;
    int choice, value;

    while (1) {
        printf("\n--- FILE MANAGER USING BST ---\n");
        printf("1. Insert File Size\n");
        printf("2. Display Traversals\n");
        printf("3. Search File Size\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            // Option 1: Insert a new file size into the BST.
            case 1:
                printf("Enter file size (KB): ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            // Option 2: Display inorder, preorder, and postorder traversals.
            case 2:
                printf("\nInorder Traversal: ");
                inorder(root);
                printf("\nPreorder Traversal: ");
                preorder(root);
                printf("\nPostorder Traversal: ");
                postorder(root);
                printf("\n");
                break;

            // Option 3: Search for a file size and report whether it exists.
            case 3:
                printf("Enter file size to search: ");
                scanf("%d", &value);
                if (search(root, value)) {
                    printf("File size %d KB FOUND in BST.\n", value);
                } else {
                    printf("File size %d KB NOT FOUND in BST.\n", value);
                }
                break;

            // Option 4: Exit the program cleanly.
            case 4:
                printf("Exiting File Manager\n");
                return 0;

            default:
                printf("Invalid Choice.\n");
        }
    }

    return 0;
}
