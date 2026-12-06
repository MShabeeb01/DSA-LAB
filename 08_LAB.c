#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct node {
    int coeff, x, y, z;
    struct node *next;
};

struct node* create() {
    struct node *h = (struct node*)malloc(sizeof(struct node));
    h->next = h;
    return h;
}

void insert(struct node *h, int c, int a, int b, int d) {
    struct node *t = h->next, *n;
    while (t != h) {
        if (t->x == a && t->y == b && t->z == d) {
            t->coeff += c;
            return;
        }
        t = t->next;
    }
    n = (struct node*)malloc(sizeof(struct node));
    n->coeff = c;
    n->x = a;
    n->y = b;
    n->z = d;
    t = h;
    while (t->next != h) {
        t = t->next;
    }
    t->next = n;
    n->next = h;
}

void display(struct node *h) {
    struct node *t = h->next;
    while (t != h) {
        if (t->coeff != 0) {
            printf("%+d", t->coeff);
            if (t->x) printf("x^%d", t->x);
            if (t->y) printf("y^%d", t->y);
            if (t->z) printf("z^%d", t->z);
            printf(" ");
        }
        t = t->next;
    }
}

void evaluate(struct node *h) {
    struct node *t = h->next;
    int x, y, z;
    float sum = 0;
    printf("Enter x, y, z values: ");
    scanf("%d %d %d", &x, &y, &z);
    while (t != h) {
        sum += t->coeff * pow(x, t->x) * pow(y, t->y) * pow(z, t->z);
        t = t->next;
    }
    printf("Result = %.2f\n", sum);
}

void add(struct node *p1, struct node *p2, struct node *s) {
    struct node *t;
    for (t = p1->next; t != p1; t = t->next) {
        insert(s, t->coeff, t->x, t->y, t->z);
    }
    for (t = p2->next; t != p2; t = t->next) {
        insert(s, t->coeff, t->x, t->y, t->z);
    }
}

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

            case 3:
                exit(0);

            default:
                printf("Invalid choice\n");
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
//   -> Includes dynamic memory allocation (malloc) and exit() functions.
// -------------------------------------------------------
// #include <math.h>
//   -> Includes math library for exponentiation function pow().
// -------------------------------------------------------
// struct node {
//   -> Starts definition of a multivariate polynomial term node structure named node.
// -------------------------------------------------------
//     int coeff, x, y, z;
//       -> Stores term coefficient (coeff) and exponents of variables x, y, and z.
// -------------------------------------------------------
//     struct node *next;
//       -> Pointer to next node in the circular linked list with header node.
// -------------------------------------------------------
// };
//   -> Ends struct node definition.
// -------------------------------------------------------
// struct node* create() {
//   -> Allocates and initializes a circular header node pointing to itself.
// -------------------------------------------------------
//     struct node *h = (struct node*)malloc(sizeof(struct node));
//       -> Dynamically allocates memory for header node h on the heap.
// -------------------------------------------------------
//     h->next = h;
//       -> Links header node's next to itself to form an empty circular list.
// -------------------------------------------------------
//     return h;
//       -> Returns pointer to header node h.
// -------------------------------------------------------
// }
//   -> Closes create() function.
// -------------------------------------------------------
// void insert(struct node *h, int c, int a, int b, int d) {
//   -> Inserts term (c * x^a * y^b * z^d) into circular list with header h, combining like terms.
// -------------------------------------------------------
//     struct node *t = h->next, *n;
//       -> Initializes traversal pointer t at first real term (h->next) and declares new node pointer n.
// -------------------------------------------------------
//     while (t != h) {
//       -> Loops through existing terms until wrapping back to header node h.
// -------------------------------------------------------
//         if (t->x == a && t->y == b && t->z == d) {
//           -> Checks if an existing node already has identical exponents (a, b, d).
// -------------------------------------------------------
//             t->coeff += c;
//               -> Adds incoming coefficient c to existing term's coefficient.
// -------------------------------------------------------
//             return;
//               -> Returns early since like term was merged without creating a new node.
// -------------------------------------------------------
//         }
//           -> Closes like-term check block.
// -------------------------------------------------------
//         t = t->next;
//           -> Advances traversal pointer t to next term node.
// -------------------------------------------------------
//     }
//       -> Closes search while loop.
// -------------------------------------------------------
//     n = (struct node*)malloc(sizeof(struct node));
//       -> Allocates memory for a new term node n on the heap.
// -------------------------------------------------------
//     n->coeff = c;
//       -> Stores coefficient c in new node.
// -------------------------------------------------------
//     n->x = a;
//       -> Stores exponent a of x in new node.
// -------------------------------------------------------
//     n->y = b;
//       -> Stores exponent b of y in new node.
// -------------------------------------------------------
//     n->z = d;
//       -> Stores exponent d of z in new node.
// -------------------------------------------------------
//     t = h;
//       -> Resets traversal pointer t to header node h to find tail of list.
// -------------------------------------------------------
//     while (t->next != h) {
//       -> Advances t until t->next points back to header h.
// -------------------------------------------------------
//         t = t->next;
//           -> Moves t to next node.
// -------------------------------------------------------
//     }
//       -> Closes tail-finding loop.
// -------------------------------------------------------
//     t->next = n;
//       -> Links current last node to new node n.
// -------------------------------------------------------
//     n->next = h;
//       -> Links new node n back to header h to maintain circular structure.
// -------------------------------------------------------
// }
//   -> Closes insert() function.
// -------------------------------------------------------
// void display(struct node *h) {
//   -> Prints all non-zero terms of the polynomial represented by circular list with header h.
// -------------------------------------------------------
//     struct node *t = h->next;
//       -> Starts traversal at first term node h->next.
// -------------------------------------------------------
//     while (t != h) {
//       -> Iterates through all terms until returning to header h.
// -------------------------------------------------------
//         if (t->coeff != 0) {
//           -> Skips terms whose coefficient is 0.
// -------------------------------------------------------
//             printf("%+d", t->coeff);
//               -> Prints coefficient with explicit sign (+ or -).
// -------------------------------------------------------
//             if (t->x) printf("x^%d", t->x);
//               -> Prints x^exponent if exponent x is non-zero.
// -------------------------------------------------------
//             if (t->y) printf("y^%d", t->y);
//               -> Prints y^exponent if exponent y is non-zero.
// -------------------------------------------------------
//             if (t->z) printf("z^%d", t->z);
//               -> Prints z^exponent if exponent z is non-zero.
// -------------------------------------------------------
//             printf(" ");
//               -> Prints a trailing space after each term.
// -------------------------------------------------------
//         }
//           -> Closes non-zero coefficient if block.
// -------------------------------------------------------
//         t = t->next;
//           -> Moves t to next term node.
// -------------------------------------------------------
//     }
//       -> Closes display while loop.
// -------------------------------------------------------
// }
//   -> Closes display() function.
// -------------------------------------------------------
// void evaluate(struct node *h) {
//   -> Evaluates polynomial at user-given (x, y, z) values and prints total sum.
// -------------------------------------------------------
//     struct node *t = h->next;
//       -> Starts traversal at first term node h->next.
// -------------------------------------------------------
//     int x, y, z;
//       -> Declares integer variables x, y, z for evaluation point coordinates.
// -------------------------------------------------------
//     float sum = 0;
//       -> Initializes floating-point accumulator sum to 0.
// -------------------------------------------------------
//     printf("Enter x, y, z values: ");
//       -> Prompts user to enter values for x, y, and z.
// -------------------------------------------------------
//     scanf("%d %d %d", &x, &y, &z);
//       -> Reads integer coordinates x, y, and z from input.
// -------------------------------------------------------
//     while (t != h) {
//       -> Loops through every term node in circular list.
// -------------------------------------------------------
//         sum += t->coeff * pow(x, t->x) * pow(y, t->y) * pow(z, t->z);
//           -> Computes coeff * (x^t->x) * (y^t->y) * (z^t->z) and adds to sum.
// -------------------------------------------------------
//         t = t->next;
//           -> Advances t to next term node.
// -------------------------------------------------------
//     }
//       -> Closes evaluation while loop.
// -------------------------------------------------------
//     printf("Result = %.2f\n", sum);
//       -> Prints evaluated polynomial result rounded to 2 decimal places.
// -------------------------------------------------------
// }
//   -> Closes evaluate() function.
// -------------------------------------------------------
// void add(struct node *p1, struct node *p2, struct node *s) {
//   -> Adds two polynomials p1 and p2 into result polynomial s (with header s).
// -------------------------------------------------------
//     struct node *t;
//       -> Declares traversal pointer t.
// -------------------------------------------------------
//     for (t = p1->next; t != p1; t = t->next) {
//       -> Loops through all terms of first polynomial p1.
// -------------------------------------------------------
//         insert(s, t->coeff, t->x, t->y, t->z);
//           -> Inserts each term of p1 into sum polynomial s.
// -------------------------------------------------------
//     }
//       -> Closes p1 traversal loop.
// -------------------------------------------------------
//     for (t = p2->next; t != p2; t = t->next) {
//       -> Loops through all terms of second polynomial p2.
// -------------------------------------------------------
//         insert(s, t->coeff, t->x, t->y, t->z);
//           -> Inserts each term of p2 into s (combining like terms automatically).
// -------------------------------------------------------
//     }
//       -> Closes p2 traversal loop.
// -------------------------------------------------------
// }
//   -> Closes add() function.
// -------------------------------------------------------
// void read(struct node *h) {
//   -> Reads n terms from user and inserts each into polynomial list with header h.
// -------------------------------------------------------
//     int n, c, a, b, d, i;
//       -> Declares term count n, coefficient c, exponents a, b, d, and loop counter i.
// -------------------------------------------------------
//     printf("Enter number of terms: ");
//       -> Prompts user for number of terms n.
// -------------------------------------------------------
//     scanf("%d", &n);
//       -> Reads n.
// -------------------------------------------------------
//     for (i = 0; i < n; i++) {
//       -> Loops n times to read each term.
// -------------------------------------------------------
//         printf("Enter coefficient and powers of x, y, z: ");
//           -> Prompts user for coefficient and powers of x, y, z.
// -------------------------------------------------------
//         scanf("%d %d %d %d", &c, &a, &b, &d);
//           -> Reads c, a, b, and d into local variables.
// -------------------------------------------------------
//         insert(h, c, a, b, d);
//           -> Inserts term into polynomial list h.
// -------------------------------------------------------
//     }
//       -> Closes term input loop.
// -------------------------------------------------------
// }
//   -> Closes read() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where execution begins.
// -------------------------------------------------------
//     struct node *p, *p1, *p2, *s;
//       -> Declares circular list header pointers for single polynomial p and sum p1 + p2 = s.
// -------------------------------------------------------
//     int ch;
//       -> Declares integer variable ch for menu selection.
// -------------------------------------------------------
//     while (1) {
//       -> Starts infinite menu loop until user chooses Exit (3).
// -------------------------------------------------------
//         printf("\n1. Evaluate Polynomial");
//           -> Prints menu option 1.
// -------------------------------------------------------
//         printf("\n2. Add Two Polynomial");
//           -> Prints menu option 2.
// -------------------------------------------------------
//         printf("\n3. Exit");
//           -> Prints menu option 3.
// -------------------------------------------------------
//         printf("\nEnter Choice: ");
//           -> Prompts user for menu choice.
// -------------------------------------------------------
//         scanf("%d", &ch);
//           -> Reads choice into ch.
// -------------------------------------------------------
//         switch (ch) {
//           -> Branches based on choice ch.
// -------------------------------------------------------
//             case 1:
//               -> Handles choice 1 (Evaluate preset multivariate polynomial).
// -------------------------------------------------------
//                 p = create();
//                   -> Creates circular header node for polynomial p.
// -------------------------------------------------------
//                 insert(p, 6, 2, 2, 1);
//                   -> Inserts term +6x^2y^2z^1.
// -------------------------------------------------------
//                 insert(p, -4, 0, 1, 5);
//                   -> Inserts term -4y^1z^5.
// -------------------------------------------------------
//                 insert(p, 3, 3, 1, 1);
//                   -> Inserts term +3x^3y^1z^1.
// -------------------------------------------------------
//                 insert(p, 2, 1, 5, 1);
//                   -> Inserts term +2x^1y^5z^1.
// -------------------------------------------------------
//                 insert(p, -2, 1, 1, 3);
//                   -> Inserts term -2x^1y^1z^3.
// -------------------------------------------------------
//                 printf("\nPolynomial: ");
//                   -> Prints label before displaying polynomial.
// -------------------------------------------------------
//                 display(p);
//                   -> Displays polynomial p.
// -------------------------------------------------------
//                 printf("\n");
//                   -> Prints newline after polynomial display.
// -------------------------------------------------------
//                 evaluate(p);
//                   -> Prompts for (x, y, z) and evaluates polynomial p.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 2:
//               -> Handles choice 2 (Read and add two polynomials).
// -------------------------------------------------------
//                 p1 = create();
//                   -> Creates header node for first polynomial p1.
// -------------------------------------------------------
//                 p2 = create();
//                   -> Creates header node for second polynomial p2.
// -------------------------------------------------------
//                 s = create();
//                   -> Creates header node for resultant sum polynomial s.
// -------------------------------------------------------
//                 printf("\nEnter POLY1:\n");
//                   -> Prints prompt header for POLY1.
// -------------------------------------------------------
//                 read(p1);
//                   -> Reads terms into POLY1.
// -------------------------------------------------------
//                 printf("\nEnter POLY2:\n");
//                   -> Prints prompt header for POLY2.
// -------------------------------------------------------
//                 read(p2);
//                   -> Reads terms into POLY2.
// -------------------------------------------------------
//                 add(p1, p2, s);
//                   -> Adds POLY1 and POLY2 into POLYSUM s.
// -------------------------------------------------------
//                 printf("\nPOLY1: ");
//                   -> Prints POLY1 label.
// -------------------------------------------------------
//                 display(p1);
//                   -> Displays POLY1.
// -------------------------------------------------------
//                 printf("\nPOLY2: ");
//                   -> Prints POLY2 label.
// -------------------------------------------------------
//                 display(p2);
//                   -> Displays POLY2.
// -------------------------------------------------------
//                 printf("\nPOLYSUM: ");
//                   -> Prints POLYSUM label.
// -------------------------------------------------------
//                 display(s);
//                   -> Displays resultant sum polynomial s.
// -------------------------------------------------------
//                 printf("\n");
//                   -> Prints newline after POLYSUM display.
// -------------------------------------------------------
//                 break;
//                   -> Exits switch back to while (1).
// -------------------------------------------------------
//             case 3:
//               -> Handles choice 3 (Exit).
// -------------------------------------------------------
//                 exit(0);
//                   -> Terminates program immediately with status 0.
// -------------------------------------------------------
//             default:
//               -> Handles any choice outside 1..3.
// -------------------------------------------------------
//                 printf("Invalid choice\n");
//                   -> Prints invalid choice error message.
// -------------------------------------------------------
//         }
//           -> Closes switch block.
// -------------------------------------------------------
//     }
//       -> Closes infinite while (1) loop.
// -------------------------------------------------------
//     return 0;
//       -> Returns 0 from main().
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program represents multivariate polynomials in three variables (x, y, z)
// using circular linked lists with a dummy header node (`h->next = h` when empty):
//
// - create(): Allocates a header node and points `h->next = h`.
// - insert(): Searches existing terms for matching `(x, y, z)` powers; if found,
//   adds `c` to `t->coeff`; otherwise allocates a new node and appends it before `h`.
// - display(): Traverses `h->next` until `h` and prints each non-zero term with
//   its sign and non-zero variable powers (`x^a`, `y^b`, `z^d`).
// - evaluate(): Reads `(x, y, z)` and accumulates `coeff * x^a * y^b * z^d` across
//   all terms into `sum`.
// - add(): Inserts all terms of `p1` and `p2` into `s`, automatically combining
//   like terms via `insert()`.
// - read(): Reads `n` terms `(c, a, b, d)` from the user and inserts them into `h`.
// - main(): Menu-driven loop (`1: Evaluate Polynomial`, `2: Add Two Polynomial`,
//   `3: Exit`).

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Run:
//   Op 1: Choice 2 (Add Two Polynomial)
//         POLY1: n = 2 terms -> (3, 1, 2, 0) [3x^1y^2] and (2, 0, 1, 1) [2y^1z^1]
//         POLY2: n = 2 terms -> (4, 1, 2, 0) [4x^1y^2] and (5, 2, 0, 1) [5x^2z^1]
//         Resulting POLYSUM s: 7x^1y^2 +2y^1z^1 +5x^2z^1
//   Op 2: Choice 3 (Exit)
//
// --------------------------------------------------------------------------------
// STEP 1: Create Header Nodes p1, p2, s
// --------------------------------------------------------------------------------
// Vars: p1 = [H1] | p2 = [H2] | s = [HS] | ch = 2
//
// Circular Header List (empty):
//   +------+      +------+      +------+
//   |  H1  |--+   |  H2  |--+   |  HS  |--+
//   +------+  |   +------+  |   +------+  |
//     ^-------+     ^-------+     ^-------+
//
// --------------------------------------------------------------------------------
// STEP 2: read(p1) -> Insert (3, 1, 2, 0) and (2, 0, 1, 1)
// --------------------------------------------------------------------------------
// - Term 1 (3, 1, 2, 0): no match -> node N1a appended after H1, N1a->next = H1.
// - Term 2 (2, 0, 1, 1): no match -> node N1b appended after N1a, N1b->next = H1.
// Vars: n = 2 | i = 2 | p1->next = [N1a]
//
// POLY1 Circular List:
//   +----+     +-------------+     +-------------+
//   | H1 |---->| coeff: +3   |---->| coeff: +2   |--+
//   +----+     | x:1, y:2, z:0 |     | x:0, y:1, z:1 |  |
//     ^        +-------------+     +-------------+  |
//     +---------------------------------------------+
//
// --------------------------------------------------------------------------------
// STEP 3: read(p2) -> Insert (4, 1, 2, 0) and (5, 2, 0, 1)
// --------------------------------------------------------------------------------
// - Term 1 (4, 1, 2, 0): node N2a appended after H2.
// - Term 2 (5, 2, 0, 1): node N2b appended after N2a.
// Vars: n = 2 | i = 2 | p2->next = [N2a]
//
// POLY2 Circular List:
//   +----+     +-------------+     +-------------+
//   | H2 |---->| coeff: +4   |---->| coeff: +5   |--+
//   +----+     | x:1, y:2, z:0 |     | x:2, y:0, z:1 |  |
//     ^        +-------------+     +-------------+  |
//     +---------------------------------------------+
//
// --------------------------------------------------------------------------------
// STEP 4: add(p1, p2, s) -> Merge Terms into s
// --------------------------------------------------------------------------------
// - From p1:
//     * (3, 1, 2, 0) -> inserted as [S1: +3, x^1y^2].
//     * (2, 0, 1, 1) -> inserted as [S2: +2, y^1z^1].
// - From p2:
//     * (4, 1, 2, 0) -> matches [S1] powers (1, 2, 0)! S1->coeff becomes 3 + 4 = 7.
//     * (5, 2, 0, 1) -> new powers (2, 0, 1) -> inserted as [S3: +5, x^2z^1].
// Vars: ch = 2 | s->next = [S1]
//
// POLYSUM Circular List (s):
//   +----+     +-------------+     +-------------+     +-------------+
//   | HS |---->| coeff: +7   |---->| coeff: +2   |---->| coeff: +5   |--+
//   +----+     | x:1, y:2, z:0 |     | x:0, y:1, z:1 |     | x:2, y:0, z:1 |  |
//     ^        +-------------+     +-------------+     +-------------+  |
//     +-----------------------------------------------------------------+
//
// --------------------------------------------------------------------------------
// STEP 5: display(s) & Choice 3 (Exit)
// --------------------------------------------------------------------------------
// - display(s) prints: +7x^1y^2 +2y^1z^1 +5x^2z^1
// - Choice 3 calls exit(0) and terminates the program.
// Vars: ch = 3
//
// Program Status: [ Terminated via exit(0) with status 0 ]
