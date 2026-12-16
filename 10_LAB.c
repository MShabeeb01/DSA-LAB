
#include <stdio.h>
// Includes standard input/output functions like printf() and scanf().

// Global adjacency matrix to store connections between 7 officers.
int graph[7][7] = {0};

// Visited array to track which officers have been visited.
int visited[7] = {0};

// DFS function: Performs Depth First Search.
void DFS(int v) {
    int i;

    // Mark the current officer as visited.
    visited[v] = 1;

    // Print the current officer number.
    // v + 1 is used because array indexing starts from 0.
    printf("%d ", v + 1);

    // Check all 7 officers for connections.
    for (i = 0; i < 7; i++) {

        // Check whether there is a connection
        // and whether the officer is not visited.
        if (graph[v][i] == 1 && !visited[i]) {

            // Recursively visit the connected officer.
            DFS(i);
        }
    }
}

int main() {

    // Stores the languages known by 7 officers.
    // 1 means the officer knows that language.
    // 0 means the officer does not know that language.
    int lang[7][4] = {
        {0, 0, 1, 0},
        {0, 0, 1, 1},
        {0, 0, 0, 1},
        {0, 1, 0, 1},
        {1, 1, 0, 0},
        {1, 0, 1, 0},
        {0, 1, 0, 0}
    };

    // Declare loop variables and starting officer.
    int i, j, k, start;

    // Create the adjacency matrix using language information.
    for (i = 0; i < 7; i++) {

        for (j = 0; j < 7; j++) {

            // An officer cannot be connected to themselves.
            if (i != j) {

                // Check all 4 languages.
                for (k = 0; k < 4; k++) {

                    // If both officers know the same language,
                    // create a connection between them.
                    if (lang[i][k] == 1 && lang[j][k] == 1) {
                        graph[i][j] = 1;
                    }
                }
            }
        }
    }

    // Display the adjacency matrix.
    printf("Adjacency Matrix:\n");

    for (i = 0; i < 7; i++) {

        for (j = 0; j < 7; j++) {

            // Print each element of the matrix.
            printf("%2d", graph[i][j]);
        }

        // Move to the next row.
        printf("\n");
    }

    // Ask the user to enter the starting officer.
    printf("\nEnter starting officer (1-7): ");
    scanf("%d", &start);

    // Validate the starting officer number.
    if (start < 1 || start > 7) {

        // Display error if the input is invalid.
        printf("Invalid officer number!\n");

    } else {

        // Display all reachable officers using DFS.
        printf("Reachable officers are: ");

        // Subtract 1 because array indexing starts from 0.
        DFS(start - 1);
    }

    return 0;
    // End the program successfully.
}
