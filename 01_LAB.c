#include <stdio.h>
#include <stdlib.h>

int *a = NULL, n = 0, i, pos, x, choice;

void insert()
{
    int count, j;

    printf("How many elements to insert: ");
    scanf("%d", &count);

    for (j = 0; j < count; j++)
    {
        printf("Enter position and Element to insert: ");
        scanf("%d%d", &pos, &x);

        a = (int *)realloc(a, (n + 1) * sizeof(int));

        for (i = n; i >= pos; i--)
        {
            a[i] = a[i - 1];
        }

        a[pos - 1] = x;
        n++;
    }
}

void delete()
{
    printf("Enter position to delete: ");
    scanf("%d", &pos);

    for (i = pos - 1; i < n - 1; i++)
    {
        a[i] = a[i + 1];
    }

    n--;

    if (n == 0)
    {
        free(a);
        a = NULL;
    }
    else
    {
        a = (int *)realloc(a, n * sizeof(int));
    }
}

void traverse()
{
    printf("Array: ");

    for (i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    printf("\n");
}

void search()
{
    printf("\nEnter element to Search: ");
    scanf("%d", &x);

    for (i = 0; i < n; i++)
    {
        if (a[i] == x)
        {
            printf("Found at position: %d\n", i + 1);
            break;
        }
    }

    if (i == n)
    {
        printf("Not Found\n");
    }
}

int main()
{
    while (1)
    {
        printf("\n--- Menu ---\n");
        printf("1. Insert element\n");
        printf("2. Delete element\n");
        printf("3. Traverse / Display array\n");
        printf("4. Search element\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insert();
                break;

            case 2:
                delete();
                break;

            case 3:
                traverse();
                break;

            case 4:
                search();
                break;

            case 5:
                free(a);
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
