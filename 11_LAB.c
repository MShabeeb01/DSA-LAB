
#include <stdio.h>

// Defines the size of the hash table as 5.
#define SIZE 5

// Declares the hash table with 5 locations.
int hash[SIZE];

// INSERT FUNCTION
void insert() {
    int key, index, i;

    // Get the 4-digit Book ID from the user.
    printf("Enter 4-digit Book ID: ");
    scanf("%d", &key);

    // Calculate the hash index using modulo.
    index = key % SIZE;

    // Check all locations in the hash table.
    for (i = 0; i < SIZE; i++) {

        // If the location is empty, insert the Book ID.
        if (hash[index] == -1) {
            hash[index] = key;

            // Display the address where the book is inserted.
            printf("Book inserted at address %02d\n", index);
            return;
        }

        // If occupied, move to the next location.
        // This is called Linear Probing.
        index = (index + 1) % SIZE;
    }

    // If all locations are occupied, display overflow.
    printf("Hash Table Overflow!\n");
}

// SEARCH FUNCTION
void search() {
    int key, index, i;

    // Get the Book ID to search.
    printf("Enter Book ID to search: ");
    scanf("%d", &key);

    // Calculate the initial hash index.
    index = key % SIZE;

    // Search through the hash table.
    for (i = 0; i < SIZE; i++) {

        // If the Book ID is found, display its address.
        if (hash[index] == key) {
            printf("Book found at address %02d\n", index);
            return;
        }

        // If an empty location is found, stop searching.
        if (hash[index] == -1) {
            break;
        }

        // Move to the next location.
        index = (index + 1) % SIZE;
    }

    // Display message if the Book ID is not found.
    printf("Book not found\n");
}

// DISPLAY FUNCTION
void display() {
    int i;

    // Print the table headings.
    printf("\nAddress\tBook ID\n");

    // Traverse all locations in the hash table.
    for (i = 0; i < SIZE; i++) {

        // If the location contains a Book ID, display it.
        if (hash[i] != -1) {
            printf("%02d\t%d\n", i, hash[i]);
        }

        // Otherwise, display Empty.
        else {
            printf("%02d\tEmpty\n", i);
        }
    }
}

// MAIN FUNCTION
int main() {
    int i, choice;

    // Initialize all hash table locations to -1.
    // -1 indicates that the location is empty.
    for (i = 0; i < SIZE; i++) {
        hash[i] = -1;
    }

    // Infinite loop to repeatedly display the menu.
    while (1) {

        // Display menu options.
        printf("\n1. Insert Book");
        printf("\n2. Search Book");
        printf("\n3. Display Hash Table");
        printf("\n4. Exit");

        // Get the user's choice.
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        // Execute the selected operation.
        switch (choice) {

            case 1:
                // Call insert function.
                insert();
                break;

            case 2:
                // Call search function.
                search();
                break;

            case 3:
                // Call display function.
                display();
                break;

            case 4:
                // Exit the program.
                return 0;

            default:
                // Handle invalid menu choices.
                printf("Invalid choice\n");
        }
    }
}
