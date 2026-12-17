// Includes standard input/output library for printf and scanf.
#include <stdio.h>
// Includes dynamic memory allocation (malloc) and exit() functions.
#include <stdlib.h>
// Includes math library for exponentiation function pow().
#include <math.h>

// Defines a node representing one term (coeff * x^x * y^y * z^z) in a circular linked list.
struct node {
    // Stores term coefficient and exponents of variables x, y, and z.
    int coeff, x, y, z;
    // Pointer to the next node in the circular linked list.
    struct node *next;
};

// Allocates and initializes a circular dummy header node pointing to itself.
struct node* create() {
    struct node *h = (struct node*)malloc(sizeof(struct node));
    h->next = h;
    return h;
}

// Inserts term (c, a, b, d) into list h, merging coefficients if (a, b, d) already exists.
void insert(struct node *h, int c, int a, int b, int d) {
    struct node *t = h->next, *n;
    // Search existing nodes for matching exponents (a, b, d).
    while (t != h) {
        if (t->x == a && t->y == b && t->z == d) {
            // Merge like terms in place and exit early.
            t->coeff += c;
            return;
        }
        t = t->next;
    }
    // Allocate and populate a new term node when no matching exponent tuple is found.
    n = (struct node*)malloc(sizeof(struct node));
    n->coeff = c;
    n->x = a;
    n->y = b;
    n->z = d;
    // Traverse to the current tail node right before header h.
    t = h;
    while (t->next != h) {
        t = t->next;
    }
    // Link the new node at the end and close the circular loop back to h.
    t->next = n;
    n->next = h;
}

// Prints all non-zero terms of the polynomial in list h.
void display(struct node *h) {
    struct node *t = h->next;
    while (t != h) {
        if (t->coeff != 0) {
            // Print coefficient with explicit sign (+ or -).
            printf("%+d", t->coeff);
            // Print only non-zero variable powers.
            if (t->x) printf("x^%d", t->x);
            if (t->y) printf("y^%d", t->y);
            if (t->z) printf("z^%d", t->z);
            printf(" ");
        }
        t = t->next;
    }
}

// Evaluates the polynomial at user-supplied (x, y, z) coordinates and prints the sum.
void evaluate(struct node *h) {
    struct node *t = h->next;
    int x, y, z;
    float sum = 0;
    printf("Enter x, y, z values: ");
    scanf("%d %d %d", &x, &y, &z);
    while (t != h) {
        // Accumulate coeff * (x^a) * (y^b) * (z^d) for each term.
        sum += t->coeff * pow(x, t->x) * pow(y, t->y) * pow(z, t->z);
        t = t->next;
    }
    printf("Result = %.2f\n", sum);
}

// Adds polynomials p1 and p2 into result list s, combining like terms via insert().
void add(struct node *p1, struct node *p2, struct node *s) {
    struct node *t;
    for (t = p1->next; t != p1; t = t->next) {
        insert(s, t->coeff, t->x, t->y, t->z);
    }
    for (t = p2->next; t != p2; t = t->next) {
        insert(s, t->coeff, t->x, t->y, t->z);
    }
}

// Reads n terms from the user and inserts each into polynomial list h.
void read(struct node *h) {
    int n, c, a, b, d, i;
    printf("Enter number of terms: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter coefficient and powers of x, y, z: ");
        scanf("%d %d %d %d", &c, &a, &b, &d);
        insert(h, c, a, b, d);
    }
}

// Runs the interactive menu for polynomial evaluation and addition.
int main() {
    struct node *p, *p1, *p2, *s;
    int ch;

    while (1) {
        printf("\n1. Evaluate Polynomial");
        printf("\n2. Add Two Polynomial");
        printf("\n3. Exit");
        printf("\nEnter Choice: ");
        scanf("%d", &ch);

        switch (ch) {
            // Option 1: Build a fixed multivariate polynomial and evaluate it.
            case 1:
                p = create();
                insert(p, 6, 2, 2, 1);
                insert(p, -4, 0, 1, 5);
                insert(p, 3, 3, 1, 1);
                insert(p, 2, 1, 5, 1);
                insert(p, -2, 1, 1, 3);
                printf("\nPolynomial: ");
                display(p);
                printf("\n");
                evaluate(p);
                break;

            // Option 2: Read two polynomials from input and display their sum.
            case 2:
                p1 = create();
                p2 = create();
                s = create();
                printf("\nEnter POLY1:\n");
                read(p1);
                printf("\nEnter POLY2:\n");
                read(p2);
                add(p1, p2, s);
                printf("\nPOLY1: ");
                display(p1);
                printf("\nPOLY2: ");
                display(p2);
                printf("\nPOLYSUM: ");
                display(s);
                printf("\n");
                break;

            // Option 3: Terminate the program immediately.
            case 3:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
