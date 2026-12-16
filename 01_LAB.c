```c
#include <stdio.h>
#include <stdlib.h>

void insert(int *a, int *n)
{
    int pos, x, i;

    printf("Enter position and element to insert: ");
    scanf("%d%d", &pos, &x);

    *a = (int *)realloc(*a, (*n + 1) * sizeof(int));

    for (i = *n; i >= pos; i--)
    {
        (*a)[i] = (*a)[i - 1];
    }

    (*a)[pos - 1] = x;
    (*n)++;
}

void delete(int *a, int *n)
{
    int pos, i;

    printf("Enter position to delete: ");
    scanf("%d", &pos);

    for (i = pos - 1; i < *n - 1; i++)
    {
        (*a)[i] = (*a)[i + 1];
    }

    (*n)--;

    *a = (int *)realloc(*a, *n * sizeof(int));
}

void traverse(int a[], int n)
{
    int i;

    printf("Array: ");

    for (i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }

    printf("\n");
}

void search(int a[], int n)
{
    int x, i;

    printf("Enter element to search: ");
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
    int *a, n, i, choice;

    printf("Enter Size: ");
    scanf("%d", &n);

    a = (int *)malloc(n * sizeof(int));

    printf("Enter %d elements: ", n);

    for (i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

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
                insert(&a, &n);
                break;

            case 2:
                delete(&a, &n);
                break;

            case 3:
                traverse(a, n);
                break;

            case 4:
                search(a, n);
                break;

            case 5:
                free(a);
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
```
