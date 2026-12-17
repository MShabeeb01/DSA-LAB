#include <stdio.h>      // Includes printf() and scanf()
#include <string.h>     // Includes strcpy() function
#define MAX 5           // Maximum size of circular queue is 5

char q[MAX][50];        // 2D array to store 5 song names, each of 50 characters
int front = -1, rear = -1;  // Initially queue is empty

void insert() {         // Function to insert a song into the queue
    char song[50];      // Temporary array to store the song name

    if ((rear + 1) % MAX == front) {  // Checks whether the circular queue is full
        printf("Overflow! Queue is full\n");
        return;         // Exits the function if queue is full
    }

    printf("Enter Song name: ");
    scanf("%s", song);  // Reads the song name from the user

    if (front == -1) {  // Checks whether this is the first insertion
        front = 0;      // Sets front to index 0
    }

    rear = (rear + 1) % MAX;  // Moves rear to the next position circularly
    strcpy(q[rear], song);    // Copies the song name into the queue

    printf("Song added Successfully\n");
}

void delete() {         // Function to delete a song from the queue

    if (front == -1) {  // Checks whether the queue is empty
        printf("Underflow! Queue is empty\n");
        return;         // Exits if there are no songs to delete
    }

    printf("Deleted Song: %s\n", q[front]);  // Displays the song being deleted

    if (front == rear) {  // Checks whether only one song is present
        front = rear = -1;  // Resets both to -1 because queue becomes empty
    }
    else {
        front = (front + 1) % MAX;  // Moves front to the next position circularly
    }
}

void display() {        // Function to display all songs
    int i;              // Variable used to traverse the queue

    if (front == -1) {  // Checks whether the queue is empty
        printf("Playlist is empty\n");
        return;         // Exits the function
    }

    printf("Current Playlist:\n");

    i = front;          // Starts displaying from the front position

    while (1) {         // Runs until the rear position is reached

        printf("%s\n", q[i]);  // Prints the song at the current index

        if (i == rear) {       // Checks whether the current index is rear
            break;             // Stops the loop after printing the last song
        }

        i = (i + 1) % MAX;     // Moves to the next index circularly
    }
}

int main() {            // Main function: execution starts here
    int ch;             // Variable to store user's menu choice

    do {                // Repeats the menu until the user chooses 4

        printf("\n1. Insert Song\n2. Delete Song\n3. Display Playlist\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);  // Reads the user's choice

        switch (ch) {       // Executes the selected operation

            case 1:
                insert();   // Calls insert function
                break;      // Exits switch

            case 2:
                delete();   // Calls delete function
                break;

            case 3:
                display();  // Calls display function
                break;

            case 4:
                printf("Exiting\n");  // Displays exit message
                break;

            default:
                printf("Invalid choice!\n");  // Handles invalid choices
        }

    } while (ch != 4);      // Repeats until choice becomes 4

    return 0;               // Terminates the program successfully
}
