#include <stdio.h>
#include <ctype.h>
#include <math.h>

char stack[20];
int top = -1;

void push(char x) {
    stack[++top] = x;
}

char pop() {
    return stack[top--];
}

int priority(char x) {
    if (x == '(') return 0;
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/') return 2;
    if (x == '^') return 3;
    return -1;
}

int evaluate(char postfix[]) {
    int valStack[20];
    int vTop = -1;
    int values[26] = {0};
    int asked[26] = {0};

    for (int i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];

        if (isdigit(ch)) {
            valStack[++vTop] = ch - '0';
        } else if (isalpha(ch)) {
            int idx = toupper(ch) - 'A';
            if (!asked[idx]) {
                printf("Enter value for %c: ", ch);
                scanf("%d", &values[idx]);
                asked[idx] = 1;
            }
            valStack[++vTop] = values[idx];
        } else {
            int b = valStack[vTop--];
            int a = valStack[vTop--];
            int res = 0;

            switch (ch) {
                case '+': res = a + b; break;
                case '-': res = a - b; break;
                case '*': res = a * b; break;
                case '/': res = a / b; break;
                case '^': res = (int)pow(a, b); break;
            }
            valStack[++vTop] = res;
        }
    }

    return valStack[vTop];
}

int main() {
    char infix[20], postfix[20], ch;
    int i, j = 0;

    printf("Enter infix: ");
    scanf("%s", infix);

    for (i = 0; infix[i] != '\0'; i++) {
        ch = infix[i];
        if (isalnum(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (stack[top] != '(') {
                postfix[j++] = pop();
            }
            pop();
        } else {
            while (top != -1 && priority(stack[top]) >= priority(ch)) {
                postfix[j++] = pop();
            }
            push(ch);
        }
    }

    while (top != -1) {
        postfix[j++] = pop();
    }
    postfix[j] = '\0';

    printf("Postfix: %s\n", postfix);

    char choice;
    printf("Do you want to evaluate? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        int result = evaluate(postfix);
        printf("Evaluated Result: %d\n", result);
    }

    return 0;
}

// ================================================================================
// 1. LINE-BY-LINE EXPLANATION
// ================================================================================

// #include <stdio.h>
//   -> Includes standard input/output library for printf and scanf.
// -------------------------------------------------------
// #include <ctype.h>
//   -> Includes character classification/conversion functions (isalnum, isdigit, isalpha, toupper).
// -------------------------------------------------------
// #include <math.h>
//   -> Includes math library for exponentiation function pow().
// -------------------------------------------------------
// char stack[20];
//   -> Declares global character stack of size 20 to hold operators and parentheses during conversion.
// -------------------------------------------------------
// int top = -1;
//   -> Initializes operator stack top index to -1 (stack starts empty).
// -------------------------------------------------------
// void push(char x) {
//   -> Defines push() function to place operator/parenthesis x onto operator stack.
// -------------------------------------------------------
//     stack[++top] = x;
//       -> Pre-increments top and stores character x at stack[top].
// -------------------------------------------------------
// }
//   -> Closes push() function.
// -------------------------------------------------------
// char pop() {
//   -> Defines pop() function to remove and return the top character from operator stack.
// -------------------------------------------------------
//     return stack[top--];
//       -> Returns stack[top] and then post-decrements top.
// -------------------------------------------------------
// }
//   -> Closes pop() function.
// -------------------------------------------------------
// int priority(char x) {
//   -> Defines operator precedence helper returning higher integer for higher priority.
// -------------------------------------------------------
//     if (x == '(') return 0;
//       -> Assigns lowest precedence (0) to '(' so operators can be pushed on top of it.
// -------------------------------------------------------
//     if (x == '+' || x == '-') return 1;
//       -> Assigns precedence 1 to addition '+' and subtraction '-'.
// -------------------------------------------------------
//     if (x == '*' || x == '/') return 2;
//       -> Assigns precedence 2 to multiplication '*' and division '/'.
// -------------------------------------------------------
//     if (x == '^') return 3;
//       -> Assigns highest precedence (3) to exponentiation '^'.
// -------------------------------------------------------
//     return -1;
//       -> Returns -1 for any unrecognized character.
// -------------------------------------------------------
// }
//   -> Closes priority() function.
// -------------------------------------------------------
// int evaluate(char postfix[]) {
//   -> Defines evaluate() function to compute the integer value of a postfix expression.
// -------------------------------------------------------
//     int valStack[20];
//       -> Declares integer operand stack of size 20 for evaluation.
// -------------------------------------------------------
//     int vTop = -1;
//       -> Initializes operand stack top index to -1 (empty).
// -------------------------------------------------------
//     int values[26] = {0};
//       -> Declares array of 26 ints to cache user-entered numeric values for letters A-Z.
// -------------------------------------------------------
//     int asked[26] = {0};
//       -> Declares flag array of 26 ints to track whether letter A-Z has already been prompted.
// -------------------------------------------------------
//     for (int i = 0; postfix[i] != '\0'; i++) {
//       -> Loops through postfix expression character by character until '\0'.
// -------------------------------------------------------
//         char ch = postfix[i];
//           -> Reads current postfix character into ch.
// -------------------------------------------------------
//         if (isdigit(ch)) {
//           -> Checks if ch is an ASCII digit ('0'..'9').
// -------------------------------------------------------
//             valStack[++vTop] = ch - '0';
//               -> Converts digit char to int (ch - '0') and pushes onto valStack.
// -------------------------------------------------------
//         } else if (isalpha(ch)) {
//           -> Checks if ch is an alphabetic letter ('A'..'Z' or 'a'..'z').
// -------------------------------------------------------
//             int idx = toupper(ch) - 'A';
//               -> Maps letter (case-insensitively) to index 0..25 in values/asked arrays.
// -------------------------------------------------------
//             if (!asked[idx]) {
//               -> Checks if user has not yet provided a value for this letter.
// -------------------------------------------------------
//                 printf("Enter value for %c: ", ch);
//                   -> Prompts user for integer value of variable ch.
// -------------------------------------------------------
//                 scanf("%d", &values[idx]);
//                   -> Reads integer value and caches it in values[idx].
// -------------------------------------------------------
//                 asked[idx] = 1;
//                   -> Marks this letter as already asked so repeated occurrences reuse values[idx].
// -------------------------------------------------------
//             }
//               -> Closes if (!asked[idx]) block.
// -------------------------------------------------------
//             valStack[++vTop] = values[idx];
//               -> Pushes the letter's integer value onto valStack.
// -------------------------------------------------------
//         } else {
//           -> Handles operator characters (+, -, *, /, ^).
// -------------------------------------------------------
//             int b = valStack[vTop--];
//               -> Pops right operand b first (LIFO order).
// -------------------------------------------------------
//             int a = valStack[vTop--];
//               -> Pops left operand a second (LIFO order).
// -------------------------------------------------------
//             int res = 0;
//               -> Initializes result variable res to 0.
// -------------------------------------------------------
//             switch (ch) {
//               -> Selects arithmetic operation matching operator ch.
// -------------------------------------------------------
//                 case '+': res = a + b; break;
//                   -> Computes sum a + b and breaks out of switch.
// -------------------------------------------------------
//                 case '-': res = a - b; break;
//                   -> Computes difference a - b and breaks out of switch.
// -------------------------------------------------------
//                 case '*': res = a * b; break;
//                   -> Computes product a * b and breaks out of switch.
// -------------------------------------------------------
//                 case '/': res = a / b; break;
//                   -> Computes integer quotient a / b and breaks out of switch.
// -------------------------------------------------------
//                 case '^': res = (int)pow(a, b); break;
//                   -> Computes power a^b via pow(), casts to int, and breaks out of switch.
// -------------------------------------------------------
//             }
//               -> Closes switch statement.
// -------------------------------------------------------
//             valStack[++vTop] = res;
//               -> Pushes computed result res back onto valStack.
// -------------------------------------------------------
//         }
//           -> Closes if-else chain in evaluate().
// -------------------------------------------------------
//     }
//       -> Closes for loop in evaluate().
// -------------------------------------------------------
//     return valStack[vTop];
//       -> Returns final evaluated result sitting at top of valStack.
// -------------------------------------------------------
// }
//   -> Closes evaluate() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where program execution begins.
// -------------------------------------------------------
//     char infix[20], postfix[20], ch;
//       -> Declares infix input buffer, postfix output buffer, and current char ch.
// -------------------------------------------------------
//     int i, j = 0;
//       -> Declares infix scan index i and postfix write index j (initialized to 0).
// -------------------------------------------------------
//     printf("Enter infix: ");
//       -> Prompts user to enter an infix expression string.
// -------------------------------------------------------
//     scanf("%s", infix);
//       -> Reads infix expression string (without spaces) into infix.
// -------------------------------------------------------
//     for (i = 0; infix[i] != '\0'; i++) {
//       -> Scans every character of infix from index 0 until '\0'.
// -------------------------------------------------------
//         ch = infix[i];
//           -> Stores current infix character in ch.
// -------------------------------------------------------
//         if (isalnum(ch)) {
//           -> Checks if ch is an alphanumeric operand (letter or digit).
// -------------------------------------------------------
//             postfix[j++] = ch;
//               -> Appends operand ch directly to postfix and increments j.
// -------------------------------------------------------
//         } else if (ch == '(') {
//           -> Checks if ch is an opening parenthesis '('.
// -------------------------------------------------------
//             push(ch);
//               -> Pushes '(' onto operator stack.
// -------------------------------------------------------
//         } else if (ch == ')') {
//           -> Checks if ch is a closing parenthesis ')'.
// -------------------------------------------------------
//             while (stack[top] != '(') {
//               -> Pops operators into postfix until '(' is found at stack top.
// -------------------------------------------------------
//                 postfix[j++] = pop();
//                   -> Appends popped operator to postfix and increments j.
// -------------------------------------------------------
//             }
//               -> Closes while loop waiting for '('.
// -------------------------------------------------------
//             pop();
//               -> Discards the matching '(' from operator stack without adding to postfix.
// -------------------------------------------------------
//         } else {
//           -> Handles operator characters (+, -, *, /, ^).
// -------------------------------------------------------
//             while (top != -1 && priority(stack[top]) >= priority(ch)) {
//               -> Pops higher or equal precedence operators already on stack before pushing ch.
// -------------------------------------------------------
//                 postfix[j++] = pop();
//                   -> Appends popped operator to postfix and increments j.
// -------------------------------------------------------
//             }
//               -> Closes precedence pop while loop.
// -------------------------------------------------------
//             push(ch);
//               -> Pushes current operator ch onto operator stack.
// -------------------------------------------------------
//         }
//           -> Closes if-else chain inside infix scan loop.
// -------------------------------------------------------
//     }
//       -> Closes infix scan for loop.
// -------------------------------------------------------
//     while (top != -1) {
//       -> Drains any remaining operators left on stack after infix ends.
// -------------------------------------------------------
//         postfix[j++] = pop();
//           -> Appends each remaining operator to postfix and increments j.
// -------------------------------------------------------
//     }
//       -> Closes remaining-operator while loop.
// -------------------------------------------------------
//     postfix[j] = '\0';
//       -> Null-terminates postfix string at index j.
// -------------------------------------------------------
//     printf("Postfix: %s\n", postfix);
//       -> Prints converted postfix expression.
// -------------------------------------------------------
//     char choice;
//       -> Declares char variable choice for optional evaluation prompt.
// -------------------------------------------------------
//     printf("Do you want to evaluate? (y/n): ");
//       -> Asks user whether to evaluate the postfix expression.
// -------------------------------------------------------
//     scanf(" %c", &choice);
//       -> Reads user's single-char choice (skipping leading whitespace/newline).
// -------------------------------------------------------
//     if (choice == 'y' || choice == 'Y') {
//       -> Checks if user answered 'y' or 'Y'.
// -------------------------------------------------------
//         int result = evaluate(postfix);
//           -> Calls evaluate(postfix) and stores result in result.
// -------------------------------------------------------
//         printf("Evaluated Result: %d\n", result);
//           -> Prints final evaluated integer result.
// -------------------------------------------------------
//     }
//       -> Closes evaluation if block.
// -------------------------------------------------------
//     return 0;
//       -> Exits main() and ends program with status 0.
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program converts an infix arithmetic expression into a postfix
// expression using an operator stack and optionally evaluates the postfix
// expression using an operand stack (`valStack`):
//
// - push() / pop(): Manage the global operator stack `stack[20]` with index `top`.
// - priority(): Ranks precedence as '(' = 0, '+'/'-' = 1, '*'/'/' = 2, '^' = 3.
// - Infix-to-Postfix (in main):
//   * Operands (isalnum): Written directly to `postfix[j++]`.
//   * '(': Pushed onto operator stack.
//   * ')': Pops and appends operators until '(', then pops '(' away.
//   * Operators (+,-,*,/,^): Pops operators with priority >= current operator,
//     then pushes current operator; drains remaining operators at end.
// - evaluate(postfix): Scans `postfix` with `valStack`:
//   * Digits: Converted via `ch - '0'` and pushed.
//   * Letters: Prompts user once (tracked via `asked[idx]`), stores in `values[idx]`,
//     and pushes onto `valStack`.
//   * Operators: Pops `b` then `a`, applies operation, and pushes result.

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Input:
//   infix  = "2+3*4"
//   choice = 'y'
//
// --------------------------------------------------------------------------------
// STEP 1: Initial State Before Infix-to-Postfix Loop
// --------------------------------------------------------------------------------
// Vars: i = 0 | j = 0 | top = -1 | infix = "2+3*4"
//
// infix:
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//         +-------+-------+-------+-------+-------+
// infix:  |  '2'  |  '+'  |  '3'  |  '*'  |  '4'  |
//         +-------+-------+-------+-------+-------+
//
// Operator stack (top = -1, empty) & postfix (j = 0):
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//         +-------+-------+-------+-------+-------+
// stack:  | empty | empty | empty | empty | empty |   (top = -1)
//         +-------+-------+-------+-------+-------+
// postfix:| [???] | [???] | [???] | [???] | [???] |   (j = 0)
//         +-------+-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 2: Infix Scan i = 0, ch = '2' (isalnum -> true)
// --------------------------------------------------------------------------------
// - postfix[0] = '2', j becomes 1.
// Vars: i = 0 | ch = '2' | j = 1 | top = -1
//
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//         +-------+-------+-------+-------+-------+
// stack:  | empty | empty | empty | empty | empty |   (top = -1)
//         +-------+-------+-------+-------+-------+
// postfix:|  '2'  | [???] | [???] | [???] | [???] |   (j = 1)
//         +-------+-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 3: Infix Scan i = 1, ch = '+' (Operator, priority('+') = 1)
// --------------------------------------------------------------------------------
// - top == -1 -> while condition false.
// - push('+') -> top becomes 0, stack[0] = '+'.
// Vars: i = 1 | ch = '+' | j = 1 | top = 0
//
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//         +-------+-------+-------+-------+-------+
// stack:  |  '+'  | empty | empty | empty | empty |   (top = 0)
//         +-------+-------+-------+-------+-------+
// postfix:|  '2'  | [???] | [???] | [???] | [???] |   (j = 1)
//         +-------+-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 4: Infix Scan i = 2, ch = '3' (isalnum -> true)
// --------------------------------------------------------------------------------
// - postfix[1] = '3', j becomes 2.
// Vars: i = 2 | ch = '3' | j = 2 | top = 0
//
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//         +-------+-------+-------+-------+-------+
// stack:  |  '+'  | empty | empty | empty | empty |   (top = 0)
//         +-------+-------+-------+-------+-------+
// postfix:|  '2'  |  '3'  | [???] | [???] | [???] |   (j = 2)
//         +-------+-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 5: Infix Scan i = 3, ch = '*' (Operator, priority('*') = 2)
// --------------------------------------------------------------------------------
// - priority(stack[0]='+') is 1 >= priority('*') 2 -> false ('+' stays on stack).
// - push('*') -> top becomes 1, stack[1] = '*'.
// Vars: i = 3 | ch = '*' | j = 2 | top = 1
//
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//         +-------+-------+-------+-------+-------+
// stack:  |  '+'  |  '*'  | empty | empty | empty |   (top = 1)
//         +-------+-------+-------+-------+-------+
// postfix:|  '2'  |  '3'  | [???] | [???] | [???] |   (j = 2)
//         +-------+-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 6: Infix Scan i = 4, ch = '4' (isalnum -> true)
// --------------------------------------------------------------------------------
// - postfix[2] = '4', j becomes 3.
// - For loop ends after i++ (i becomes 5, infix[5] == '\0').
// Vars: i = 5 | ch = '4' | j = 3 | top = 1
//
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//         +-------+-------+-------+-------+-------+
// stack:  |  '+'  |  '*'  | empty | empty | empty |   (top = 1)
//         +-------+-------+-------+-------+-------+
// postfix:|  '2'  |  '3'  |  '4'  | [???] | [???] |   (j = 3)
//         +-------+-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 7: Drain Remaining Operator Stack & Null-Terminate Postfix
// --------------------------------------------------------------------------------
// - pop() -> '*' goes to postfix[3], j becomes 4, top becomes 0.
// - pop() -> '+' goes to postfix[4], j becomes 5, top becomes -1.
// - postfix[5] = '\0' -> prints "Postfix: 234*+".
// Vars: top = -1 | j = 5 | postfix = "234*+"
//
// Index:    [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]   [ 5 ]
//         +-------+-------+-------+-------+-------+-------+
// postfix:|  '2'  |  '3'  |  '4'  |  '*'  |  '+'  | '\0'  |
//         +-------+-------+-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 8: Evaluate Postfix "234*+" (choice = 'y')
// --------------------------------------------------------------------------------
// Initial valStack: vTop = -1
//
// - i = 0, ch = '2' (digit): push 2 -> valStack = [2], vTop = 0.
//   Index:    [ 0 ]   [ 1 ]   [ 2 ]
//           +-------+-------+-------+
//   valStack:|   2   | empty | empty |   (vTop = 0)
//           +-------+-------+-------+
//
// - i = 1, ch = '3' (digit): push 3 -> valStack = [2, 3], vTop = 1.
//   Index:    [ 0 ]   [ 1 ]   [ 2 ]
//           +-------+-------+-------+
//   valStack:|   2   |   3   | empty |   (vTop = 1)
//           +-------+-------+-------+
//
// - i = 2, ch = '4' (digit): push 4 -> valStack = [2, 3, 4], vTop = 2.
//   Index:    [ 0 ]   [ 1 ]   [ 2 ]
//           +-------+-------+-------+
//   valStack:|   2   |   3   |   4   |   (vTop = 2)
//           +-------+-------+-------+
//
// - i = 3, ch = '*' (operator): pop b = 4, pop a = 3 -> res = 3 * 4 = 12 -> push 12.
//   Vars: a = 3 | b = 4 | res = 12 | vTop = 1
//   Index:    [ 0 ]   [ 1 ]   [ 2 ]
//           +-------+-------+-------+
//   valStack:|   2   |  12   | empty |   (vTop = 1)
//           +-------+-------+-------+
//
// - i = 4, ch = '+' (operator): pop b = 12, pop a = 2 -> res = 2 + 12 = 14 -> push 14.
//   Vars: a = 2 | b = 12 | res = 14 | vTop = 0
//   Index:    [ 0 ]   [ 1 ]   [ 2 ]
//           +-------+-------+-------+
//   valStack:|  14   | empty | empty |   (vTop = 0)
//           +-------+-------+-------+
//
// - Loop ends (postfix[5] == '\0'). Returns valStack[0] = 14.
// - main() prints: Evaluated Result: 14
