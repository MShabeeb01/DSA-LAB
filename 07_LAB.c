#include <stdio.h>
#include <stdlib.h>

struct node {
    char usn[20], name[30], dept[20], phno[15];
    float m1, m2, m3;
    struct node *prev, *next;
};

struct node *head = NULL;

struct node* create() {
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    printf("Enter USN: ");
    scanf("%s", newnode->usn);
    printf("Enter Name: ");
    scanf("%s", newnode->name);
    printf("Enter Department: ");
    scanf("%s", newnode->dept);
    printf("Enter Phone Number: ");
    scanf("%s", newnode->phno);
    printf("Enter 3 Subject Marks: ");
    scanf("%f %f %f", &newnode->m1, &newnode->m2, &newnode->m3);
    newnode->prev = NULL;
    newnode->next = NULL;
    return newnode;
}

void insert_end() {
    struct node *newnode = create();
    struct node *temp;
    if (head == NULL) {
        head = newnode;
    } else {
        temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newnode;
        newnode->prev = temp;
    }
}

void insert_front() {
    struct node *newnode = create();
    if (head != NULL) {
        newnode->next = head;
        head->prev = newnode;
    }
    head = newnode;
}

void delete_front() {
    struct node *temp;
    if (head == NULL) {
        printf("DLL is Empty\n");
        return;
    }
    temp = head;
    head = head->next;
    if (head != NULL) {
        head->prev = NULL;
    }
    free(temp);
    printf("Node Deleted from Front\n");
}

void delete_end() {
    struct node *temp;
    if (head == NULL) {
        printf("DLL is Empty\n");
        return;
    }
    temp = head;
    if (temp->next == NULL) {
        head = NULL;
    } else {
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->prev->next = NULL;
    }
    free(temp);
    printf("Node Deleted from End\n");
}

void display() {
    struct node *temp;
    int count = 0;
    if (head == NULL) {
        printf("DLL is Empty\n");
        return;
    }
    temp = head;
    printf("\nStudent Details:\n");
    while (temp != NULL) {
        printf("\nUSN : %s", temp->usn);
        printf("\nName : %s", temp->name);
        printf("\nDepartment : %s", temp->dept);
        printf("\nPhno : %s", temp->phno);
        printf("\nMarks : %.2f %.2f %.2f", temp->m1, temp->m2, temp->m3);
        printf("\n");
        count++;
        temp = temp->next;
    }
    printf("\nTotal Number of Students = %d\n", count);
}

void marks() {
    struct node *temp = head;
    float total, avg;
    if (head == NULL) {
        printf("DLL is Empty\n");
        return;
    }
    while (temp != NULL) {
        total = temp->m1 + temp->m2 + temp->m3;
        avg = total / 3;
        printf("\nUSN : %s", temp->usn);
        printf("\nTotal Marks = %.2f", total);
        printf("\nAverage Marks = %.2f\n", avg);
        temp = temp->next;
    }
}

int main() {
    int ch, n, i;

    while (1) {
        printf("\n--- DOUBLY LINKED LIST ---");
        printf("\n1. Create DLL");
        printf("\n2. Display and Count");
        printf("\n3. Insert at End");
        printf("\n4. Delete at End");
        printf("\n5. Insert at Front");
        printf("\n6. Delete at Front");
        printf("\n7. Total and Average Marks");
        printf("\n8. Exit");
        printf("\nEnter your choice : ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter Number of Students: ");
                scanf("%d", &n);
                for (i = 0; i < n; i++) {
                    insert_end();
                }
                break;
            case 2:
                display();
                break;
            case 3:
                insert_end();
                break;
            case 4:
                delete_end();
                break;
            case 5:
                insert_front();
                break;
            case 6:
                delete_front();
                break;
            case 7:
                marks();
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice!\n");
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
//   -> Includes dynamic memory allocation (malloc, free) and exit() functions.
// -------------------------------------------------------
// struct node {
//   -> Defines a doubly linked list node structure named node.
// -------------------------------------------------------
//     char usn[20], name[30], dept[20], phno[15];
//       -> Stores student USN, name, department, and phone number as strings.
// -------------------------------------------------------
//     float m1, m2, m3;
//       -> Stores three subject marks as floating-point numbers.
// -------------------------------------------------------
//     struct node *prev, *next;
//       -> Pointers to previous node (prev) and next node (next) in the doubly linked list.
// -------------------------------------------------------
// };
//   -> Ends struct node definition.
// -------------------------------------------------------
// struct node *head = NULL;
//   -> Declares global head pointer initialized to NULL (list starts empty).
// -------------------------------------------------------
// struct node* create() {
//   -> Allocates and populates a new student node on the heap, returning its pointer.
// -------------------------------------------------------
//     struct node *newnode = (struct node*)malloc(sizeof(struct node));
//       -> Dynamically allocates memory for one struct node on the heap.
// -------------------------------------------------------
//     printf("Enter USN: ");
//       -> Prompts user for USN.
// -------------------------------------------------------
//     scanf("%s", newnode->usn);
//       -> Reads single-word USN into newnode->usn.
// -------------------------------------------------------
//     printf("Enter Name: ");
//       -> Prompts user for student name.
// -------------------------------------------------------
//     scanf("%s", newnode->name);
//       -> Reads single-word name into newnode->name.
// -------------------------------------------------------
//     printf("Enter Department: ");
//       -> Prompts user for department.
// -------------------------------------------------------
//     scanf("%s", newnode->dept);
//       -> Reads single-word department into newnode->dept.
// -------------------------------------------------------
//     printf("Enter Phone Number: ");
//       -> Prompts user for phone number.
// -------------------------------------------------------
//     scanf("%s", newnode->phno);
//       -> Reads phone number string into newnode->phno.
// -------------------------------------------------------
//     printf("Enter 3 Subject Marks: ");
//       -> Prompts user to enter three subject marks.
// -------------------------------------------------------
//     scanf("%f %f %f", &newnode->m1, &newnode->m2, &newnode->m3);
//       -> Reads three float marks into m1, m2, and m3 of newnode.
// -------------------------------------------------------
//     newnode->prev = NULL;
//       -> Initializes previous link of new node to NULL.
// -------------------------------------------------------
//     newnode->next = NULL;
//       -> Initializes next link of new node to NULL.
// -------------------------------------------------------
//     return newnode;
//       -> Returns pointer to the newly created node.
// -------------------------------------------------------
// }
//   -> Closes create() function.
// -------------------------------------------------------
// void insert_end() {
//   -> Creates a new student node and appends it at the end of the DLL.
// -------------------------------------------------------
//     struct node *newnode = create();
//       -> Creates new node with user input.
// -------------------------------------------------------
//     struct node *temp;
//       -> Declares traversal pointer temp.
// -------------------------------------------------------
//     if (head == NULL) {
//       -> Checks if list is currently empty.
// -------------------------------------------------------
//         head = newnode;
//           -> Sets newnode as head when list was empty.
// -------------------------------------------------------
//     } else {
//       -> Executes when list already has at least one node.
// -------------------------------------------------------
//         temp = head;
//           -> Starts traversal at head.
// -------------------------------------------------------
//         while (temp->next != NULL) {
//           -> Moves temp forward until reaching the last node (temp->next == NULL).
// -------------------------------------------------------
//             temp = temp->next;
//               -> Advances temp to next node.
// -------------------------------------------------------
//         }
//           -> Closes end-traversal while loop.
// -------------------------------------------------------
//         temp->next = newnode;
//           -> Links current last node's next pointer to newnode.
// -------------------------------------------------------
//         newnode->prev = temp;
//           -> Links newnode's prev pointer back to previous last node temp.
// -------------------------------------------------------
//     }
//       -> Closes if-else block in insert_end().
// -------------------------------------------------------
// }
//   -> Closes insert_end() function.
// -------------------------------------------------------
// void insert_front() {
//   -> Creates a new student node and inserts it at the beginning (head) of the DLL.
// -------------------------------------------------------
//     struct node *newnode = create();
//       -> Creates new node with user input.
// -------------------------------------------------------
//     if (head != NULL) {
//       -> Checks if list is non-empty so links between newnode and old head can be wired.
// -------------------------------------------------------
//         newnode->next = head;
//           -> Points newnode's next to current head.
// -------------------------------------------------------
//         head->prev = newnode;
//           -> Points current head's prev back to newnode.
// -------------------------------------------------------
//     }
//       -> Closes non-empty check block.
// -------------------------------------------------------
//     head = newnode;
//       -> Updates head to point to newnode (new first node).
// -------------------------------------------------------
// }
//   -> Closes insert_front() function.
// -------------------------------------------------------
// void delete_front() {
//   -> Deletes the first node (head) of the DLL and frees its memory.
// -------------------------------------------------------
//     struct node *temp;
//       -> Declares pointer temp to hold node being deleted.
// -------------------------------------------------------
//     if (head == NULL) {
//       -> Checks if list is empty.
// -------------------------------------------------------
//         printf("DLL is Empty\n");
//           -> Prints empty message when nothing can be deleted.
// -------------------------------------------------------
//         return;
//           -> Exits delete_front() early.
// -------------------------------------------------------
//     }
//       -> Closes empty list check block.
// -------------------------------------------------------
//     temp = head;
//       -> Saves current head in temp before advancing head.
// -------------------------------------------------------
//     head = head->next;
//       -> Moves head forward to second node (or NULL if single node).
// -------------------------------------------------------
//     if (head != NULL) {
//       -> Checks if a new head node exists.
// -------------------------------------------------------
//         head->prev = NULL;
//           -> Detaches backward pointer of new head since it is now first node.
// -------------------------------------------------------
//     }
//       -> Closes head != NULL check block.
// -------------------------------------------------------
//     free(temp);
//       -> Frees memory of removed first node.
// -------------------------------------------------------
//     printf("Node Deleted from Front\n");
//       -> Prints confirmation message.
// -------------------------------------------------------
// }
//   -> Closes delete_front() function.
// -------------------------------------------------------
// void delete_end() {
//   -> Deletes the last node of the DLL and frees its memory.
// -------------------------------------------------------
//     struct node *temp;
//       -> Declares traversal/target pointer temp.
// -------------------------------------------------------
//     if (head == NULL) {
//       -> Checks if list is empty.
// -------------------------------------------------------
//         printf("DLL is Empty\n");
//           -> Prints empty message when nothing can be deleted.
// -------------------------------------------------------
//         return;
//           -> Exits delete_end() early.
// -------------------------------------------------------
//     }
//       -> Closes empty list check block.
// -------------------------------------------------------
//     temp = head;
//       -> Starts temp at head.
// -------------------------------------------------------
//     if (temp->next == NULL) {
//       -> Checks if there is only one node in the list.
// -------------------------------------------------------
//         head = NULL;
//           -> Sets head to NULL since list becomes empty after deleting sole node.
// -------------------------------------------------------
//     } else {
//       -> Executes when list has two or more nodes.
// -------------------------------------------------------
//         while (temp->next != NULL) {
//           -> Advances temp until it points to the last node.
// -------------------------------------------------------
//             temp = temp->next;
//               -> Moves temp to next node.
// -------------------------------------------------------
//         }
//           -> Closes traversal loop to last node.
// -------------------------------------------------------
//         temp->prev->next = NULL;
//           -> Sets second-to-last node's next pointer to NULL, unlinking last node.
// -------------------------------------------------------
//     }
//       -> Closes single-vs-multiple node if-else block.
// -------------------------------------------------------
//     free(temp);
//       -> Frees memory of removed last node.
// -------------------------------------------------------
//     printf("Node Deleted from End\n");
//       -> Prints confirmation message.
// -------------------------------------------------------
// }
//   -> Closes delete_end() function.
// -------------------------------------------------------
// void display() {
//   -> Traverses DLL from head to NULL, printing all student details and total count.
// -------------------------------------------------------
//     struct node *temp;
//       -> Declares traversal pointer temp.
// -------------------------------------------------------
//     int count = 0;
//       -> Initializes node counter count to 0.
// -------------------------------------------------------
//     if (head == NULL) {
//       -> Checks if list is empty.
// -------------------------------------------------------
//         printf("DLL is Empty\n");
//           -> Prints empty message and returns.
// -------------------------------------------------------
//         return;
//           -> Exits display() early.
// -------------------------------------------------------
//     }
//       -> Closes empty list check block.
// -------------------------------------------------------
//     temp = head;
//       -> Initializes traversal pointer temp to head.
// -------------------------------------------------------
//     printf("\nStudent Details:\n");
//       -> Prints section heading.
// -------------------------------------------------------
//     while (temp != NULL) {
//       -> Loops through every node until reaching end of list (NULL).
// -------------------------------------------------------
//         printf("\nUSN : %s", temp->usn);
//           -> Prints student USN.
// -------------------------------------------------------
//         printf("\nName : %s", temp->name);
//           -> Prints student name.
// -------------------------------------------------------
//         printf("\nDepartment : %s", temp->dept);
//           -> Prints student department.
// -------------------------------------------------------
//         printf("\nPhno : %s", temp->phno);
//           -> Prints student phone number.
// -------------------------------------------------------
//         printf("\nMarks : %.2f %.2f %.2f", temp->m1, temp->m2, temp->m3);
//           -> Prints three subject marks formatted to 2 decimal places.
// -------------------------------------------------------
//         printf("\n");
//           -> Prints newline separator after each student record.
// -------------------------------------------------------
//         count++;
//           -> Increments student count by 1.
// -------------------------------------------------------
//         temp = temp->next;
//           -> Advances temp to next node.
// -------------------------------------------------------
//     }
//       -> Closes display traversal while loop.
// -------------------------------------------------------
//     printf("\nTotal Number of Students = %d\n", count);
//       -> Prints total number of nodes visited.
// -------------------------------------------------------
// }
//   -> Closes display() function.
// -------------------------------------------------------
// void marks() {
//   -> Computes and displays total and average marks for each student in the DLL.
// -------------------------------------------------------
//     struct node *temp = head;
//       -> Initializes traversal pointer temp to head.
// -------------------------------------------------------
//     float total, avg;
//       -> Declares float variables total and avg.
// -------------------------------------------------------
//     if (head == NULL) {
//       -> Checks if list is empty.
// -------------------------------------------------------
//         printf("DLL is Empty\n");
//           -> Prints empty message and returns.
// -------------------------------------------------------
//         return;
//           -> Exits marks() early.
// -------------------------------------------------------
//     }
//       -> Closes empty list check block.
// -------------------------------------------------------
//     while (temp != NULL) {
//       -> Iterates over every student node in the list.
// -------------------------------------------------------
//         total = temp->m1 + temp->m2 + temp->m3;
//           -> Calculates sum of three subject marks.
// -------------------------------------------------------
//         avg = total / 3;
//           -> Calculates average marks across 3 subjects.
// -------------------------------------------------------
//         printf("\nUSN : %s", temp->usn);
//           -> Prints student USN.
// -------------------------------------------------------
//         printf("\nTotal Marks = %.2f", total);
//           -> Prints total marks formatted to 2 decimal places.
// -------------------------------------------------------
//         printf("\nAverage Marks = %.2f\n", avg);
//           -> Prints average marks formatted to 2 decimal places.
// -------------------------------------------------------
//         temp = temp->next;
//           -> Moves temp to next node.
// -------------------------------------------------------
//     }
//       -> Closes marks traversal while loop.
// -------------------------------------------------------
// }
//   -> Closes marks() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where program execution begins.
// -------------------------------------------------------
//     int ch, n, i;
//       -> Declares menu choice ch, student count n, and loop index i.
// -------------------------------------------------------
//     while (1) {
//       -> Starts infinite menu loop until user selects option 8 (Exit).
// -------------------------------------------------------
//         printf("\n--- DOUBLY LINKED LIST ---");
//           -> Prints menu banner.
// -------------------------------------------------------
//         printf("\n1. Create DLL");
//           -> Prints option 1.
// -------------------------------------------------------
//         printf("\n2. Display and Count");
//           -> Prints option 2.
// -------------------------------------------------------
//         printf("\n3. Insert at End");
//           -> Prints option 3.
// -------------------------------------------------------
//         printf("\n4. Delete at End");
//           -> Prints option 4.
// -------------------------------------------------------
//         printf("\n5. Insert at Front");
//           -> Prints option 5.
// -------------------------------------------------------
//         printf("\n6. Delete at Front");
//           -> Prints option 6.
// -------------------------------------------------------
//         printf("\n7. Total and Average Marks");
//           -> Prints option 7.
// -------------------------------------------------------
//         printf("\n8. Exit");
//           -> Prints option 8.
// -------------------------------------------------------
//         printf("\nEnter your choice : ");
//           -> Prompts user to enter menu choice.
// -------------------------------------------------------
//         scanf("%d", &ch);
//           -> Reads choice into ch.
// -------------------------------------------------------
//         switch (ch) {
//           -> Branches based on choice ch.
// -------------------------------------------------------
//             case 1:
//               -> Handles choice 1 (Create DLL with n students).
// -------------------------------------------------------
//                 printf("Enter Number of Students: ");
//                   -> Prompts user for number of students n to insert initially.
// -------------------------------------------------------
//                 scanf("%d", &n);
//                   -> Reads n.
// -------------------------------------------------------
//                 for (i = 0; i < n; i++) {
//                   -> Loops n times to insert n nodes at end.
// -------------------------------------------------------
//                     insert_end();
//                       -> Calls insert_end() for each student.
// -------------------------------------------------------
//                 }
//                   -> Closes creation loop.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 2:
//               -> Handles choice 2.
// -------------------------------------------------------
//                 display();
//                   -> Calls display() to show all student records and count.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 3:
//               -> Handles choice 3.
// -------------------------------------------------------
//                 insert_end();
//                   -> Calls insert_end() to append one student at tail.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 4:
//               -> Handles choice 4.
// -------------------------------------------------------
//                 delete_end();
//                   -> Calls delete_end() to remove tail node.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 5:
//               -> Handles choice 5.
// -------------------------------------------------------
//                 insert_front();
//                   -> Calls insert_front() to prepend one student at head.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 6:
//               -> Handles choice 6.
// -------------------------------------------------------
//                 delete_front();
//                   -> Calls delete_front() to remove head node.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 7:
//               -> Handles choice 7.
// -------------------------------------------------------
//                 marks();
//                   -> Calls marks() to compute total and average marks per student.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 8:
//               -> Handles choice 8.
// -------------------------------------------------------
//                 exit(0);
//                   -> Terminates program immediately with exit status 0.
// -------------------------------------------------------
//             default:
//               -> Handles any choice outside 1..8.
// -------------------------------------------------------
//                 printf("Invalid choice!\n");
//                   -> Prints invalid choice error message.
// -------------------------------------------------------
//         }
//           -> Closes switch block.
// -------------------------------------------------------
//     }
//       -> Closes infinite while (1) loop.
// -------------------------------------------------------
//     return 0;
//       -> Returns 0 (unreachable after while(1) + exit(0), standard main signature).
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program implements a Doubly Linked List (DLL) of student records
// (`usn`, `name`, `dept`, `phno`, and three marks `m1`, `m2`, `m3`) using
// dynamically allocated `struct node` blocks with `prev` and `next` pointers:
//
// - create(): Allocates a `struct node` via `malloc()`, reads student fields,
//   sets `prev = NULL` and `next = NULL`, and returns the node pointer.
// - insert_end(): Appends a new node at the tail (or sets `head` if empty),
//   linking `temp->next = newnode` and `newnode->prev = temp`.
// - insert_front(): Inserts a new node before `head`, linking `newnode->next = head`
//   and `head->prev = newnode` when non-empty, then updating `head = newnode`.
// - delete_front(): Checks empty list (`head == NULL`), advances `head = head->next`,
//   clears `head->prev = NULL` if non-NULL, and frees the old head.
// - delete_end(): Checks empty list (`head == NULL`), handles single-node list
//   (`head = NULL`), or traverses to tail and sets `temp->prev->next = NULL`,
//   then frees the tail node.
// - display(): Traverses from `head` to `NULL`, prints all fields of each node,
//   increments `count`, and prints total student count.
// - marks(): Traverses from `head` to `NULL`, computes `total = m1 + m2 + m3`
//   and `avg = total / 3`, and prints them per student USN.
// - main(): Runs an infinite `while (1)` menu (1..8) using a `switch` statement.

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Run:
//   Op 1: Choice 1 (Create DLL) -> n = 2
//         Node A: USN="S1", Name="Ananya", Dept="AIML", Phno="90001", Marks=80 90 70
//         Node B: USN="S2", Name="Bilal",  Dept="CSE",  Phno="90002", Marks=85 75 95
//   Op 2: Choice 5 (Insert at Front)
//         Node C: USN="S0", Name="Diya",   Dept="AIML", Phno="90003", Marks=90 90 90
//   Op 3: Choice 7 (Total and Average Marks)
//   Op 4: Choice 2 (Display and Count)
//   Op 5: Choice 4 (Delete at End) -> removes Node B ("S2")
//   Op 6: Choice 6 (Delete at Front) -> removes Node C ("S0")
//   Op 7: Choice 2 (Display and Count)
//   Op 8: Choice 8 (Exit)
//
// --------------------------------------------------------------------------------
// STEP 1: Initial State (Before Menu Operations)
// --------------------------------------------------------------------------------
// Vars: head = NULL | ch = ? | n = ? | i = ?
//
// DLL State:
//   head -> NULL   (Empty Doubly Linked List)
//
// --------------------------------------------------------------------------------
// STEP 2: Choice 1 - Create DLL with n = 2 (Calls insert_end() Twice)
// --------------------------------------------------------------------------------
// - i = 0 (insert_end #1): head is NULL -> head = [S1:Ananya|tot=240].
// - i = 1 (insert_end #2): traverses to [S1], links [S1]->next = [S2] and
//   [S2]->prev = [S1].
// Vars: ch = 1 | n = 2 | i = 2 | head = [Node A: S1]
//
// DLL State:
//         +------------------+       +------------------+
//   head->| prev: NULL       |<----->| prev: [Node A]   |
//         | USN: S1 (Ananya) |       | USN: S2 (Bilal)  |
//         | Marks:80,90,70   |       | Marks:85,75,95   |
//         | next: [Node B]   |       | next: NULL       |
//         +------------------+       +------------------+
//
// --------------------------------------------------------------------------------
// STEP 3: Choice 5 - insert_front() (Node C: USN="S0", Name="Diya")
// --------------------------------------------------------------------------------
// - head != NULL -> [Node C]->next = [Node A], [Node A]->prev = [Node C].
// - head updates to [Node C].
// Vars: ch = 5 | head = [Node C: S0]
//
// DLL State:
//         +------------------+       +------------------+       +------------------+
//   head->| prev: NULL       |<----->| prev: [Node C]   |<----->| prev: [Node A]   |
//         | USN: S0 (Diya)   |       | USN: S1 (Ananya) |       | USN: S2 (Bilal)  |
//         | Marks:90,90,90   |       | Marks:80,90,70   |       | Marks:85,75,95   |
//         | next: [Node A]   |       | next: [Node B]   |       | next: NULL       |
//         +------------------+       +------------------+       +------------------+
//
// --------------------------------------------------------------------------------
// STEP 4: Choice 7 - marks() (Traverses S0 -> S1 -> S2)
// --------------------------------------------------------------------------------
// - temp = [S0]: total = 90+90+90 = 270.00, avg = 90.00 -> prints S0 stats.
// - temp = [S1]: total = 80+90+70 = 240.00, avg = 80.00 -> prints S1 stats.
// - temp = [S2]: total = 85+75+95 = 255.00, avg = 85.00 -> prints S2 stats.
// - temp becomes NULL -> loop ends.
// Vars: ch = 7 | temp = NULL | total = 255.00 | avg = 85.00
//
// DLL State (unchanged):
//   [Node C: S0] <===> [Node A: S1] <===> [Node B: S2]
//
// --------------------------------------------------------------------------------
// STEP 5: Choice 2 - display() Before Deletions
// --------------------------------------------------------------------------------
// - Visits 3 nodes (S0, S1, S2), increments count to 3.
// - Prints details of all 3 students and: Total Number of Students = 3
// Vars: ch = 2 | count = 3 | temp = NULL
//
// --------------------------------------------------------------------------------
// STEP 6: Choice 4 - delete_end() (Removes Tail Node B: S2)
// --------------------------------------------------------------------------------
// - temp starts at [S0], advances to tail [S2] (temp->next == NULL).
// - [S1]->next = NULL; free([S2]); prints "Node Deleted from End".
// Vars: ch = 4 | head = [Node C: S0] | temp = freed([Node B])
//
// DLL State:
//         +------------------+       +------------------+
//   head->| prev: NULL       |<----->| prev: [Node C]   |
//         | USN: S0 (Diya)   |       | USN: S1 (Ananya) |
//         | Marks:90,90,90   |       | Marks:80,90,70   |
//         | next: [Node A]   |       | next: NULL       |
//         +------------------+       +------------------+
//
// --------------------------------------------------------------------------------
// STEP 7: Choice 6 - delete_front() (Removes Head Node C: S0)
// --------------------------------------------------------------------------------
// - temp = [S0]; head = [S0]->next ([S1]); [S1]->prev = NULL; free([S0]).
// - Prints: Node Deleted from Front
// Vars: ch = 6 | head = [Node A: S1] | temp = freed([Node C])
//
// DLL State:
//         +------------------+
//   head->| prev: NULL       |
//         | USN: S1 (Ananya) |
//         | Marks:80,90,70   |
//         | next: NULL       |
//         +------------------+
//
// --------------------------------------------------------------------------------
// STEP 8: Choice 2 - display() After Deletions & Choice 8 - Exit
// --------------------------------------------------------------------------------
// - display(): prints S1 details and Total Number of Students = 1 (count = 1).
// - Choice 8: calls exit(0) and terminates program.
// Vars: ch = 8 | count = 1 | head = [Node A: S1]
//
// Program Status: [ Terminated via exit(0) with status 0 ]
