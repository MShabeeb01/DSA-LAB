#include <stdio.h>
#include <stdlib.h>

struct node {
    int size;
    struct node *left, *right;
};

struct node* create(int value) {
    struct node *newnode;
    newnode = (struct node*)malloc(sizeof(struct node));
    newnode->size = value;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

struct node* insert(struct node *root, int value) {
    if (root == NULL) {
        return create(value);
    }
    if (value < root->size) {
        root->left = insert(root->left, value);
    } else if (value > root->size) {
        root->right = insert(root->right, value);
    } else {
        printf("Duplicate file size not allowed.\n");
    }
    return root;
}

void inorder(struct node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d KB ", root->size);
        inorder(root->right);
    }
}

void preorder(struct node *root) {
    if (root != NULL) {
        printf("%d KB ", root->size);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d KB ", root->size);
    }
}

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

struct node* findMin(struct node *root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

struct node* deleteNode(struct node *root, int key) {
    struct node *temp;
    if (root == NULL) {
        return root;
    }
    if (key < root->size) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->size) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        else if (root->left == NULL) {
            temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            temp = root->left;
            free(root);
            return temp;
        }
        temp = findMin(root->right);
        root->size = temp->size;
        root->right = deleteNode(root->right, temp->size);
    }
    return root;
}

int main() {
    struct node *root = NULL;
    int choice, value;

    while (1) {
        printf("\n--- FILE MANAGER USING BST ---\n");
        printf("1. Insert File Size\n");
        printf("2. Delete File Size\n");
        printf("3. Display Traversals\n");
        printf("4. Search File Size\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file size (KB): ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
                printf("Enter file size to delete: ");
                scanf("%d", &value);
                if (search(root, value)) {
                    root = deleteNode(root, value);
                    printf("File size %d KB deleted Successfully.\n", value);
                } else {
                    printf("File size %d KB not found.\n", value);
                }
                break;

            case 3:
                printf("\nInorder Traversal: ");
                inorder(root);
                printf("\nPreorder Traversal: ");
                preorder(root);
                printf("\nPostorder Traversal: ");
                postorder(root);
                printf("\n");
                break;

            case 4:
                printf("Enter file size to search: ");
                scanf("%d", &value);
                if (search(root, value)) {
                    printf("File size %d KB FOUND in BST.\n", value);
                } else {
                    printf("File size %d KB NOT FOUND in BST.\n", value);
                }
                break;

            case 5:
                printf("Exiting File Manager\n");
                return 0;

            default:
                printf("Invalid Choice.\n");
        }
    }

    return 0;
}

// ================================================================================
// 1. LINE-BY-LINE EXPLANATION
// ================================================================================

// #include <stdio.h>
//   -> Includes standard input/output library for printf and scanf.
// -------------------------------------------------------
// #include <stdlib.h>
//   -> Includes dynamic memory allocation library for malloc and free.
// -------------------------------------------------------
// struct node {
//   -> Starts definition of Binary Search Tree (BST) node structure named node.
// -------------------------------------------------------
//     int size;
//       -> Integer field storing file size in KB as the BST key.
// -------------------------------------------------------
//     struct node *left, *right;
//       -> Pointers to left child (smaller sizes) and right child (larger sizes).
// -------------------------------------------------------
// };
//   -> Ends struct node definition.
// -------------------------------------------------------
// struct node* create(int value) {
//   -> Allocates and initializes a new BST node holding file size value.
// -------------------------------------------------------
//     struct node *newnode;
//       -> Declares pointer newnode to hold address of newly allocated node.
// -------------------------------------------------------
//     newnode = (struct node*)malloc(sizeof(struct node));
//       -> Dynamically allocates memory for one struct node on the heap.
// -------------------------------------------------------
//     newnode->size = value;
//       -> Stores file size value into newnode->size.
// -------------------------------------------------------
//     newnode->left = NULL;
//       -> Initializes left child pointer to NULL.
// -------------------------------------------------------
//     newnode->right = NULL;
//       -> Initializes right child pointer to NULL.
// -------------------------------------------------------
//     return newnode;
//       -> Returns pointer to the newly created node.
// -------------------------------------------------------
// }
//   -> Closes create() function.
// -------------------------------------------------------
// struct node* insert(struct node *root, int value) {
//   -> Recursively inserts file size value into BST rooted at root and returns updated root.
// -------------------------------------------------------
//     if (root == NULL) {
//       -> Base case: empty spot reached, create and return new node.
// -------------------------------------------------------
//         return create(value);
//           -> Allocates and returns new node as subtree root.
// -------------------------------------------------------
//     }
//       -> Closes base case if block.
// -------------------------------------------------------
//     if (value < root->size) {
//       -> Checks if value belongs in left subtree (strictly smaller than current node).
// -------------------------------------------------------
//         root->left = insert(root->left, value);
//           -> Recursively inserts into left subtree and updates root->left.
// -------------------------------------------------------
//     } else if (value > root->size) {
//       -> Checks if value belongs in right subtree (strictly greater than current node).
// -------------------------------------------------------
//         root->right = insert(root->right, value);
//           -> Recursively inserts into right subtree and updates root->right.
// -------------------------------------------------------
//     } else {
//       -> Executes when value == root->size (duplicate file size).
// -------------------------------------------------------
//         printf("Duplicate file size not allowed.\n");
//           -> Prints message rejecting duplicate size.
// -------------------------------------------------------
//     }
//       -> Closes value comparison if-else chain.
// -------------------------------------------------------
//     return root;
//       -> Returns current subtree root pointer.
// -------------------------------------------------------
// }
//   -> Closes insert() function.
// -------------------------------------------------------
// void inorder(struct node *root) {
//   -> Performs Left -> Root -> Right traversal (prints sizes in ascending sorted order).
// -------------------------------------------------------
//     if (root != NULL) {
//       -> Proceeds only when current node is not NULL.
// -------------------------------------------------------
//         inorder(root->left);
//           -> Recursively traverses left subtree.
// -------------------------------------------------------
//         printf("%d KB ", root->size);
//           -> Visits and prints current node's file size.
// -------------------------------------------------------
//         inorder(root->right);
//           -> Recursively traverses right subtree.
// -------------------------------------------------------
//     }
//       -> Closes root != NULL check.
// -------------------------------------------------------
// }
//   -> Closes inorder() function.
// -------------------------------------------------------
// void preorder(struct node *root) {
//   -> Performs Root -> Left -> Right traversal.
// -------------------------------------------------------
//     if (root != NULL) {
//       -> Proceeds only when current node is not NULL.
// -------------------------------------------------------
//         printf("%d KB ", root->size);
//           -> Visits and prints current node's file size first.
// -------------------------------------------------------
//         preorder(root->left);
//           -> Recursively traverses left subtree.
// -------------------------------------------------------
//         preorder(root->right);
//           -> Recursively traverses right subtree.
// -------------------------------------------------------
//     }
//       -> Closes root != NULL check.
// -------------------------------------------------------
// }
//   -> Closes preorder() function.
// -------------------------------------------------------
// void postorder(struct node *root) {
//   -> Performs Left -> Right -> Root traversal.
// -------------------------------------------------------
//     if (root != NULL) {
//       -> Proceeds only when current node is not NULL.
// -------------------------------------------------------
//         postorder(root->left);
//           -> Recursively traverses left subtree.
// -------------------------------------------------------
//         postorder(root->right);
//           -> Recursively traverses right subtree.
// -------------------------------------------------------
//         printf("%d KB ", root->size);
//           -> Visits and prints current node's file size last.
// -------------------------------------------------------
//     }
//       -> Closes root != NULL check.
// -------------------------------------------------------
// }
//   -> Closes postorder() function.
// -------------------------------------------------------
// int search(struct node *root, int key) {
//   -> Recursively searches BST for key; returns 1 if found, 0 if not found.
// -------------------------------------------------------
//     if (root == NULL) {
//       -> Reached NULL without finding key -> return 0 (not found).
// -------------------------------------------------------
//         return 0;
//           -> Returns 0 indicating absence.
// -------------------------------------------------------
//     }
//       -> Closes NULL check.
// -------------------------------------------------------
//     if (root->size == key) {
//       -> Match found at current node -> return 1.
// -------------------------------------------------------
//         return 1;
//           -> Returns 1 indicating key exists in BST.
// -------------------------------------------------------
//     }
//       -> Closes match check.
// -------------------------------------------------------
//     if (key < root->size) {
//       -> Key is smaller -> search left subtree.
// -------------------------------------------------------
//         return search(root->left, key);
//           -> Recursively searches left child.
// -------------------------------------------------------
//     }
//       -> Closes key < root->size check.
// -------------------------------------------------------
//     return search(root->right, key);
//       -> Key is greater -> recursively searches right child.
// -------------------------------------------------------
// }
//   -> Closes search() function.
// -------------------------------------------------------
// struct node* findMin(struct node *root) {
//   -> Finds and returns pointer to leftmost (minimum value) node in non-empty subtree root.
// -------------------------------------------------------
//     while (root->left != NULL) {
//       -> Moves down left pointers until smallest element is reached.
// -------------------------------------------------------
//         root = root->left;
//           -> Advances root to its left child.
// -------------------------------------------------------
//     }
//       -> Closes left-descent loop.
// -------------------------------------------------------
//     return root;
//       -> Returns node with minimum size in subtree.
// -------------------------------------------------------
// }
//   -> Closes findMin() function.
// -------------------------------------------------------
// struct node* deleteNode(struct node *root, int key) {
//   -> Recursively deletes node with size == key from BST and returns updated subtree root.
// -------------------------------------------------------
//     struct node *temp;
//       -> Temporary pointer used when replacing node with child or inorder successor.
// -------------------------------------------------------
//     if (root == NULL) {
//       -> Base case: empty subtree, nothing to delete.
// -------------------------------------------------------
//         return root;
//           -> Returns NULL.
// -------------------------------------------------------
//     }
//       -> Closes NULL check.
// -------------------------------------------------------
//     if (key < root->size) {
//       -> Target key is smaller -> delete from left subtree.
// -------------------------------------------------------
//         root->left = deleteNode(root->left, key);
//           -> Updates left child pointer after recursive deletion.
// -------------------------------------------------------
//     } else if (key > root->size) {
//       -> Target key is greater -> delete from right subtree.
// -------------------------------------------------------
//         root->right = deleteNode(root->right, key);
//           -> Updates right child pointer after recursive deletion.
// -------------------------------------------------------
//     } else {
//       -> Found target node (key == root->size); handle 3 structural cases.
// -------------------------------------------------------
//         if (root->left == NULL && root->right == NULL) {
//           -> Case 1: Node has no children (leaf node).
// -------------------------------------------------------
//             free(root);
//               -> Frees leaf node memory.
// -------------------------------------------------------
//             return NULL;
//               -> Returns NULL to parent pointer.
// -------------------------------------------------------
//         }
//           -> Closes no-child case.
// -------------------------------------------------------
//         else if (root->left == NULL) {
//           -> Case 2a: Node has only a right child.
// -------------------------------------------------------
//             temp = root->right;
//               -> Saves right child in temp.
// -------------------------------------------------------
//             free(root);
//               -> Frees current node.
// -------------------------------------------------------
//             return temp;
//               -> Returns right child to replace deleted node.
// -------------------------------------------------------
//         }
//           -> Closes right-child-only case.
// -------------------------------------------------------
//         else if (root->right == NULL) {
//           -> Case 2b: Node has only a left child.
// -------------------------------------------------------
//             temp = root->left;
//               -> Saves left child in temp.
// -------------------------------------------------------
//             free(root);
//               -> Frees current node.
// -------------------------------------------------------
//             return temp;
//               -> Returns left child to replace deleted node.
// -------------------------------------------------------
//         }
//           -> Closes left-child-only case.
// -------------------------------------------------------
//         temp = findMin(root->right);
//           -> Case 3: Node has two children -> find inorder successor (smallest in right subtree).
// -------------------------------------------------------
//         root->size = temp->size;
//           -> Copies inorder successor's size into current node.
// -------------------------------------------------------
//         root->right = deleteNode(root->right, temp->size);
//           -> Recursively deletes duplicate inorder successor node from right subtree.
// -------------------------------------------------------
//     }
//       -> Closes matched-node deletion block.
// -------------------------------------------------------
//     return root;
//       -> Returns updated root of current subtree.
// -------------------------------------------------------
// }
//   -> Closes deleteNode() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where program execution begins.
// -------------------------------------------------------
//     struct node *root = NULL;
//       -> Initializes BST root pointer to NULL (empty tree).
// -------------------------------------------------------
//     int choice, value;
//       -> Declares menu choice variable and file size value variable.
// -------------------------------------------------------
//     while (1) {
//       -> Starts infinite menu loop until user chooses Exit (5).
// -------------------------------------------------------
//         printf("\n--- FILE MANAGER USING BST ---\n");
//           -> Prints application title banner.
// -------------------------------------------------------
//         printf("1. Insert File Size\n");
//           -> Prints option 1.
// -------------------------------------------------------
//         printf("2. Delete File Size\n");
//           -> Prints option 2.
// -------------------------------------------------------
//         printf("3. Display Traversals\n");
//           -> Prints option 3.
// -------------------------------------------------------
//         printf("4. Search File Size\n");
//           -> Prints option 4.
// -------------------------------------------------------
//         printf("5. Exit\n");
//           -> Prints option 5.
// -------------------------------------------------------
//         printf("Enter your choice: ");
//           -> Prompts user for choice.
// -------------------------------------------------------
//         scanf("%d", &choice);
//           -> Reads menu selection into choice.
// -------------------------------------------------------
//         switch (choice) {
//           -> Branches based on choice.
// -------------------------------------------------------
//             case 1:
//               -> Handles choice 1 (Insert File Size).
// -------------------------------------------------------
//                 printf("Enter file size (KB): ");
//                   -> Prompts user for file size in KB.
// -------------------------------------------------------
//                 scanf("%d", &value);
//                   -> Reads value into value.
// -------------------------------------------------------
//                 root = insert(root, value);
//                   -> Inserts value into BST and updates root.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 2:
//               -> Handles choice 2 (Delete File Size).
// -------------------------------------------------------
//                 printf("Enter file size to delete: ");
//                   -> Prompts user for file size to delete.
// -------------------------------------------------------
//                 scanf("%d", &value);
//                   -> Reads target value into value.
// -------------------------------------------------------
//                 if (search(root, value)) {
//                   -> Checks if value exists in BST before printing success message.
// -------------------------------------------------------
//                     root = deleteNode(root, value);
//                       -> Deletes node with size value and updates root.
// -------------------------------------------------------
//                     printf("File size %d KB deleted Successfully.\n", value);
//                       -> Prints deletion confirmation.
// -------------------------------------------------------
//                 } else {
//                   -> Executes when value is not present in BST.
// -------------------------------------------------------
//                     printf("File size %d KB not found.\n", value);
//                       -> Prints not-found message.
// -------------------------------------------------------
//                 }
//                   -> Closes search check block in case 2.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 3:
//               -> Handles choice 3 (Display Traversals).
// -------------------------------------------------------
//                 printf("\nInorder Traversal: ");
//                   -> Prints label for inorder traversal.
// -------------------------------------------------------
//                 inorder(root);
//                   -> Prints nodes in inorder (sorted ascending).
// -------------------------------------------------------
//                 printf("\nPreorder Traversal: ");
//                   -> Prints label for preorder traversal.
// -------------------------------------------------------
//                 preorder(root);
//                   -> Prints nodes in preorder.
// -------------------------------------------------------
//                 printf("\nPostorder Traversal: ");
//                   -> Prints label for postorder traversal.
// -------------------------------------------------------
//                 postorder(root);
//                   -> Prints nodes in postorder.
// -------------------------------------------------------
//                 printf("\n");
//                   -> Prints trailing newline.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 4:
//               -> Handles choice 4 (Search File Size).
// -------------------------------------------------------
//                 printf("Enter file size to search: ");
//                   -> Prompts user for search key.
// -------------------------------------------------------
//                 scanf("%d", &value);
//                   -> Reads search key into value.
// -------------------------------------------------------
//                 if (search(root, value)) {
//                   -> Checks if key exists in BST.
// -------------------------------------------------------
//                     printf("File size %d KB FOUND in BST.\n", value);
//                       -> Prints found message.
// -------------------------------------------------------
//                 } else {
//                   -> Executes when key is not in BST.
// -------------------------------------------------------
//                     printf("File size %d KB NOT FOUND in BST.\n", value);
//                       -> Prints not-found message.
// -------------------------------------------------------
//                 }
//                   -> Closes search result block in case 4.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 5:
//               -> Handles choice 5 (Exit).
// -------------------------------------------------------
//                 printf("Exiting File Manager\n");
//                   -> Prints exit message.
// -------------------------------------------------------
//                 return 0;
//                   -> Terminates main() and exits program with status 0.
// -------------------------------------------------------
//             default:
//               -> Handles any choice outside 1..5.
// -------------------------------------------------------
//                 printf("Invalid Choice.\n");
//                   -> Prints invalid choice warning.
// -------------------------------------------------------
//         }
//           -> Closes switch block.
// -------------------------------------------------------
//     }
//       -> Closes infinite while (1) loop.
// -------------------------------------------------------
//     return 0;
//       -> Returns 0 from main().
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program simulates a file size manager using a Binary Search Tree (BST)
// where each node stores a file size (`int size` in KB) and pointers `left` and
// `right` following the BST invariant (left < root < right, no duplicates):
//
// - create(): Allocates a new BST node via `malloc()` and sets children to `NULL`.
// - insert(): Recursively places `value` left if `< root->size`, right if
//   `> root->size`, or rejects duplicate sizes.
// - inorder() / preorder() / postorder(): Print sizes in LNR (sorted), NLR,
//   and LRN traversal orders.
// - search(): Recursively searches left or right subtree, returning `1` if found
//   and `0` otherwise.
// - findMin(): Follows `left` pointers down to the smallest node in a subtree.
// - deleteNode(): Handles 0 children (free & return `NULL`), 1 child (splice
//   child & free node), and 2 children (copy inorder successor from `findMin(root->right)`
//   and delete that successor).
// - main(): Menu loop (`1: Insert, 2: Delete, 3: Traversals, 4: Search, 5: Exit`).

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Run:
//   Op 1: Choice 1 (Insert) -> 50 KB
//   Op 2: Choice 1 (Insert) -> 30 KB
//   Op 3: Choice 1 (Insert) -> 70 KB
//   Op 4: Choice 1 (Insert) -> 20 KB
//   Op 5: Choice 1 (Insert) -> 40 KB
//   Op 6: Choice 4 (Search) -> 40 KB (Found)
//   Op 7: Choice 2 (Delete) -> 30 KB (Two children: 20 and 40 -> successor 40)
//   Op 8: Choice 3 (Display Traversals)
//   Op 9: Choice 5 (Exit)
//
// --------------------------------------------------------------------------------
// STEP 1: Initial State (Empty BST)
// --------------------------------------------------------------------------------
// Vars: root = NULL | choice = ? | value = ?
//
// BST Box:
//   root -> [ NULL ]
//
// --------------------------------------------------------------------------------
// STEP 2: Choice 1 - Insertions: 50, 30, 70, 20, 40 KB
// --------------------------------------------------------------------------------
// - insert(NULL, 50) -> root = [50 KB]
// - insert(50, 30)   -> 30 < 50 -> root->left = [30 KB]
// - insert(50, 70)   -> 70 > 50 -> root->right = [70 KB]
// - insert(50, 20)   -> 30 < 50, 20 < 30 -> [30]->left = [20 KB]
// - insert(50, 40)   -> 30 < 50, 40 > 30 -> [30]->right = [40 KB]
// Vars: choice = 1 | value = 40 | root = [50 KB]
//
// BST Box:
//               +---------+
//               |  50 KB  |  <-- root
//               +---------+
//                /       \
//         +---------+     +---------+
//         |  30 KB  |     |  70 KB  |
//         +---------+     +---------+
//          /       \
//   +---------+   +---------+
//   |  20 KB  |   |  40 KB  |
//   +---------+   +---------+
//
// --------------------------------------------------------------------------------
// STEP 3: Choice 4 - search(root, 40)
// --------------------------------------------------------------------------------
// - Visit 50 KB: 40 < 50 -> go left to 30 KB.
// - Visit 30 KB: 40 > 30 -> go right to 40 KB.
// - Visit 40 KB: 40 == 40 -> returns 1.
// - Prints: File size 40 KB FOUND in BST.
// Vars: choice = 4 | value = 40 | root = [50 KB]
//
// BST Box (unchanged):
//               +---------+
//               |  50 KB  |
//               +---------+
//                /       \
//         +---------+     +---------+
//         |  30 KB  |     |  70 KB  |
//         +---------+     +---------+
//          /       \
//   +---------+   +---------+
//   |  20 KB  |   |  40 KB  |
//   +---------+   +---------+
//
// --------------------------------------------------------------------------------
// STEP 4: Choice 2 - deleteNode(root, 30) (Node with 2 Children)
// --------------------------------------------------------------------------------
// - search(root, 30) returns 1.
// - At [30 KB]: has both left [20 KB] and right [40 KB].
// - findMin([40 KB]) returns [40 KB] (inorder successor).
// - [30 KB]->size becomes 40; deletes leaf [40 KB] from [30 KB]->right (becomes NULL).
// - Prints: File size 30 KB deleted Successfully.
// Vars: choice = 2 | value = 30 | root = [50 KB]
//
// BST Box:
//               +---------+
//               |  50 KB  |  <-- root
//               +---------+
//                /       \
//         +---------+     +---------+
//         |  40 KB  |     |  70 KB  |
//         +---------+     +---------+
//          /
//   +---------+
//   |  20 KB  |
//   +---------+
//
// --------------------------------------------------------------------------------
// STEP 5: Choice 3 - Display Traversals
// --------------------------------------------------------------------------------
// - Inorder   (L-N-R): 20 KB 40 KB 50 KB 70 KB
// - Preorder  (N-L-R): 50 KB 40 KB 20 KB 70 KB
// - Postorder (L-R-N): 20 KB 40 KB 70 KB 50 KB
// Vars: choice = 3 | root = [50 KB]
//
// --------------------------------------------------------------------------------
// STEP 6: Choice 5 - Exit
// --------------------------------------------------------------------------------
// - Prints: Exiting File Manager
// - Returns 0 from main().
// Vars: choice = 5
//
// Program Status: [ Terminated with exit code 0 ]
