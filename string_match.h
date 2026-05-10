/*
 * ============================================================
 * STRING_MATCH.H - String Matching Algorithms
 * Smart Food Inspector - DAA Project
 *
 * Contains: Naive, Horspool, Boyer-Moore
 * ============================================================
 */
#ifndef STRING_MATCH_H
#define STRING_MATCH_H

#include "data.h"

#define ALPHABET_SIZE 256

/* ============================================================
 * NAIVE STRING MATCHING
 * Best: O(n)  Average: O(mn)  Worst: O(mn)  Space: O(1)
 * ============================================================ */
int naiveStringMatch(const char *text, const char *pattern, int *comparisons) {
    int n = strlen(text), m = strlen(pattern);
    *comparisons = 0;
    if (m > n) return -1;

    for (int i = 0; i <= n - m; i++) {
        int j;
        for (j = 0; j < m; j++) {
            (*comparisons)++;
            if (tolower((unsigned char)text[i + j]) != tolower((unsigned char)pattern[j]))
                break;
        }
        if (j == m) return i; /* Match found at index i */
    }
    return -1; /* Not found */
}

/* ============================================================
 * HORSPOOL ALGORITHM (Bad Character Heuristic)
 * Best: O(n/m)  Average: O(n)  Worst: O(mn)  Space: O(k)
 * where k = alphabet size
 * ============================================================ */
int horspoolMatch(const char *text, const char *pattern, int *comparisons) {
    int n = strlen(text), m = strlen(pattern);
    *comparisons = 0;
    if (m > n) return -1;

    /* Build shift table */
    int shiftTable[ALPHABET_SIZE];
    for (int i = 0; i < ALPHABET_SIZE; i++) shiftTable[i] = m;
    for (int i = 0; i < m - 1; i++)
        shiftTable[tolower((unsigned char)pattern[i])] = m - 1 - i;

    int i = m - 1;
    while (i < n) {
        int k = 0;
        while (k < m) {
            (*comparisons)++;
            if (tolower((unsigned char)text[i - k]) != tolower((unsigned char)pattern[m - 1 - k]))
                break;
            k++;
        }
        if (k == m) return i - m + 1; /* Match found */
        i += shiftTable[tolower((unsigned char)text[i])];
    }
    return -1;
}

/* ============================================================
 * BOYER-MOORE ALGORITHM (Bad Character + Good Suffix)
 * Best: O(n/m)  Average: O(n)  Worst: O(mn)  Space: O(m+k)
 * ============================================================ */

/* Bad character table */
void buildBadCharTable(const char *pattern, int m, int badChar[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; i++) badChar[i] = -1;
    for (int i = 0; i < m; i++)
        badChar[tolower((unsigned char)pattern[i])] = i;
}

int boyerMooreMatch(const char *text, const char *pattern, int *comparisons) {
    int n = strlen(text), m = strlen(pattern);
    *comparisons = 0;
    if (m > n) return -1;

    int badChar[ALPHABET_SIZE];
    buildBadCharTable(pattern, m, badChar);

    int s = 0; /* Shift of pattern w.r.t. text */
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0) {
            (*comparisons)++;
            if (tolower((unsigned char)pattern[j]) != tolower((unsigned char)text[s + j]))
                break;
            j--;
        }
        if (j < 0) return s; /* Match found */

        /* Shift using bad character rule */
        int bcShift = j - badChar[tolower((unsigned char)text[s + j])];
        s += (bcShift > 1) ? bcShift : 1;
    }
    return -1;
}

/* ============================================================
 * STRING MATCHING MENU HANDLER
 * ============================================================ */
void stringMatchMenu(void) {
    char searchTerm[MAX_NAME];
    int choice, found = 0;

    printHeader("STRING MATCHING - INGREDIENT SEARCH");
    printf("  Enter ingredient to search: ");
    scanf(" %[^\n]%*c", searchTerm);

    printf("\n  Choose algorithm:\n");
    printf("  1. Naive String Matching     [O(mn)]\n");
    printf("  2. Horspool Algorithm        [O(n)]\n");
    printf("  3. Boyer-Moore Algorithm     [O(n)]\n");
    printf("  4. Compare ALL algorithms\n");
    printf("  Enter choice: ");
    scanf("%d", &choice);

    if (choice == 4) {
        /* Compare all three algorithms on all ingredients */
        int totalC[3] = {0, 0, 0};
        int foundCount[3] = {0, 0, 0};
        const char *algoNames[] = {"Naive", "Horspool", "Boyer-Moore"};

        printf("\n  Searching for \"%s\" across %d ingredients...\n\n", searchTerm, numIngredients);
        printf("  %-30s %-8s %-8s %-8s\n", "Ingredient", "Naive", "Horspool", "B-Moore");
        printf("  %-30s %-8s %-8s %-8s\n", "------------------------------", "--------", "--------", "--------");

        for (int i = 0; i < numIngredients; i++) {
            int c1, c2, c3;
            int r1 = naiveStringMatch(ingredients[i].name, searchTerm, &c1);
            int r2 = horspoolMatch(ingredients[i].name, searchTerm, &c2);
            int r3 = boyerMooreMatch(ingredients[i].name, searchTerm, &c3);
            totalC[0] += c1; totalC[1] += c2; totalC[2] += c3;
            if (r1 >= 0) foundCount[0]++;
            if (r2 >= 0) foundCount[1]++;
            if (r3 >= 0) foundCount[2]++;
            if (r1 >= 0 || r2 >= 0 || r3 >= 0) {
                printf("  %-30s %-8d %-8d %-8d  [FOUND]\n", ingredients[i].name, c1, c2, c3);
                found = 1;
            }
            /* Also search alternatives */
            int ra1 = naiveStringMatch(ingredients[i].alternatives, searchTerm, &c1);
            (void)horspoolMatch(ingredients[i].alternatives, searchTerm, &c2);
            (void)boyerMooreMatch(ingredients[i].alternatives, searchTerm, &c3);
            totalC[0] += c1; totalC[1] += c2; totalC[2] += c3;
            if (ra1 >= 0 && r1 < 0) {
                printf("  %-30s %-8d %-8d %-8d  [ALT MATCH]\n", ingredients[i].name, c1, c2, c3);
                found = 1;
            }
        }
        if (!found) printf("  Pattern \"%s\" not found in any ingredient.\n", searchTerm);

        printf("\n  %-15s %-15s\n", "Algorithm", "Total Comparisons");
        printf("  %-15s %-15s\n", "---------------", "-----------------");
        for (int i = 0; i < 3; i++)
            printf("  %-15s %-15d\n", algoNames[i], totalC[i]);
        return;
    }

    /* Single algorithm search */
    for (int i = 0; i < numIngredients; i++) {
        int comparisons = 0, pos = -1;
        switch (choice) {
            case 1: pos = naiveStringMatch(ingredients[i].name, searchTerm, &comparisons); break;
            case 2: pos = horspoolMatch(ingredients[i].name, searchTerm, &comparisons); break;
            case 3: pos = boyerMooreMatch(ingredients[i].name, searchTerm, &comparisons); break;
        }
        if (pos >= 0) {
            printf("\n  FOUND: %s (Type: %s)\n", ingredients[i].name, ingredients[i].type);
            printf("  Alternatives: %s\n", ingredients[i].alternatives);
            printf("  Position: %d | Comparisons: %d\n", pos, comparisons);
            found = 1;
        }
        /* Search alternatives too */
        int altComp = 0, altPos = -1;
        switch (choice) {
            case 1: altPos = naiveStringMatch(ingredients[i].alternatives, searchTerm, &altComp); break;
            case 2: altPos = horspoolMatch(ingredients[i].alternatives, searchTerm, &altComp); break;
            case 3: altPos = boyerMooreMatch(ingredients[i].alternatives, searchTerm, &altComp); break;
        }
        if (altPos >= 0 && pos < 0) {
            printf("\n  FOUND (via alternative name): %s (Type: %s)\n", ingredients[i].name, ingredients[i].type);
            printf("  Alternatives: %s\n", ingredients[i].alternatives);
            printf("  Comparisons: %d\n", altComp);
            found = 1;
        }
    }
    if (!found) printf("\n  Pattern \"%s\" not found.\n", searchTerm);
}

#endif /* STRING_MATCH_H */
