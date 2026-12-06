#include <stdio.h>
#define MAX 10

struct passenger {
    char name[20];
    int ID;
    int no;
};

struct passenger q[MAX], temp;
int front = -1, rear = -1;
int i, j, count = 0;

void enqueue() {
    if (rear == MAX - 1) {
        printf("Queue Overflow\n");
        return;
    }
    if (front == -1) {
        front = 0;
    }
    rear++;
    printf("Enter passenger name and token number: ");
    scanf("%s %d", q[rear].name, &q[rear].ID);
    q[rear].no = ++count;
    printf("Passenger added\n");
}

void dequeue() {
    if (front == -1) {
        printf("Queue Underflow\n");
        return;
    }
    printf("Passenger %d served : %s\n", q[front].no, q[front].name);
    if (front == rear) {
        front = rear = -1;
    } else {
        front++;
    }
}

void display() {
    if (front == -1) {
        printf("Queue is empty\n");
        return;
    }
    printf("Passenger Details:\n");
    for (i = front; i <= rear; i++) {
        printf("Passenger %d - Token %d\n", q[i].no, q[i].ID);
    }
}

void sort() {
    if (front == -1) {
        printf("Queue is empty\n");
        return;
    }
    for (i = front; i <= rear; i++) {
        for (j = i + 1; j <= rear; j++) {
            if (q[i].ID > q[j].ID) {
                temp = q[i];
                q[i] = q[j];
                q[j] = temp;
            }
        }
    }
    printf("Queue sorted by token number\n");
}

int main() {
    int ch;

    do {
        printf("\n1. Enqueue\n2. Dequeue\n3. Display\n4. Sort\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                enqueue();
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                sort();
                break;
            case 5:
                printf("Exit\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (ch != 5);

    return 0;
}

// ================================================================================
// 1. LINE-BY-LINE EXPLANATION
// ================================================================================

// #include <stdio.h>
//   -> Includes standard input/output library for printf and scanf.
// -------------------------------------------------------
// #define MAX 10
//   -> Defines macro constant MAX as 10 for maximum queue capacity.
// -------------------------------------------------------
// struct passenger {
//   -> Starts definition of structure type named passenger.
// -------------------------------------------------------
//     char name[20];
//       -> Character array storing passenger name (up to 19 chars + '\0').
// -------------------------------------------------------
//     int ID;
//       -> Integer field storing passenger's token number.
// -------------------------------------------------------
//     int no;
//       -> Integer field storing sequential arrival number assigned automatically.
// -------------------------------------------------------
// };
//   -> Ends struct passenger definition.
// -------------------------------------------------------
// struct passenger q[MAX], temp;
//   -> Declares global queue array q of size MAX (10) and temporary passenger struct temp for swapping.
// -------------------------------------------------------
// int front = -1, rear = -1;
//   -> Initializes queue front and rear indices to -1 (indicating an empty queue).
// -------------------------------------------------------
// int i, j, count = 0;
//   -> Declares global loop counters i, j and serial counter count initialized to 0.
// -------------------------------------------------------
// void enqueue() {
//   -> Starts enqueue() function to add a passenger at the rear of the queue.
// -------------------------------------------------------
//     if (rear == MAX - 1) {
//       -> Checks if queue rear has reached maximum index (9).
// -------------------------------------------------------
//         printf("Queue Overflow\n");
//           -> Prints overflow message when queue is full.
// -------------------------------------------------------
//         return;
//           -> Exits enqueue() early without modifying queue.
// -------------------------------------------------------
//     }
//       -> Closes overflow check block.
// -------------------------------------------------------
//     if (front == -1) {
//       -> Checks if queue is currently empty before inserting first element.
// -------------------------------------------------------
//         front = 0;
//           -> Sets front to 0 since first valid element will sit at index 0.
// -------------------------------------------------------
//     }
//       -> Closes empty-front check block.
// -------------------------------------------------------
//     rear++;
//       -> Increments rear index by 1 to point to new slot.
// -------------------------------------------------------
//     printf("Enter passenger name and token number: ");
//       -> Prompts user for passenger name and token number (ID).
// -------------------------------------------------------
//     scanf("%s %d", q[rear].name, &q[rear].ID);
//       -> Reads single-word name string into q[rear].name and integer token into q[rear].ID.
// -------------------------------------------------------
//     q[rear].no = ++count;
//       -> Pre-increments count and assigns unique serial passenger number to q[rear].no.
// -------------------------------------------------------
//     printf("Passenger added\n");
//       -> Confirms passenger record was added to queue.
// -------------------------------------------------------
// }
//   -> Closes enqueue() function.
// -------------------------------------------------------
// void dequeue() {
//   -> Starts dequeue() function to serve and remove passenger at front of queue.
// -------------------------------------------------------
//     if (front == -1) {
//       -> Checks if queue is empty (underflow condition).
// -------------------------------------------------------
//         printf("Queue Underflow\n");
//           -> Prints underflow message when no passenger is in queue.
// -------------------------------------------------------
//         return;
//           -> Exits dequeue() early.
// -------------------------------------------------------
//     }
//       -> Closes underflow check block.
// -------------------------------------------------------
//     printf("Passenger %d served : %s\n", q[front].no, q[front].name);
//       -> Prints serial number and name of passenger being served at index front.
// -------------------------------------------------------
//     if (front == rear) {
//       -> Checks if this was the last remaining element in the queue.
// -------------------------------------------------------
//         front = rear = -1;
//           -> Resets both front and rear to -1 so queue becomes empty again.
// -------------------------------------------------------
//     } else {
//       -> Executes when more than one element remains in queue.
// -------------------------------------------------------
//         front++;
//           -> Advances front pointer to next passenger in line.
// -------------------------------------------------------
//     }
//       -> Closes if-else block in dequeue().
// -------------------------------------------------------
// }
//   -> Closes dequeue() function.
// -------------------------------------------------------
// void display() {
//   -> Starts display() function to print all active passengers from front to rear.
// -------------------------------------------------------
//     if (front == -1) {
//       -> Checks if queue is empty.
// -------------------------------------------------------
//         printf("Queue is empty\n");
//           -> Prints message when queue has no elements.
// -------------------------------------------------------
//         return;
//           -> Exits display() early.
// -------------------------------------------------------
//     }
//       -> Closes empty check block.
// -------------------------------------------------------
//     printf("Passenger Details:\n");
//       -> Prints header before listing passengers.
// -------------------------------------------------------
//     for (i = front; i <= rear; i++) {
//       -> Loops index i from front up to rear inclusive.
// -------------------------------------------------------
//         printf("Passenger %d - Token %d\n", q[i].no, q[i].ID);
//           -> Prints passenger serial number no and token number ID at index i.
// -------------------------------------------------------
//     }
//       -> Closes display loop.
// -------------------------------------------------------
// }
//   -> Closes display() function.
// -------------------------------------------------------
// void sort() {
//   -> Starts sort() function to arrange queue elements in ascending order of token number ID.
// -------------------------------------------------------
//     if (front == -1) {
//       -> Checks if queue is empty before sorting.
// -------------------------------------------------------
//         printf("Queue is empty\n");
//           -> Prints message when there is nothing to sort.
// -------------------------------------------------------
//         return;
//           -> Exits sort() early.
// -------------------------------------------------------
//     }
//       -> Closes empty check block.
// -------------------------------------------------------
//     for (i = front; i <= rear; i++) {
//       -> Outer selection/exchange sort loop from front up to rear.
// -------------------------------------------------------
//         for (j = i + 1; j <= rear; j++) {
//           -> Inner loop comparing element at i with subsequent elements at j.
// -------------------------------------------------------
//             if (q[i].ID > q[j].ID) {
//               -> Checks if token ID at i is greater than token ID at j (out of ascending order).
// -------------------------------------------------------
//                 temp = q[i];
//                   -> Copies entire passenger struct q[i] into temp.
// -------------------------------------------------------
//                 q[i] = q[j];
//                   -> Moves passenger struct q[j] into index i.
// -------------------------------------------------------
//                 q[j] = temp;
//                   -> Places original q[i] from temp into index j.
// -------------------------------------------------------
//             }
//               -> Closes swap if block.
// -------------------------------------------------------
//         }
//           -> Closes inner loop j.
// -------------------------------------------------------
//     }
//       -> Closes outer loop i.
// -------------------------------------------------------
//     printf("Queue sorted by token number\n");
//       -> Confirms sorting completed.
// -------------------------------------------------------
// }
//   -> Closes sort() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where execution begins.
// -------------------------------------------------------
//     int ch;
//       -> Declares integer variable ch for menu choice.
// -------------------------------------------------------
//     do {
//       -> Starts do-while loop so menu displays at least once and repeats until ch == 5.
// -------------------------------------------------------
//         printf("\n1. Enqueue\n2. Dequeue\n3. Display\n4. Sort\n5. Exit\n");
//           -> Prints numbered menu options 1 through 5.
// -------------------------------------------------------
//         printf("Enter choice: ");
//           -> Prompts user for menu selection.
// -------------------------------------------------------
//         scanf("%d", &ch);
//           -> Reads menu choice into ch.
// -------------------------------------------------------
//         switch (ch) {
//           -> Branches based on value of ch.
// -------------------------------------------------------
//             case 1:
//               -> Handles choice 1.
// -------------------------------------------------------
//                 enqueue();
//                   -> Calls enqueue() to add a passenger.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch statement.
// -------------------------------------------------------
//             case 2:
//               -> Handles choice 2.
// -------------------------------------------------------
//                 dequeue();
//                   -> Calls dequeue() to serve/remove front passenger.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch statement.
// -------------------------------------------------------
//             case 3:
//               -> Handles choice 3.
// -------------------------------------------------------
//                 display();
//                   -> Calls display() to print passenger details.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch statement.
// -------------------------------------------------------
//             case 4:
//               -> Handles choice 4.
// -------------------------------------------------------
//                 sort();
//                   -> Calls sort() to sort active queue elements by token ID.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch statement.
// -------------------------------------------------------
//             case 5:
//               -> Handles choice 5.
// -------------------------------------------------------
//                 printf("Exit\n");
//                   -> Prints exit message.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch statement; do-while terminates since ch == 5.
// -------------------------------------------------------
//             default:
//               -> Handles any choice outside 1..5.
// -------------------------------------------------------
//                 printf("Invalid choice\n");
//                   -> Prints invalid choice message.
// -------------------------------------------------------
//         }
//           -> Closes switch block.
// -------------------------------------------------------
//     } while (ch != 5);
//       -> Repeats loop while ch is not equal to 5.
// -------------------------------------------------------
//     return 0;
//       -> Returns 0 from main() to indicate successful termination.
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program implements a linear array-based FIFO queue of `passenger`
// structures (`name`, token `ID`, and auto-incremented serial `no`) with capacity
// MAX = 10, front/rear pointers (`front = -1, rear = -1`), and `count = 0`:
//
// - enqueue(): Checks overflow (`rear == MAX - 1`), sets `front = 0` if empty,
//   increments `rear`, reads `name` and `ID`, assigns `no = ++count`, and adds
//   the passenger.
// - dequeue(): Checks underflow (`front == -1`), prints served passenger's `no`
//   and `name`, resets `front = rear = -1` if `front == rear`, else increments `front`.
// - display(): Checks if empty (`front == -1`), otherwise loops `i` from `front`
//   to `rear` and prints `no` and `ID`.
// - sort(): Checks if empty (`front == -1`), otherwise sorts `q[front..rear]` in
//   ascending order of `ID` by swapping whole `passenger` structs via `temp`.
// - main(): Runs a `do-while` menu loop (`1: Enqueue, 2: Dequeue, 3: Display,
//   4: Sort, 5: Exit`) until `ch == 5`.

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Run:
//   Op 1: Choice 1 (Enqueue) -> name = "Ali",   ID = 30
//   Op 2: Choice 1 (Enqueue) -> name = "Sara",  ID = 10
//   Op 3: Choice 1 (Enqueue) -> name = "Zoya",  ID = 20
//   Op 4: Choice 3 (Display)
//   Op 5: Choice 4 (Sort by ID)
//   Op 6: Choice 3 (Display)
//   Op 7: Choice 2 (Dequeue)
//   Op 8: Choice 5 (Exit)
//
// --------------------------------------------------------------------------------
// STEP 1: Initial State (Before Menu Operations)
// --------------------------------------------------------------------------------
// Vars: front = -1 | rear = -1 | count = 0 | ch = ?
//
// Index:  [ 0 ]     [ 1 ]     [ 2 ]
//       +---------+---------+---------+
// q:    |  EMPTY  |  EMPTY  |  EMPTY  |   (front = -1, rear = -1, count = 0)
//       +---------+---------+---------+
//
// --------------------------------------------------------------------------------
// STEP 2: Choice 1 - enqueue() #1 (name = "Ali", ID = 30)
// --------------------------------------------------------------------------------
// - rear (-1) == 9 false -> front (-1) == -1 true -> front = 0.
// - rear++ -> rear = 0. Reads "Ali" and 30; count becomes 1 -> q[0].no = 1.
// Vars: ch = 1 | front = 0 | rear = 0 | count = 1
//
// Index:  [ 0 ]              [ 1 ]     [ 2 ]
//       +------------------+---------+---------+
// q:    | no:1|Ali|ID:30   |  EMPTY  |  EMPTY  |   (front = 0, rear = 0)
//       +------------------+---------+---------+
//
// --------------------------------------------------------------------------------
// STEP 3: Choice 1 - enqueue() #2 (name = "Sara", ID = 10)
// --------------------------------------------------------------------------------
// - rear (0) == 9 false -> front (0) == -1 false.
// - rear++ -> rear = 1. Reads "Sara" and 10; count becomes 2 -> q[1].no = 2.
// Vars: ch = 1 | front = 0 | rear = 1 | count = 2
//
// Index:  [ 0 ]              [ 1 ]              [ 2 ]
//       +------------------+------------------+---------+
// q:    | no:1|Ali|ID:30   | no:2|Sara|ID:10  |  EMPTY  |   (front = 0, rear = 1)
//       +------------------+------------------+---------+
//
// --------------------------------------------------------------------------------
// STEP 4: Choice 1 - enqueue() #3 (name = "Zoya", ID = 20)
// --------------------------------------------------------------------------------
// - rear (1) == 9 false -> front (0) == -1 false.
// - rear++ -> rear = 2. Reads "Zoya" and 20; count becomes 3 -> q[2].no = 3.
// Vars: ch = 1 | front = 0 | rear = 2 | count = 3
//
// Index:  [ 0 ]              [ 1 ]              [ 2 ]
//       +------------------+------------------+------------------+
// q:    | no:1|Ali|ID:30   | no:2|Sara|ID:10  | no:3|Zoya|ID:20  |   (front=0, rear=2)
//       +------------------+------------------+------------------+
//
// --------------------------------------------------------------------------------
// STEP 5: Choice 3 - display() (Loop: i from 0 to 2)
// --------------------------------------------------------------------------------
// - Prints:
//     Passenger Details:
//     Passenger 1 - Token 30
//     Passenger 2 - Token 10
//     Passenger 3 - Token 20
// Vars: ch = 3 | front = 0 | rear = 2 | i = 3
//
// Index:  [ 0 ]              [ 1 ]              [ 2 ]
//       +------------------+------------------+------------------+
// q:    | no:1|Ali|ID:30   | no:2|Sara|ID:10  | no:3|Zoya|ID:20  |
//       +------------------+------------------+------------------+
//
// --------------------------------------------------------------------------------
// STEP 6: Choice 4 - sort() by Token ID (Ascending: 10, 20, 30)
// --------------------------------------------------------------------------------
// - Outer i = 0:
//     * j = 1: q[0].ID (30) > q[1].ID (10) true -> swap q[0] and q[1].
//       Index:  [ 0 ]              [ 1 ]              [ 2 ]
//             +------------------+------------------+------------------+
//       q:    | no:2|Sara|ID:10  | no:1|Ali|ID:30   | no:3|Zoya|ID:20  |
//             +------------------+------------------+------------------+
//     * j = 2: q[0].ID (10) > q[2].ID (20) false.
// - Outer i = 1:
//     * j = 2: q[1].ID (30) > q[2].ID (20) true -> swap q[1] and q[2].
//       Index:  [ 0 ]              [ 1 ]              [ 2 ]
//             +------------------+------------------+------------------+
//       q:    | no:2|Sara|ID:10  | no:3|Zoya|ID:20  | no:1|Ali|ID:30   |
//             +------------------+------------------+------------------+
// - Outer i = 2: inner loop j = 3 <= 2 false.
// - Prints: Queue sorted by token number
// Vars: ch = 4 | front = 0 | rear = 2 | i = 3 | j = 3
//
// Index:  [ 0 ]              [ 1 ]              [ 2 ]
//       +------------------+------------------+------------------+
// q:    | no:2|Sara|ID:10  | no:3|Zoya|ID:20  | no:1|Ali|ID:30   |   (sorted by ID)
//       +------------------+------------------+------------------+
//
// --------------------------------------------------------------------------------
// STEP 7: Choice 3 - display() After Sort (Loop: i from 0 to 2)
// --------------------------------------------------------------------------------
// - Prints:
//     Passenger Details:
//     Passenger 2 - Token 10
//     Passenger 3 - Token 20
//     Passenger 1 - Token 30
// Vars: ch = 3 | front = 0 | rear = 2 | i = 3
//
// Index:  [ 0 ]              [ 1 ]              [ 2 ]
//       +------------------+------------------+------------------+
// q:    | no:2|Sara|ID:10  | no:3|Zoya|ID:20  | no:1|Ali|ID:30   |
//       +------------------+------------------+------------------+
//
// --------------------------------------------------------------------------------
// STEP 8: Choice 2 - dequeue() (Serve Front at index 0)
// --------------------------------------------------------------------------------
// - front (0) == -1 false.
// - Prints: Passenger 2 served : Sara
// - front (0) == rear (2) false -> front++ -> front becomes 1.
// Vars: ch = 2 | front = 1 | rear = 2
//
// Index:  [ 0: served ]      [ 1 ]              [ 2 ]
//       +------------------+------------------+------------------+
// q:    | (no:2|Sara|ID:10)| no:3|Zoya|ID:20  | no:1|Ali|ID:30   |   (front=1, rear=2)
//       +------------------+------------------+------------------+
//
// --------------------------------------------------------------------------------
// STEP 9: Choice 5 - Exit
// --------------------------------------------------------------------------------
// - Prints: Exit
// - do-while condition (ch != 5) is false -> loop ends -> returns 0.
// Vars: ch = 5 | front = 1 | rear = 2 | count = 3
//
// Program Status: [ Terminated with exit code 0 ]
