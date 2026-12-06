#include <stdio.h>
#define MAX 100

struct Student {
    char name[50];
    char usn[20];
    int sem;
};

struct Student stack[MAX];
int top = -1;

void push() {
    if (top == MAX - 1) {
        printf("\nStack Overflow! Cannot add more records.\n");
        return;
    }
    top++;
    printf("\nEnter Name: ");
    scanf(" %[^\n]", stack[top].name);
    printf("Enter USN: ");
    scanf(" %s", stack[top].usn);
    printf("Enter Semester: ");
    scanf(" %d", &stack[top].sem);
    printf("Record added successfully.\n");
}

void pop() {
    if (top == -1) {
        printf("\nStack Underflow! Nothing to undo.\n");
        return;
    }
    printf("\nUndo operation performed. Removed details:\n");
    printf("Name: %s | USN: %s | Sem: %d\n", stack[top].name, stack[top].usn, stack[top].sem);
    top--;
}

void display() {
    if (top == -1) {
        printf("\nStack is empty!\n");
        return;
    }
    printf("\n--- Student Details in Stack ---\n");
    for (int i = top; i >= 0; i--) {
        printf("Name: %s | USN: %s | Sem: %d\n", stack[i].name, stack[i].usn, stack[i].sem);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n1. Add Student (Push)");
        printf("\n2. Undo (Pop)");
        printf("\n3. Display Stack");
        printf("\n4. Exit");
        printf("\nEnter choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push();
                break;
            case 2:
                pop();
                break;
            case 3:
                display();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

// ================================================================================
// 1. LINE-BY-LINE EXPLANATION
// ================================================================================

// #include <stdio.h>
//   -> Includes standard input/output library for printf and scanf.
// -------------------------------------------------------
// #define MAX 100
//   -> Defines macro constant MAX as 100 for maximum capacity of the stack.
// -------------------------------------------------------
// struct Student {
//   -> Starts definition of a user-defined structure type named Student.
// -------------------------------------------------------
//     char name[50];
//       -> Character array member storing student name (up to 49 chars + '\0').
// -------------------------------------------------------
//     char usn[20];
//       -> Character array member storing University Seat Number (up to 19 chars + '\0').
// -------------------------------------------------------
//     int sem;
//       -> Integer member storing current semester number.
// -------------------------------------------------------
// };
//   -> Ends struct Student definition.
// -------------------------------------------------------
// struct Student stack[MAX];
//   -> Declares global array stack of MAX (100) Student structures.
// -------------------------------------------------------
// int top = -1;
//   -> Declares global stack pointer/index top initialized to -1 (meaning stack is empty).
// -------------------------------------------------------
// void push() {
//   -> Starts push() function to add a new Student record onto the top of the stack.
// -------------------------------------------------------
//     if (top == MAX - 1) {
//       -> Checks if stack has reached its maximum capacity (index 99).
// -------------------------------------------------------
//         printf("\nStack Overflow! Cannot add more records.\n");
//           -> Prints overflow warning when stack is full.
// -------------------------------------------------------
//         return;
//           -> Exits push() early without modifying top or stack elements.
// -------------------------------------------------------
//     }
//       -> Closes overflow check block.
// -------------------------------------------------------
//     top++;
//       -> Increments top by 1 to point to the next available slot.
// -------------------------------------------------------
//     printf("\nEnter Name: ");
//       -> Prompts user to enter student's name.
// -------------------------------------------------------
//     scanf(" %[^\n]", stack[top].name);
//       -> Reads full line name (including spaces, skipping leading whitespace) into stack[top].name.
// -------------------------------------------------------
//     printf("Enter USN: ");
//       -> Prompts user to enter student's USN.
// -------------------------------------------------------
//     scanf(" %s", stack[top].usn);
//       -> Reads single-token USN string into stack[top].usn.
// -------------------------------------------------------
//     printf("Enter Semester: ");
//       -> Prompts user to enter semester integer.
// -------------------------------------------------------
//     scanf(" %d", &stack[top].sem);
//       -> Reads integer semester into address of stack[top].sem.
// -------------------------------------------------------
//     printf("Record added successfully.\n");
//       -> Confirms that the student record was pushed onto the stack.
// -------------------------------------------------------
// }
//   -> Closes push() function.
// -------------------------------------------------------
// void pop() {
//   -> Starts pop() function to remove and display the top Student record (Undo).
// -------------------------------------------------------
//     if (top == -1) {
//       -> Checks if stack is empty before attempting to pop.
// -------------------------------------------------------
//         printf("\nStack Underflow! Nothing to undo.\n");
//           -> Prints underflow message when no records exist.
// -------------------------------------------------------
//         return;
//           -> Exits pop() early without decrementing top.
// -------------------------------------------------------
//     }
//       -> Closes underflow check block.
// -------------------------------------------------------
//     printf("\nUndo operation performed. Removed details:\n");
//       -> Prints header before showing details of the popped record.
// -------------------------------------------------------
//     printf("Name: %s | USN: %s | Sem: %d\n", stack[top].name, stack[top].usn, stack[top].sem);
//       -> Displays name, USN, and semester of the record currently at stack[top].
// -------------------------------------------------------
//     top--;
//       -> Decrements top by 1 to logically remove the top record from the stack.
// -------------------------------------------------------
// }
//   -> Closes pop() function.
// -------------------------------------------------------
// void display() {
//   -> Starts display() function to print all active Student records from top to bottom.
// -------------------------------------------------------
//     if (top == -1) {
//       -> Checks if stack is empty.
// -------------------------------------------------------
//         printf("\nStack is empty!\n");
//           -> Prints message when there are no student records to display.
// -------------------------------------------------------
//         return;
//           -> Exits display() early.
// -------------------------------------------------------
//     }
//       -> Closes empty check block.
// -------------------------------------------------------
//     printf("\n--- Student Details in Stack ---\n");
//       -> Prints section header for stack contents.
// -------------------------------------------------------
//     for (int i = top; i >= 0; i--) {
//       -> Loops index i from top down to 0 (LIFO display order).
// -------------------------------------------------------
//         printf("Name: %s | USN: %s | Sem: %d\n", stack[i].name, stack[i].usn, stack[i].sem);
//           -> Prints student record at index i.
// -------------------------------------------------------
//     }
//       -> Closes display loop.
// -------------------------------------------------------
// }
//   -> Closes display() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where program execution begins.
// -------------------------------------------------------
//     int choice;
//       -> Declares integer variable choice for menu selection.
// -------------------------------------------------------
//     while (1) {
//       -> Starts infinite menu loop until user chooses Exit (4).
// -------------------------------------------------------
//         printf("\n1. Add Student (Push)");
//           -> Prints menu option 1.
// -------------------------------------------------------
//         printf("\n2. Undo (Pop)");
//           -> Prints menu option 2.
// -------------------------------------------------------
//         printf("\n3. Display Stack");
//           -> Prints menu option 3.
// -------------------------------------------------------
//         printf("\n4. Exit");
//           -> Prints menu option 4.
// -------------------------------------------------------
//         printf("\nEnter choice (1-4): ");
//           -> Prompts user to enter a choice between 1 and 4.
// -------------------------------------------------------
//         scanf("%d", &choice);
//           -> Reads user's choice into choice.
// -------------------------------------------------------
//         switch (choice) {
//           -> Dispatches execution based on value of choice.
// -------------------------------------------------------
//             case 1:
//               -> Handles choice 1.
// -------------------------------------------------------
//                 push();
//                   -> Calls push() to add a student record.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 2:
//               -> Handles choice 2.
// -------------------------------------------------------
//                 pop();
//                   -> Calls pop() to undo/remove top student record.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 3:
//               -> Handles choice 3.
// -------------------------------------------------------
//                 display();
//                   -> Calls display() to print all records in stack.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 4:
//               -> Handles choice 4.
// -------------------------------------------------------
//                 return 0;
//                   -> Exits main() and terminates program with status 0.
// -------------------------------------------------------
//             default:
//               -> Handles any input other than 1..4.
// -------------------------------------------------------
//                 printf("Invalid choice!\n");
//                   -> Prints invalid choice error message.
// -------------------------------------------------------
//         }
//           -> Closes switch block.
// -------------------------------------------------------
//     }
//       -> Closes while (1) loop.
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program implements a LIFO (Last-In, First-Out) stack of Student records
// (name, usn, sem) using a fixed-size global array `stack[MAX]` (MAX = 100) and
// index `top` (initially -1):
//
// - push(): Checks overflow (top == MAX - 1), increments top, and reads name,
//   usn, and sem into stack[top].
// - pop(): Checks underflow (top == -1), prints the record at stack[top], and
//   decrements top to undo the latest entry.
// - display(): Checks if empty (top == -1), then iterates i from top down to 0
//   to print every stored student record.
// - main(): Runs an infinite menu loop (1: Push, 2: Pop, 3: Display, 4: Exit)
//   using a switch statement.

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Run:
//   Op 1: Choice 1 (Push)    -> Name: "Aisha", USN: "1CS24AI001", Sem: 3
//   Op 2: Choice 1 (Push)    -> Name: "Rohan", USN: "1CS24AI002", Sem: 3
//   Op 3: Choice 3 (Display)
//   Op 4: Choice 2 (Pop)
//   Op 5: Choice 3 (Display)
//   Op 6: Choice 4 (Exit)
//
// --------------------------------------------------------------------------------
// STEP 1: Initial State (Before Menu Operations)
// --------------------------------------------------------------------------------
// Vars: top = -1 | MAX = 100 | choice = ?
//
// Stack (top = -1, empty):
// Index:  [ 0 ]     [ 1 ]     [ 2 ]
//       +---------+---------+---------+
// stack:|  EMPTY  |  EMPTY  |  EMPTY  |   (top = -1)
//       +---------+---------+---------+
//
// --------------------------------------------------------------------------------
// STEP 2: Choice 1 - push() #1 ("Aisha", "1CS24AI001", Sem 3)
// --------------------------------------------------------------------------------
// - Overflow check: top (-1) == 99 -> false.
// - top++ -> top becomes 0.
// - Inputs stored at stack[0]: name="Aisha", usn="1CS24AI001", sem=3.
// Vars: choice = 1 | top = 0
//
// Index:  [ 0 ]                [ 1 ]     [ 2 ]
//       +--------------------+---------+---------+
// stack:| Aisha|1CS24AI001|3 |  EMPTY  |  EMPTY  |   <-- TOP (index 0)
//       +--------------------+---------+---------+
//
// --------------------------------------------------------------------------------
// STEP 3: Choice 1 - push() #2 ("Rohan", "1CS24AI002", Sem 3)
// --------------------------------------------------------------------------------
// - Overflow check: top (0) == 99 -> false.
// - top++ -> top becomes 1.
// - Inputs stored at stack[1]: name="Rohan", usn="1CS24AI002", sem=3.
// Vars: choice = 1 | top = 1
//
// Index:  [ 0 ]                [ 1 ]                [ 2 ]
//       +--------------------+--------------------+---------+
// stack:| Aisha|1CS24AI001|3 | Rohan|1CS24AI002|3 |  EMPTY  |   <-- TOP (index 1)
//       +--------------------+--------------------+---------+
//
// --------------------------------------------------------------------------------
// STEP 4: Choice 3 - display() (Loop: i from top=1 down to 0)
// --------------------------------------------------------------------------------
// - Empty check: top (1) == -1 -> false.
// - i = 1: prints Name: Rohan | USN: 1CS24AI002 | Sem: 3
// - i = 0: prints Name: Aisha | USN: 1CS24AI001 | Sem: 3
// - Loop ends when i becomes -1.
// Vars: choice = 3 | top = 1 | i = -1
//
// Index:  [ 0 ]                [ 1 ]                [ 2 ]
//       +--------------------+--------------------+---------+
// stack:| Aisha|1CS24AI001|3 | Rohan|1CS24AI002|3 |  EMPTY  |   <-- TOP (index 1)
//       +--------------------+--------------------+---------+
//
// --------------------------------------------------------------------------------
// STEP 5: Choice 2 - pop() (Undo Latest Entry)
// --------------------------------------------------------------------------------
// - Underflow check: top (1) == -1 -> false.
// - Prints removed record at stack[1]: Name: Rohan | USN: 1CS24AI002 | Sem: 3
// - top-- -> top becomes 0 (stack[1] is now inactive/popped).
// Vars: choice = 2 | top = 0
//
// Index:  [ 0 ]                [ 1: popped ]        [ 2 ]
//       +--------------------+--------------------+---------+
// stack:| Aisha|1CS24AI001|3 | (Rohan|...|3)    |  EMPTY  |   <-- TOP (index 0)
//       +--------------------+--------------------+---------+
//
// --------------------------------------------------------------------------------
// STEP 6: Choice 3 - display() (Loop: i from top=0 down to 0)
// --------------------------------------------------------------------------------
// - Empty check: top (0) == -1 -> false.
// - i = 0: prints Name: Aisha | USN: 1CS24AI001 | Sem: 3
// - Loop ends when i becomes -1.
// Vars: choice = 3 | top = 0 | i = -1
//
// Index:  [ 0 ]                [ 1 ]     [ 2 ]
//       +--------------------+---------+---------+
// stack:| Aisha|1CS24AI001|3 |  EMPTY  |  EMPTY  |   <-- TOP (index 0)
//       +--------------------+---------+---------+
//
// --------------------------------------------------------------------------------
// STEP 7: Choice 4 - Exit
// --------------------------------------------------------------------------------
// - Executes return 0; in main() and terminates program cleanly.
// Vars: choice = 4 | top = 0
//
// Program Status: [ Terminated with exit code 0 ]
