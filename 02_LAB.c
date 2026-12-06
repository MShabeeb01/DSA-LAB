#include <stdio.h>
#define MAX 1000

int len(char s[]) {
    int i = 0;
    while (s[i] != '\0') {
        i++;
    }
    return i;
}

void lpsArray(char pat[], int m, int lps[]) {
    int i = 1, j = 0;
    lps[0] = 0;
    while (i < m) {
        if (pat[i] == pat[j]) {
            j = j + 1;
            lps[i] = j;
            i = i + 1;
        } else if (j != 0) {
            j = lps[j - 1];
        } else {
            lps[i] = 0;
            i = i + 1;
        }
    }
}

int replace(char str[], char pat[], char rep[], char res[]) {
    int n = len(str), m = len(pat), r = len(rep);
    int lps[MAX], i = 0, j = 0, k = 0, count = 0;

    lpsArray(pat, m, lps);

    while (i < n) {
        if (str[i] == pat[j]) {
            i++;
            j++;
            if (j == m) {
                for (int x = 0; x < r; x++) {
                    res[k++] = rep[x];
                }
                count++;
                j = 0;
            }
        } else if (j != 0) {
            j = lps[j - 1];
        } else {
            res[k++] = str[i++];
        }
    }

    res[k] = '\0';
    return count;
}

int main() {
    char STR[MAX], PAT[MAX], REP[MAX], RES[MAX];
    int count;

    printf("Enter Main String: ");
    scanf(" %[^\n]%*c", STR);

    printf("Enter Pattern String: ");
    scanf(" %[^\n]%*c", PAT);

    printf("Enter Replace String: ");
    scanf(" %[^\n]%*c", REP);

    count = replace(STR, PAT, REP, RES);

    if (count > 0) {
        printf("\nResultant String: %s\nOccurrences: %d\n", RES, count);
    } else {
        printf("\nPattern NOT Found in the main string.\n");
    }

    return 0;
}

// ================================================================================
// 1. LINE-BY-LINE EXPLANATION
// ================================================================================

// #include <stdio.h>
//   -> Includes standard input/output library for printf and scanf.
// -------------------------------------------------------
// #define MAX 1000
//   -> Defines a macro constant MAX with value 1000 for maximum string/array size.
// -------------------------------------------------------
// int len(char s[]) {
//   -> Defines helper function len that takes a char array s and returns its length as int.
// -------------------------------------------------------
//     int i = 0;
//       -> Initializes character index counter i to 0.
// -------------------------------------------------------
//     while (s[i] != '\0') {
//       -> Loops until hitting the null terminator '\0' marking the end of the C string.
// -------------------------------------------------------
//         i++;
//           -> Increments index i by 1 to move to the next character.
// -------------------------------------------------------
//     }
//       -> Closes while loop in len().
// -------------------------------------------------------
//     return i;
//       -> Returns total character count (excluding '\0').
// -------------------------------------------------------
// }
//   -> Closes len() function.
// -------------------------------------------------------
// void lpsArray(char pat[], int m, int lps[]) {
//   -> Defines function to build the Longest Prefix Suffix (LPS) table for pattern pat of length m.
// -------------------------------------------------------
//     int i = 1, j = 0;
//       -> Initializes current pattern index i = 1 and prefix length / match index j = 0.
// -------------------------------------------------------
//     lps[0] = 0;
//       -> Sets lps[0] to 0 because a single character has no proper prefix/suffix.
// -------------------------------------------------------
//     while (i < m) {
//       -> Loops across pattern indices i from 1 up to m - 1.
// -------------------------------------------------------
//         if (pat[i] == pat[j]) {
//           -> Checks if character at i matches character at prefix index j.
// -------------------------------------------------------
//             j = j + 1;
//               -> Increments matched prefix length j by 1.
// -------------------------------------------------------
//             lps[i] = j;
//               -> Stores length j in lps[i].
// -------------------------------------------------------
//             i = i + 1;
//               -> Advances pattern index i by 1.
// -------------------------------------------------------
//         } else if (j != 0) {
//           -> On mismatch when j > 0, falls back to previous valid prefix length in lps.
// -------------------------------------------------------
//             j = lps[j - 1];
//               -> Updates j to lps[j - 1] without advancing i.
// -------------------------------------------------------
//         } else {
//           -> On mismatch when j == 0 (no prefix match to fall back to).
// -------------------------------------------------------
//             lps[i] = 0;
//               -> Sets lps[i] to 0.
// -------------------------------------------------------
//             i = i + 1;
//               -> Advances pattern index i by 1.
// -------------------------------------------------------
//         }
//           -> Closes if-else chain inside lpsArray while loop.
// -------------------------------------------------------
//     }
//       -> Closes while loop in lpsArray().
// -------------------------------------------------------
// }
//   -> Closes lpsArray() function.
// -------------------------------------------------------
// int replace(char str[], char pat[], char rep[], char res[]) {
//   -> Searches str for pat using KMP-style matching, writes replacement rep into res, and returns match count.
// -------------------------------------------------------
//     int n = len(str), m = len(pat), r = len(rep);
//       -> Computes lengths n of main string str, m of pattern pat, and r of replacement rep.
// -------------------------------------------------------
//     int lps[MAX], i = 0, j = 0, k = 0, count = 0;
//       -> Declares lps array and initializes str index i = 0, pat index j = 0, res index k = 0, and match count = 0.
// -------------------------------------------------------
//     lpsArray(pat, m, lps);
//       -> Precomputes the LPS table for pattern pat of length m.
// -------------------------------------------------------
//     while (i < n) {
//       -> Scans main string str from index i = 0 up to n - 1.
// -------------------------------------------------------
//         if (str[i] == pat[j]) {
//           -> Checks if current main string char matches current pattern char.
// -------------------------------------------------------
//             i++;
//               -> Advances main string index i by 1.
// -------------------------------------------------------
//             j++;
//               -> Advances pattern index j by 1.
// -------------------------------------------------------
//             if (j == m) {
//               -> Checks if all m characters of pattern pat have been matched.
// -------------------------------------------------------
//                 for (int x = 0; x < r; x++) {
//                   -> Loops x from 0 to r - 1 to copy replacement string rep into res.
// -------------------------------------------------------
//                     res[k++] = rep[x];
//                       -> Copies rep[x] into res[k] and increments output index k.
// -------------------------------------------------------
//                 }
//                   -> Closes replacement copy loop.
// -------------------------------------------------------
//                 count++;
//                   -> Increments occurrence counter count by 1.
// -------------------------------------------------------
//                 j = 0;
//                   -> Resets pattern index j to 0 to start matching from beginning of pat.
// -------------------------------------------------------
//             }
//               -> Closes full-match if (j == m) block.
// -------------------------------------------------------
//         } else if (j != 0) {
//           -> On character mismatch when j > 0, uses lps table to skip redundant comparisons.
// -------------------------------------------------------
//             j = lps[j - 1];
//               -> Sets j to lps[j - 1] while keeping i unchanged.
// -------------------------------------------------------
//         } else {
//           -> On mismatch when j == 0, current character str[i] is not part of a prefix match.
// -------------------------------------------------------
//             res[k++] = str[i++];
//               -> Copies str[i] directly to res[k] and increments both k and i.
// -------------------------------------------------------
//         }
//           -> Closes if-else chain inside replace while loop.
// -------------------------------------------------------
//     }
//       -> Closes main scanning while loop in replace().
// -------------------------------------------------------
//     res[k] = '\0';
//       -> Appends null terminator '\0' to finalize resultant string res.
// -------------------------------------------------------
//     return count;
//       -> Returns total number of pattern replacements made.
// -------------------------------------------------------
// }
//   -> Closes replace() function.
// -------------------------------------------------------
// int main() {
//   -> Starts main function where program execution begins.
// -------------------------------------------------------
//     char STR[MAX], PAT[MAX], REP[MAX], RES[MAX];
//       -> Declares character buffers for main string, pattern, replacement string, and result string.
// -------------------------------------------------------
//     int count;
//       -> Declares integer variable count to store number of occurrences found and replaced.
// -------------------------------------------------------
//     printf("Enter Main String: ");
//       -> Prompts user to enter the main string.
// -------------------------------------------------------
//     scanf(" %[^\n]%*c", STR);
//       -> Reads a full line (including spaces) into STR and consumes trailing newline.
// -------------------------------------------------------
//     printf("Enter Pattern String: ");
//       -> Prompts user to enter the pattern string to search for.
// -------------------------------------------------------
//     scanf(" %[^\n]%*c", PAT);
//       -> Reads a full line into PAT and consumes trailing newline.
// -------------------------------------------------------
//     printf("Enter Replace String: ");
//       -> Prompts user to enter the replacement string.
// -------------------------------------------------------
//     scanf(" %[^\n]%*c", REP);
//       -> Reads a full line into REP and consumes trailing newline.
// -------------------------------------------------------
//     count = replace(STR, PAT, REP, RES);
//       -> Calls replace() to find PAT in STR, build RES using REP, and store match count in count.
// -------------------------------------------------------
//     if (count > 0) {
//       -> Checks if at least one occurrence of PAT was found and replaced.
// -------------------------------------------------------
//         printf("\nResultant String: %s\nOccurrences: %d\n", RES, count);
//           -> Prints the final resultant string RES and total occurrence count.
// -------------------------------------------------------
//     } else {
//       -> Executes when count is 0 (pattern not found in main string).
// -------------------------------------------------------
//         printf("\nPattern NOT Found in the main string.\n");
//           -> Prints message indicating pattern was not found.
// -------------------------------------------------------
//     }
//       -> Closes if-else block in main().
// -------------------------------------------------------
//     return 0;
//       -> Exits program with status code 0.
// -------------------------------------------------------
// }
//   -> Closes main().
// -------------------------------------------------------

// ================================================================================
// 2. SUMMARY
// ================================================================================
//
// This C program searches for all occurrences of a pattern string inside a main
// string using KMP-style prefix fallback (LPS array) and builds a new resultant
// string with a replacement string:
//
// - len(s): Counts characters before '\0' to find string lengths.
// - lpsArray(pat, m, lps): Builds the Longest Prefix Suffix table of length m
//   so mismatches after partial matches can jump j to lps[j - 1].
// - replace(str, pat, rep, res): Scans str with index i and pat with index j.
//   * Match (str[i] == pat[j]): Increments i and j; when j == m, appends rep
//     to res, increments count, and resets j = 0.
//   * Mismatch with j != 0: Sets j = lps[j - 1] and re-checks str[i].
//   * Mismatch with j == 0: Copies str[i] to res[k++] and increments i.
//   * End: Null-terminates res[k] = '\0' and returns count.
// - main(): Reads STR, PAT, and REP (supporting spaces via " %[^\n]%*c"), calls
//   replace(), and prints RES and count if count > 0, else "Pattern NOT Found".

// ================================================================================
// 3. STEP-BY-STEP ITERATION WITH VISUAL BOXES
// ================================================================================
//
// Sample Input:
//   STR = "abab"   (n = 4)
//   PAT = "ab"     (m = 2)
//   REP = "xy"     (r = 2)
//
// --------------------------------------------------------------------------------
// STEP 1: Compute Lengths & Build lpsArray for PAT = "ab" (m = 2)
// --------------------------------------------------------------------------------
// Vars: n = 4 | m = 2 | r = 2 | lps[0] = 0 | i = 1 | j = 0
//
// Pattern PAT (m = 2):
// Index:  [ 0 ]   [ 1 ]
//       +-------+-------+
// PAT:  |  'a'  |  'b'  |
//       +-------+-------+
//
// - Iteration i = 1 (while 1 < 2):
//   pat[1] ('b') == pat[0] ('a') -> false; j == 0 -> else branch:
//   lps[1] = 0, i = 2.
// - Loop ends (2 < 2 is false).
//
// Final lps array:
// Index:  [ 0 ]   [ 1 ]
//       +-------+-------+
// lps:  |   0   |   0   |
//       +-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 2: Start replace() Loop (while i < 4)
// --------------------------------------------------------------------------------
// Initial Vars: i = 0 | j = 0 | k = 0 | count = 0
//
// STR:
// Index:  [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//       +-------+-------+-------+-------+
// STR:  |  'a'  |  'b'  |  'a'  |  'b'  |
//       +-------+-------+-------+-------+
//
// RES (empty so far, k = 0):
// Index:  [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//       +-------+-------+-------+-------+
// RES:  | [???] | [???] | [???] | [???] |
//       +-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 3: Iteration 1 of replace() (i = 0, j = 0)
// --------------------------------------------------------------------------------
// str[0] ('a') == pat[0] ('a') -> true -> i becomes 1, j becomes 1.
// j == m (1 == 2) is false.
// Vars: i = 1 | j = 1 | k = 0 | count = 0
//
// Index:  [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//       +-------+-------+-------+-------+
// STR:  |  'a'  |  'b'  |  'a'  |  'b'  |
//       +-------+-------+-------+-------+
//           ^ (i=1)
//
// --------------------------------------------------------------------------------
// STEP 4: Iteration 2 of replace() (i = 1, j = 1)
// --------------------------------------------------------------------------------
// str[1] ('b') == pat[1] ('b') -> true -> i becomes 2, j becomes 2.
// j == m (2 == 2) -> TRUE! Full match of "ab" found:
//   - Copy REP = "xy" (x = 0..1): res[0] = 'x', res[1] = 'y', k becomes 2.
//   - count++ -> count becomes 1.
//   - j resets to 0.
// Vars: i = 2 | j = 0 | k = 2 | count = 1
//
// RES after 1st replacement:
// Index:  [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//       +-------+-------+-------+-------+
// RES:  |  'x'  |  'y'  | [???] | [???] |   (k = 2, count = 1)
//       +-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 5: Iteration 3 of replace() (i = 2, j = 0)
// --------------------------------------------------------------------------------
// str[2] ('a') == pat[0] ('a') -> true -> i becomes 3, j becomes 1.
// j == m (1 == 2) is false.
// Vars: i = 3 | j = 1 | k = 2 | count = 1
//
// Index:  [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//       +-------+-------+-------+-------+
// STR:  |  'a'  |  'b'  |  'a'  |  'b'  |
//       +-------+-------+-------+-------+
//                   ^ (i=3)
//
// --------------------------------------------------------------------------------
// STEP 6: Iteration 4 of replace() (i = 3, j = 1)
// --------------------------------------------------------------------------------
// str[3] ('b') == pat[1] ('b') -> true -> i becomes 4, j becomes 2.
// j == m (2 == 2) -> TRUE! Second match of "ab" found:
//   - Copy REP = "xy" (x = 0..1): res[2] = 'x', res[3] = 'y', k becomes 4.
//   - count++ -> count becomes 2.
//   - j resets to 0.
// Vars: i = 4 | j = 0 | k = 4 | count = 2
//
// RES after 2nd replacement:
// Index:  [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]
//       +-------+-------+-------+-------+
// RES:  |  'x'  |  'y'  |  'x'  |  'y'  |   (k = 4, count = 2)
//       +-------+-------+-------+-------+
//
// --------------------------------------------------------------------------------
// STEP 7: Loop Ends (i = 4, n = 4 -> 4 < 4 is false), Null-Terminate & Return
// --------------------------------------------------------------------------------
// res[4] = '\0'; returns count = 2.
// main() prints:
//   Resultant String: xyxy
//   Occurrences: 2
// Vars: i = 4 | j = 0 | k = 4 | count = 2
//
// Final RES buffer:
// Index:  [ 0 ]   [ 1 ]   [ 2 ]   [ 3 ]   [ 4 ]
//       +-------+-------+-------+-------+-------+
// RES:  |  'x'  |  'y'  |  'x'  |  'y'  | '\0'  |
//       +-------+-------+-------+-------+-------+
