#include <stdio.h>
#include <string.h>
#define MAX 5

char q[MAX][50];
int front = -1, rear = -1;

void insert() {
    char song[50];
    if ((rear + 1) % MAX == front) {
        printf("Overflow! Queue is full\n");
        return;
    }
    printf("Enter Song name: ");
    scanf("%s", song);
    if (front == -1) {
        front = 0;
    }
    rear = (rear + 1) % MAX;
    strcpy(q[rear], song);
    printf("Song added Successfully\n");
}

void delete() {
    if (front == -1) {
        printf("Underflow! Queue is empty\n");
        return;
    }
    printf("Deleted Song: %s\n", q[front]);
    if (front == rear) {
        front = rear = -1;
    } else {
        front = (front + 1) % MAX;
    }
}

void display() {
    int i;
    if (front == -1) {
        printf("Playlist is empty\n");
        return;
    }
    printf("Current Playlist:\n");
    i = front;
    while (1) {
        printf("%s\n", q[i]);
        if (i == rear) {
            break;
        }
        i = (i + 1) % MAX;
    }
}

int main() {
    int ch;

    do {
        printf("\n1. Insert Song\n2. Delete Song\n3. Display Playlist\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                insert();
                break;
            case 2:
                delete();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (ch != 4);

    return 0;
}

// ================================================================================
// 1. LINE-BY-LINE EXPLANATION
// ================================================================================

// #include <stdio.h>
//   -> Includes standard input/output library for printf and scanf.
// -------------------------------------------------------
// #include <string.h>
//   -> Includes string manipulation library for strcpy().
// -------------------------------------------------------
// #define MAX 5
//   -> Defines macro constant MAX as 5 for maximum circular queue capacity.
// -------------------------------------------------------
// char q[MAX][50];
//   -> Declares global 2D char array q holding up to MAX (5) song strings of max length 49 + '\0'.
// -------------------------------------------------------
// int front = -1, rear = -1;
//   -> Initializes circular queue front and rear indices to -1 (empty queue).
// -------------------------------------------------------
// void insert() {
//   -> Starts insert() function to enqueue a song into the circular queue.
// -------------------------------------------------------
//     char song[50];
//       -> Declares local char array song to temporarily read input song name.
// -------------------------------------------------------
//     if ((rear + 1) % MAX == front) {
//       -> Checks circular queue full condition (next rear slot wraps into front).
// -------------------------------------------------------
//         printf("Overflow! Queue is full\n");
//           -> Prints overflow error message when queue has no free slots.
// -------------------------------------------------------
//         return;
//           -> Exits insert() early without modifying queue.
// -------------------------------------------------------
//     }
//       -> Closes overflow check block.
// -------------------------------------------------------
//     printf("Enter Song name: ");
//       -> Prompts user to enter song name.
// -------------------------------------------------------
//     scanf("%s", song);
//       -> Reads single-word song name into local array song.
// -------------------------------------------------------
//     if (front == -1) {
//       -> Checks if queue is currently empty before inserting first song.
// -------------------------------------------------------
//         front = 0;
//           -> Sets front to 0 since first element will be placed at index 0.
// -------------------------------------------------------
//     }
//       -> Closes empty-front check block.
// -------------------------------------------------------
//     rear = (rear + 1) % MAX;
//       -> Advances rear circularly modulo MAX (wraps from MAX - 1 back to 0).
// -------------------------------------------------------
//     strcpy(q[rear], song);
//       -> Copies string song into circular queue slot q[rear].
// -------------------------------------------------------
//     printf("Song added Successfully\n");
//       -> Prints confirmation message after insertion.
// -------------------------------------------------------
// }
//   -> Closes insert() function.
// -------------------------------------------------------
// void delete() {
//   -> Starts delete() function to dequeue/remove the song at the front of the queue.
// -------------------------------------------------------
//     if (front == -1) {
//       -> Checks if circular queue is empty (underflow condition).
// -------------------------------------------------------
//         printf("Underflow! Queue is empty\n");
//           -> Prints underflow message when no songs are in queue.
// -------------------------------------------------------
//         return;
//           -> Exits delete() early.
// -------------------------------------------------------
//     }
//       -> Closes underflow check block.
// -------------------------------------------------------
//     printf("Deleted Song: %s\n", q[front]);
//       -> Prints name of song being removed from index front.
// -------------------------------------------------------
//     if (front == rear) {
//       -> Checks if the queue had only one element before deletion.
// -------------------------------------------------------
//         front = rear = -1;
//           -> Resets both front and rear to -1 because queue is now empty.
// -------------------------------------------------------
//     } else {
//       -> Executes when more than one song remains in the circular queue.
// -------------------------------------------------------
//         front = (front + 1) % MAX;
//           -> Advances front circularly modulo MAX to next song.
// -------------------------------------------------------
//     }
//       -> Closes if-else block in delete().
// -------------------------------------------------------
// }
//   -> Closes delete() function.
// -------------------------------------------------------
// void display() {
//   -> Starts display() function to print all songs in circular order from front to rear.
// -------------------------------------------------------
//     int i;
//       -> Declares loop index variable i for traversing circular queue.
// -------------------------------------------------------
//     if (front == -1) {
//       -> Checks if playlist/queue is empty.
// -------------------------------------------------------
//         printf("Playlist is empty\n");
//           -> Prints empty message when queue has no elements.
// -------------------------------------------------------
//         return;
//           -> Exits display() early.
// -------------------------------------------------------
//     }
//       -> Closes empty check block.
// -------------------------------------------------------
//     printf("Current Playlist:\n");
//       -> Prints header before listing songs.
// -------------------------------------------------------
//     i = front;
//       -> Initializes traversal pointer i to front.
// -------------------------------------------------------
//     while (1) {
//       -> Starts loop to print every song from front through rear (handles wrap-around and front==rear).
// -------------------------------------------------------
//         printf("%s\n", q[i]);
//           -> Prints song stored at index i.
// -------------------------------------------------------
//         if (i == rear) {
//           -> Checks if current index i has reached rear (last song).
// -------------------------------------------------------
//             break;
//               -> Exits while (1) loop after printing rear element.
// -------------------------------------------------------
//         }
//           -> Closes i == rear check block.
// -------------------------------------------------------
//         i = (i + 1) % MAX;
//           -> Moves i forward circularly modulo MAX toward rear.
// -------------------------------------------------------
//     }
//       -> Closes while (1) loop in display().
// -------------------------------------------------------
// }
//   -> Closes display() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where program execution begins.
// -------------------------------------------------------
//     int ch;
//       -> Declares integer variable ch for menu choice.
// -------------------------------------------------------
//     do {
//       -> Starts do-while loop to show menu and process choices until ch == 4.
// -------------------------------------------------------
//         printf("\n1. Insert Song\n2. Delete Song\n3. Display Playlist\n4. Exit\n");
//           -> Displays options 1 through 4.
// -------------------------------------------------------
//         printf("Enter choice: ");
//           -> Prompts user for menu choice.
// -------------------------------------------------------
//         scanf("%d", &ch);
//           -> Reads menu choice into ch.
// -------------------------------------------------------
//         switch (ch) {
//           -> Branches based on menu choice ch.
// -------------------------------------------------------
//             case 1:
//               -> Handles choice 1.
// -------------------------------------------------------
//                 insert();
//                   -> Calls insert() to add a song to the playlist.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 2:
//               -> Handles choice 2.
// -------------------------------------------------------
//                 delete();
//                   -> Calls delete() to remove the front song.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 3:
//               -> Handles choice 3.
// -------------------------------------------------------
//                 display();
//                   -> Calls display() to show all songs in playlist.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block.
// -------------------------------------------------------
//             case 4:
//               -> Handles choice 4.
// -------------------------------------------------------
//                 printf("Exiting\n");
//                   -> Prints exit message.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch block; do-while exits since ch == 4.
// -------------------------------------------------------
//             default:
//               -> Handles any choice other than 1..4.
// -------------------------------------------------------
//                 printf("Invalid choice!\n");
//                   -> Prints invalid choice warning.
// -------------------------------------------------------
//         }
//           -> Closes switch block.
// -------------------------------------------------------
//     } while (ch != 4);
//       -> Repeats menu loop while ch is not 4.
// -------------------------------------------------------
//     return 0;
//       -> Returns 0 from main() to indicate normal termination.
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program implements a circular queue (ring buffer) playlist of song
// names using a 2D character array `q[MAX][50]` (MAX = 5) and wrap-around
// modular arithmetic `(index + 1) % MAX` with `front = -1` and `rear = -1`:
//
// - insert(): Checks circular full condition `((rear + 1) % MAX == front)`, sets
//   `front = 0` if empty, updates `rear = (rear + 1) % MAX`, and copies `song`
//   into `q[rear]` via `strcpy()`.
// - delete(): Checks underflow (`front == -1`), prints deleted song at `q[front]`,
//   resets `front = rear = -1` if `front == rear`, else updates `front = (front + 1) % MAX`.
// - display(): Checks if empty (`front == -1`), starts `i = front`, prints `q[i]`,
//   stops after `i == rear`, and advances `i = (i + 1) % MAX`.
// - main(): Runs a `do-while` menu (`1: Insert Song, 2: Delete Song, 3: Display
//   Playlist, 4: Exit`) until `ch == 4`.

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Run (MAX = 5):
//   Op 1: Choice 1 (Insert)  -> song = "Believer"
//   Op 2: Choice 1 (Insert)  -> song = "Blinding"
//   Op 3: Choice 1 (Insert)  -> song = "Levitating"
//   Op 4: Choice 2 (Delete)  -> removes "Believer"
//   Op 5: Choice 1 (Insert)  -> song = "Peaches"
//   Op 6: Choice 1 (Insert)  -> song = "STAY"
//   Op 7: Choice 1 (Insert)  -> song = "Peaches2"  (demonstrates circular wrap)
//   Op 8: Choice 3 (Display)
//   Op 9: Choice 4 (Exit)
//
// --------------------------------------------------------------------------------
// STEP 1: Initial State (Before Menu Operations, MAX = 5)
// --------------------------------------------------------------------------------
// Vars: front = -1 | rear = -1 | ch = ?
//
// Index:  [ 0 ]     [ 1 ]     [ 2 ]     [ 3 ]     [ 4 ]
//       +---------+---------+---------+---------+---------+
// q:    |  EMPTY  |  EMPTY  |  EMPTY  |  EMPTY  |  EMPTY  |   (front=-1, rear=-1)
//       +---------+---------+---------+---------+---------+
//
// --------------------------------------------------------------------------------
// STEP 2: Choice 1 - insert() #1 ("Believer")
// --------------------------------------------------------------------------------
// - ((rear+1)%5 == front) -> (0 == -1) false.
// - front (-1) == -1 true -> front = 0.
// - rear = (-1 + 1) % 5 = 0; q[0] = "Believer".
// Vars: ch = 1 | front = 0 | rear = 0 | song = "Believer"
//
// Index:  [ 0 ]         [ 1 ]     [ 2 ]     [ 3 ]     [ 4 ]
//       +-------------+---------+---------+---------+---------+
// q:    | "Believer"  |  EMPTY  |  EMPTY  |  EMPTY  |  EMPTY  |   (F=0, R=0)
//       +-------------+---------+---------+---------+---------+
//           F,R
//
// --------------------------------------------------------------------------------
// STEP 3: Choice 1 - insert() #2 ("Blinding") & #3 ("Levitating")
// --------------------------------------------------------------------------------
// - #2 ("Blinding"): rear = (0 + 1) % 5 = 1; q[1] = "Blinding".
// - #3 ("Levitating"): rear = (1 + 1) % 5 = 2; q[2] = "Levitating".
// Vars: ch = 1 | front = 0 | rear = 2
//
// Index:  [ 0 ]         [ 1 ]         [ 2 ]          [ 3 ]     [ 4 ]
//       +-------------+-------------+--------------+---------+---------+
// q:    | "Believer"  | "Blinding"  | "Levitating" |  EMPTY  |  EMPTY  | (F=0, R=2)
//       +-------------+-------------+--------------+---------+---------+
//           F                             R
//
// --------------------------------------------------------------------------------
// STEP 4: Choice 2 - delete() (Removes "Believer" at front = 0)
// --------------------------------------------------------------------------------
// - front (0) == -1 false. Prints: Deleted Song: Believer
// - front (0) == rear (2) false -> front = (0 + 1) % 5 = 1.
// Vars: ch = 2 | front = 1 | rear = 2
//
// Index:  [ 0: del ]    [ 1 ]         [ 2 ]          [ 3 ]     [ 4 ]
//       +-------------+-------------+--------------+---------+---------+
// q:    | ("Believer")| "Blinding"  | "Levitating" |  EMPTY  |  EMPTY  | (F=1, R=2)
//       +-------------+-------------+--------------+---------+---------+
//                         F             R
//
// --------------------------------------------------------------------------------
// STEP 5: Choice 1 - insert() #4 ("Peaches") & #5 ("STAY")
// --------------------------------------------------------------------------------
// - #4 ("Peaches"): rear = (2 + 1) % 5 = 3; q[3] = "Peaches".
// - #5 ("STAY"):    rear = (3 + 1) % 5 = 4; q[4] = "STAY".
// Vars: ch = 1 | front = 1 | rear = 4
//
// Index:  [ 0: del ]    [ 1 ]         [ 2 ]          [ 3 ]       [ 4 ]
//       +-------------+-------------+--------------+-----------+---------+
// q:    | ("Believer")| "Blinding"  | "Levitating" | "Peaches" | "STAY"  | (F=1,R=4)
//       +-------------+-------------+--------------+-----------+---------+
//                         F                                       R
//
// --------------------------------------------------------------------------------
// STEP 6: Choice 1 - insert() #6 ("Peaches2") -> Circular Wrap to Index 0!
// --------------------------------------------------------------------------------
// - Overflow check: ((4 + 1) % 5 == 1) -> (0 == 1) false (index 0 is free!).
// - rear = (4 + 1) % 5 = 0; q[0] = "Peaches2".
// Vars: ch = 1 | front = 1 | rear = 0 | song = "Peaches2"
//
// Index:  [ 0 ]         [ 1 ]         [ 2 ]          [ 3 ]       [ 4 ]
//       +-------------+-------------+--------------+-----------+---------+
// q:    | "Peaches2"  | "Blinding"  | "Levitating" | "Peaches" | "STAY"  | (F=1,R=0)
//       +-------------+-------------+--------------+-----------+---------+
//           R             F
//
// --------------------------------------------------------------------------------
// STEP 7: Choice 3 - display() (Circular Traversal: i starts at 1 -> 2 -> 3 -> 4 -> 0)
// --------------------------------------------------------------------------------
// - i = 1: prints "Blinding",   1 != 0 -> i = (1+1)%5 = 2
// - i = 2: prints "Levitating", 2 != 0 -> i = (2+1)%5 = 3
// - i = 3: prints "Peaches",    3 != 0 -> i = (3+1)%5 = 4
// - i = 4: prints "STAY",       4 != 0 -> i = (4+1)%5 = 0
// - i = 0: prints "Peaches2",   0 == 0 -> break!
// Vars: ch = 3 | front = 1 | rear = 0 | i = 0
//
// Index:  [ 0 ]         [ 1 ]         [ 2 ]          [ 3 ]       [ 4 ]
//       +-------------+-------------+--------------+-----------+---------+
// q:    | "Peaches2"  | "Blinding"  | "Levitating" | "Peaches" | "STAY"  |
//       +-------------+-------------+--------------+-----------+---------+
//           R             F
//
// --------------------------------------------------------------------------------
// STEP 8: Choice 4 - Exit
// --------------------------------------------------------------------------------
// - Prints: Exiting
// - do-while ends (ch == 4) -> returns 0.
// Vars: ch = 4 | front = 1 | rear = 0
//
// Program Status: [ Terminated with exit code 0 ]
