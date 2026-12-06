#include <stdio.h>
#include <stdlib.h>

int main() {
    int *a, n, i, pos, x, choice;

    printf("Enter Size: ");
    scanf("%d", &n);

    a = (int *)malloc(n * sizeof(int));
    if (a == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    while (1) {
        printf("\n--- Menu ---\n");
        printf("1. Insert element\n");
        printf("2. Delete element\n");
        printf("3. Traverse / Display array\n");
        printf("4. Search element\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter position and Element to insert: ");
                scanf("%d%d", &pos, &x);
                a = (int *)realloc(a, (n + 1) * sizeof(int));
                for (i = n; i >= pos; i--) {
                    a[i] = a[i - 1];
                }
                a[pos - 1] = x;
                n++;
                break;

            case 2:
                printf("Enter position to delete: ");
                scanf("%d", &pos);
                for (i = pos - 1; i < n - 1; i++) {
                    a[i] = a[i + 1];
                }
                n--;
                a = (int *)realloc(a, n * sizeof(int));
                break;

            case 3:
                printf("Array: ");
                for (i = 0; i < n; i++) {
                    printf("%d ", a[i]);
                }
                printf("\n");
                break;

            case 4:
                printf("\nEnter element to Search: ");
                scanf("%d", &x);
                for (i = 0; i < n; i++) {
                    if (a[i] == x) {
                        printf("Found at position: %d\n", i + 1);
                        break;
                    }
                }
                if (i == n) {
                    printf("Not Found\n");
                }
                break;

            case 5:
                free(a);
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

// ================================================================================
// 1. LINE-BY-LINE EXPLANATION
// ================================================================================

// #include <stdio.h>
//   -> Includes standard input/output functions (printf, scanf).
// -------------------------------------------------------
// #include <stdlib.h>
//   -> Includes dynamic memory and exit functions (malloc, realloc, free).
// -------------------------------------------------------
// int main() {
//   -> Starts the main function where program execution begins.
// -------------------------------------------------------
// int *a, n, i, pos, x, choice;
//   -> Declares pointer a (dynamic array), size n, loop index i, position pos, value x, and menu choice.
// -------------------------------------------------------
// printf("Enter Size: ");
//   -> Prompts the user to enter initial array size.
// -------------------------------------------------------
// scanf("%d", &n);
//   -> Reads the initial size and stores it in n.
// -------------------------------------------------------
// a = (int *)malloc(n * sizeof(int));
//   -> Allocates memory on the heap for n integers and casts the pointer to int*.
// -------------------------------------------------------
// if (a == NULL) {
//   -> Checks if memory allocation failed.
// -------------------------------------------------------
//     printf("Memory allocation failed\n");
//       -> Prints an error message if allocation failed.
// -------------------------------------------------------
//     return 1;
//       -> Exits the program with status 1.
// -------------------------------------------------------
// }
//   -> Closes the if block.
// -------------------------------------------------------
// printf("Enter %d elements: ", n);
//   -> Prompts the user to enter n integer values.
// -------------------------------------------------------
// for (i = 0; i < n; i++) {
//   -> Loops i from 0 up to n - 1.
// -------------------------------------------------------
//     scanf("%d", &a[i]);
//       -> Stores each entered integer at index i of array a.
// -------------------------------------------------------
// }
//   -> Closes the input loop.
// -------------------------------------------------------
// while (1) {
//   -> Starts an infinite loop to show the menu repeatedly until exit.
// -------------------------------------------------------
//     printf("\n--- Menu ---\n");
//       -> Prints the menu header.
// -------------------------------------------------------
//     printf("1. Insert element\n");
//       -> Prints option 1.
// -------------------------------------------------------
//     printf("2. Delete element\n");
//       -> Prints option 2.
// -------------------------------------------------------
//     printf("3. Traverse / Display array\n");
//       -> Prints option 3.
// -------------------------------------------------------
//     printf("4. Search element\n");
//       -> Prints option 4.
// -------------------------------------------------------
//     printf("5. Exit\n");
//       -> Prints option 5.
// -------------------------------------------------------
//     printf("Enter your choice: ");
//       -> Prompts the user to enter a menu option.
// -------------------------------------------------------
//     scanf("%d", &choice);
//       -> Reads the chosen option into choice.
// -------------------------------------------------------
//     switch (choice) {
//       -> Selects the matching case based on choice.
// -------------------------------------------------------
//         case 1:
//           -> Starts the insert-element branch.
// -------------------------------------------------------
//             printf("Enter position and Element to insert: ");
//               -> Prompts for the 1-based position and value to insert.
// -------------------------------------------------------
//             scanf("%d%d", &pos, &x);
//               -> Reads position into pos and element value into x.
// -------------------------------------------------------
//             a = (int *)realloc(a, (n + 1) * sizeof(int));
//               -> Resizes the heap array to hold n + 1 integers.
// -------------------------------------------------------
//             for (i = n; i >= pos; i--) {
//               -> Shifts elements right starting from index n down to pos.
// -------------------------------------------------------
//                 a[i] = a[i - 1];
//                   -> Copies the element at index i - 1 one slot right to index i.
// -------------------------------------------------------
//             }
//               -> Closes the right-shift loop.
// -------------------------------------------------------
//             a[pos - 1] = x;
//               -> Places the new value x at 0-based index pos - 1.
// -------------------------------------------------------
//             n++;
//               -> Increases the element count n by 1.
// -------------------------------------------------------
//             break;
//               -> Exits the switch block back to the while loop.
// -------------------------------------------------------
//         case 2:
//           -> Starts the delete-element branch.
// -------------------------------------------------------
//             printf("Enter position to delete: ");
//               -> Prompts for the 1-based position of the element to delete.
// -------------------------------------------------------
//             scanf("%d", &pos);
//               -> Reads the target position into pos.
// -------------------------------------------------------
//             for (i = pos - 1; i < n - 1; i++) {
//               -> Shifts elements left from index pos - 1 up to n - 2.
// -------------------------------------------------------
//                 a[i] = a[i + 1];
//                   -> Overwrites index i with the next element at index i + 1.
// -------------------------------------------------------
//             }
//               -> Closes the left-shift loop.
// -------------------------------------------------------
//             n--;
//               -> Decreases the element count n by 1.
// -------------------------------------------------------
//             a = (int *)realloc(a, n * sizeof(int));
//               -> Shrinks the heap allocation to fit n integers.
// -------------------------------------------------------
//             break;
//               -> Exits the switch block back to the while loop.
// -------------------------------------------------------
//         case 3:
//           -> Starts the traverse/display branch.
// -------------------------------------------------------
//             printf("Array: ");
//               -> Prints the label before displaying elements.
// -------------------------------------------------------
//             for (i = 0; i < n; i++) {
//               -> Loops from index 0 to n - 1.
// -------------------------------------------------------
//                 printf("%d ", a[i]);
//                   -> Prints each element followed by a space.
// -------------------------------------------------------
//             }
//               -> Closes the display loop.
// -------------------------------------------------------
//             printf("\n");
//               -> Moves to a new line after printing all elements.
// -------------------------------------------------------
//             break;
//               -> Exits the switch block back to the while loop.
// -------------------------------------------------------
//         case 4:
//           -> Starts the search-element branch.
// -------------------------------------------------------
//             printf("\nEnter element to Search: ");
//               -> Prompts for the value to search.
// -------------------------------------------------------
//             scanf("%d", &x);
//               -> Reads the target search value into x.
// -------------------------------------------------------
//             for (i = 0; i < n; i++) {
//               -> Scans elements sequentially from index 0 to n - 1.
// -------------------------------------------------------
//                 if (a[i] == x) {
//                   -> Checks if the current element equals x.
// -------------------------------------------------------
//                     printf("Found at position: %d\n", i + 1);
//                       -> Prints the 1-based position i + 1.
// -------------------------------------------------------
//                     break;
//                       -> Stops the search loop after finding the first match.
// -------------------------------------------------------
//                 }
//                   -> Closes the match check block.
// -------------------------------------------------------
//             }
//               -> Closes the search loop.
// -------------------------------------------------------
//             if (i == n) {
//               -> Checks if the loop finished without finding x.
// -------------------------------------------------------
//                 printf("Not Found\n");
//                   -> Prints "Not Found" when x is not in the array.
// -------------------------------------------------------
//             }
//               -> Closes the not-found check block.
// -------------------------------------------------------
//             break;
//               -> Exits the switch block back to the while loop.
// -------------------------------------------------------
//         case 5:
//           -> Starts the exit branch.
// -------------------------------------------------------
//             free(a);
//               -> Releases the dynamically allocated heap memory.
// -------------------------------------------------------
//             return 0;
//               -> Exits main() and ends the program with status 0.
// -------------------------------------------------------
//         default:
//           -> Handles any choice other than 1 through 5.
// -------------------------------------------------------
//             printf("Invalid choice! Try again.\n");
//               -> Prints an invalid choice message.
// -------------------------------------------------------
//     }
//       -> Closes the switch block.
// -------------------------------------------------------
// }
//   -> Closes the while loop.
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program manages a dynamic integer array on the heap using malloc(),
// realloc(), and free() inside a menu-driven while(1) loop:
//
// - Setup: Reads size n, allocates n ints via malloc(), checks NULL, and fills
//   indices 0..(n-1).
// - Choice 1 (Insert): Resizes array to n+1 via realloc(), shifts elements from
//   index n down to pos right by 1, writes x at index pos-1, and increments n.
// - Choice 2 (Delete): Shifts elements from index pos-1 up to n-2 left by 1 to
//   overwrite the target, decrements n, and shrinks memory via realloc().
// - Choice 3 (Traverse): Prints elements a[0] through a[n-1].
// - Choice 4 (Search): Scans indices 0..(n-1) for x; prints position i+1 and
//   breaks on match, or prints "Not Found" if loop ends with i == n.
// - Choice 5 (Exit): Frees heap memory with free(a) and returns 0.

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Run:
//   Initial: n = 3, elements = 10, 20, 30
//   Op 1: Choice 1 (Insert) -> pos = 2, x = 99
//   Op 2: Choice 3 (Traverse)
//   Op 3: Choice 2 (Delete) -> pos = 3
//   Op 4: Choice 4 (Search) -> x = 99
//   Op 5: Choice 5 (Exit)
//
// --------------------------------------------------------------------------------
// STEP 1: Initial Allocation & Input (n = 3, values: 10, 20, 30)
// --------------------------------------------------------------------------------
// Vars: n = 3 | i = 3 | pos = ? | x = ? | choice = ? | a = [heap #1]
//
// Index:     [ 0 ]   [ 1 ]   [ 2 ]
//          +-------+-------+-------+
// Array a: |  10   |  20   |  30   |   (capacity: 3, count n: 3)
//          +-------+-------+-------+
// Pos (1..):   1       2       3
//
// --------------------------------------------------------------------------------
// STEP 2: Choice 1 - Insert x = 99 at pos = 2
// --------------------------------------------------------------------------------
// 2a) realloc to (3 + 1) * sizeof(int)
// Vars: choice = 1 | pos = 2 | x = 99 | n = 3 | a = [heap #2]
//
// Index:     [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//          +-------+-------+-------+-------+
// Array a: |  10   |  20   |  30   | [???] |   (capacity: 4, count n: 3)
//          +-------+-------+-------+-------+
//
// 2b) Shift right loop: for (i = n; i >= pos; i--)  [i = 3 down to 2]
//   - i = 3: a[3] = a[2]  (30 copied to index 3)
//     Vars: i = 3 | pos = 2 | x = 99 | n = 3
//     Index:     [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//              +-------+-------+-------+-------+
//     Array a: |  10   |  20   |  30   |  30   |
//              +-------+-------+-------+-------+
//
//   - i = 2: a[2] = a[1]  (20 copied to index 2)
//     Vars: i = 2 | pos = 2 | x = 99 | n = 3
//     Index:     [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//              +-------+-------+-------+-------+
//     Array a: |  10   |  20   |  20   |  30   |
//              +-------+-------+-------+-------+
//
//   - Next i becomes 1 (1 >= 2 is false -> loop ends).
//
// 2c) Set a[pos - 1] = x  -->  a[1] = 99, then n++  -->  n = 4
// Vars: choice = 1 | pos = 2 | x = 99 | i = 1 | n = 4
//
// Index:     [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//          +-------+-------+-------+-------+
// Array a: |  10   |  99   |  20   |  30   |   (capacity: 4, count n: 4)
//          +-------+-------+-------+-------+
// Pos (1..):   1       2       3       4
//
// --------------------------------------------------------------------------------
// STEP 3: Choice 3 - Traverse / Display Array
// --------------------------------------------------------------------------------
// Loop: for (i = 0; i < 4; i++)
//   - i = 0 -> prints 10
//   - i = 1 -> prints 99
//   - i = 2 -> prints 20
//   - i = 3 -> prints 30
//   - i = 4 -> loop ends (4 < 4 is false)
// Output: Array: 10 99 20 30
// Vars: choice = 3 | n = 4 | i = 4 | pos = 2 | x = 99
//
// Index:     [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//          +-------+-------+-------+-------+
// Array a: |  10   |  99   |  20   |  30   |
//          +-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 4: Choice 2 - Delete Element at pos = 3
// --------------------------------------------------------------------------------
// 4a) Shift left loop: for (i = pos - 1; i < n - 1; i++)  [i starts at 2, while i < 3]
//   - i = 2: a[2] = a[3]  (30 overwrites 20 at index 2)
//     Vars: i = 2 | pos = 3 | n = 4
//     Index:     [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//              +-------+-------+-------+-------+
//     Array a: |  10   |  99   |  30   |  30   |
//              +-------+-------+-------+-------+
//
//   - Next i becomes 3 (3 < 3 is false -> loop ends).
//
// 4b) n-- (n becomes 3) and realloc to 3 * sizeof(int)
// Vars: choice = 2 | pos = 3 | i = 3 | n = 3 | x = 99 | a = [heap #3]
//
// Index:     [ 0 ]   [ 1 ]   [ 2 ]
//          +-------+-------+-------+
// Array a: |  10   |  99   |  30   |   (capacity: 3, count n: 3)
//          +-------+-------+-------+
// Pos (1..):   1       2       3
//
// --------------------------------------------------------------------------------
// STEP 5: Choice 4 - Search for x = 99
// --------------------------------------------------------------------------------
// Loop: for (i = 0; i < 3; i++)
//   - i = 0: a[0] (10) == 99 -> false
//   - i = 1: a[1] (99) == 99 -> true -> prints "Found at position: 2", break!
// Check: if (i == n) -> 1 == 3 is false.
// Vars: choice = 4 | x = 99 | i = 1 | n = 3 | pos = 3
//
// Index:     [ 0 ]   [ 1 ]   [ 2 ]
//          +-------+-------+-------+
// Array a: |  10   | [99]  |  30   |   <-- Found at index 1 (position 2)
//          +-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 6: Choice 5 - Exit
// --------------------------------------------------------------------------------
// Executes free(a) and return 0;
// Vars: choice = 5 | n = 3 | pos = 3 | x = 99 | i = 1 | a = freed
//
// Heap:    [ freed / released back to OS ]
