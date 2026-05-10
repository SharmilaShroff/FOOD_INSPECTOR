/*
 * ============================================================
 * SORTING.H - All Sorting Algorithms
 * Smart Food Inspector - DAA Project
 * 
 * Contains: Bubble Sort, Selection Sort, Merge Sort,
 *           Quick Sort, Insertion Sort, Heap Sort
 * ============================================================
 */
#ifndef SORTING_H
#define SORTING_H

#include "data.h"

/* ============================================================
 * BRUTE FORCE: BUBBLE SORT
 * Best: O(n)  Average: O(n^2)  Worst: O(n^2)  Space: O(1)
 * ============================================================ */
void bubbleSort(char names[][MAX_NAME], int n, int *comparisons) {
    *comparisons = 0;
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            (*comparisons)++;
            if (myStricmp(names[j], names[j + 1]) > 0) {
                swapStr(names[j], names[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) break; /* Optimization: stop if already sorted */
    }
}

/* ============================================================
 * BRUTE FORCE: SELECTION SORT
 * Best: O(n^2)  Average: O(n^2)  Worst: O(n^2)  Space: O(1)
 * ============================================================ */
void selectionSort(char names[][MAX_NAME], int n, int *comparisons) {
    *comparisons = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            (*comparisons)++;
            if (myStricmp(names[j], names[minIdx]) < 0)
                minIdx = j;
        }
        if (minIdx != i)
            swapStr(names[i], names[minIdx]);
    }
}

/* ============================================================
 * DIVIDE AND CONQUER: MERGE SORT
 * Best: O(n log n)  Average: O(n log n)  Worst: O(n log n)
 * Space: O(n)
 * ============================================================ */
void merge(char names[][MAX_NAME], int left, int mid, int right, int *comparisons) {
    int n1 = mid - left + 1, n2 = right - mid;
    char L[MAX_INGREDIENTS][MAX_NAME], R[MAX_INGREDIENTS][MAX_NAME];

    for (int i = 0; i < n1; i++) strcpy(L[i], names[left + i]);
    for (int j = 0; j < n2; j++) strcpy(R[j], names[mid + 1 + j]);

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        (*comparisons)++;
        if (myStricmp(L[i], R[j]) <= 0)
            strcpy(names[k++], L[i++]);
        else
            strcpy(names[k++], R[j++]);
    }
    while (i < n1) strcpy(names[k++], L[i++]);
    while (j < n2) strcpy(names[k++], R[j++]);
}

void mergeSort(char names[][MAX_NAME], int left, int right, int *comparisons) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(names, left, mid, comparisons);
        mergeSort(names, mid + 1, right, comparisons);
        merge(names, left, mid, right, comparisons);
    }
}

/* ============================================================
 * DIVIDE AND CONQUER: QUICK SORT
 * Best: O(n log n)  Average: O(n log n)  Worst: O(n^2)
 * Space: O(log n)
 * ============================================================ */
int partition(char names[][MAX_NAME], int low, int high, int *comparisons) {
    char pivot[MAX_NAME];
    strcpy(pivot, names[high]);
    int i = low - 1;
    for (int j = low; j < high; j++) {
        (*comparisons)++;
        if (myStricmp(names[j], pivot) < 0) {
            i++;
            swapStr(names[i], names[j]);
        }
    }
    swapStr(names[i + 1], names[high]);
    return i + 1;
}

void quickSort(char names[][MAX_NAME], int low, int high, int *comparisons) {
    if (low < high) {
        int pi = partition(names, low, high, comparisons);
        quickSort(names, low, pi - 1, comparisons);
        quickSort(names, pi + 1, high, comparisons);
    }
}

/* ============================================================
 * DECREASE AND CONQUER: INSERTION SORT
 * Best: O(n)  Average: O(n^2)  Worst: O(n^2)  Space: O(1)
 * ============================================================ */
void insertionSort(char names[][MAX_NAME], int n, int *comparisons) {
    *comparisons = 0;
    for (int i = 1; i < n; i++) {
        char key[MAX_NAME];
        strcpy(key, names[i]);
        int j = i - 1;
        while (j >= 0) {
            (*comparisons)++;
            if (myStricmp(names[j], key) > 0) {
                strcpy(names[j + 1], names[j]);
                j--;
            } else break;
        }
        strcpy(names[j + 1], key);
    }
}

/* ============================================================
 * TRANSFORM AND CONQUER: HEAP SORT
 * Best: O(n log n)  Average: O(n log n)  Worst: O(n log n)
 * Space: O(1)
 * ============================================================ */
void heapify(char names[][MAX_NAME], int n, int i, int *comparisons) {
    int largest = i, left = 2 * i + 1, right = 2 * i + 2;

    if (left < n) {
        (*comparisons)++;
        if (myStricmp(names[left], names[largest]) > 0) largest = left;
    }
    if (right < n) {
        (*comparisons)++;
        if (myStricmp(names[right], names[largest]) > 0) largest = right;
    }
    if (largest != i) {
        swapStr(names[i], names[largest]);
        heapify(names, n, largest, comparisons);
    }
}

void heapSort(char names[][MAX_NAME], int n, int *comparisons) {
    *comparisons = 0;
    /* Build max heap */
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(names, n, i, comparisons);
    /* Extract elements from heap */
    for (int i = n - 1; i > 0; i--) {
        swapStr(names[0], names[i]);
        heapify(names, i, 0, comparisons);
    }
}

/* ============================================================
 * SORTING MENU HANDLERS
 * ============================================================ */

void displaySorted(char names[][MAX_NAME], int n, const char *algoName, int comparisons) {
    printf("\n  Sorted using %s (%d comparisons):\n", algoName, comparisons);
    printf("  %-4s %-40s\n", "No.", "Name");
    printf("  %-4s %-40s\n", "---", "----------------------------------------");
    for (int i = 0; i < n; i++)
        printf("  %-4d %s\n", i + 1, names[i]);
}

void sortMenu(const char *label, char srcNames[][MAX_NAME], int n) {
    char names[MAX_INGREDIENTS][MAX_NAME];
    int comparisons = 0, choice;

    printHeader(label);
    printf("  1. Bubble Sort     (Brute Force)\n");
    printf("  2. Selection Sort  (Brute Force)\n");
    printf("  3. Merge Sort      (Divide & Conquer)\n");
    printf("  4. Quick Sort      (Divide & Conquer)\n");
    printf("  5. Insertion Sort  (Decrease & Conquer)\n");
    printf("  6. Heap Sort       (Transform & Conquer)\n");
    printf("  7. Compare ALL algorithms\n");
    printf("  Enter choice: ");
    scanf("%d", &choice);

    if (choice >= 1 && choice <= 6) {
        for (int i = 0; i < n; i++) strcpy(names[i], srcNames[i]);
        switch (choice) {
            case 1: bubbleSort(names, n, &comparisons);
                    displaySorted(names, n, "Bubble Sort [O(n^2)]", comparisons); break;
            case 2: selectionSort(names, n, &comparisons);
                    displaySorted(names, n, "Selection Sort [O(n^2)]", comparisons); break;
            case 3: comparisons = 0; mergeSort(names, 0, n - 1, &comparisons);
                    displaySorted(names, n, "Merge Sort [O(n log n)]", comparisons); break;
            case 4: comparisons = 0; quickSort(names, 0, n - 1, &comparisons);
                    displaySorted(names, n, "Quick Sort [O(n log n)]", comparisons); break;
            case 5: insertionSort(names, n, &comparisons);
                    displaySorted(names, n, "Insertion Sort [O(n^2)]", comparisons); break;
            case 6: heapSort(names, n, &comparisons);
                    displaySorted(names, n, "Heap Sort [O(n log n)]", comparisons); break;
        }
    } else if (choice == 7) {
        /* Compare all algorithms */
        int c[6]; const char *algoNames[] = {
            "Bubble Sort", "Selection Sort", "Merge Sort",
            "Quick Sort", "Insertion Sort", "Heap Sort"
        };
        /* Bubble */ for (int i=0;i<n;i++) strcpy(names[i],srcNames[i]);
        bubbleSort(names, n, &c[0]);
        /* Selection */ for (int i=0;i<n;i++) strcpy(names[i],srcNames[i]);
        selectionSort(names, n, &c[1]);
        /* Merge */ for (int i=0;i<n;i++) strcpy(names[i],srcNames[i]);
        c[2]=0; mergeSort(names, 0, n-1, &c[2]);
        /* Quick */ for (int i=0;i<n;i++) strcpy(names[i],srcNames[i]);
        c[3]=0; quickSort(names, 0, n-1, &c[3]);
        /* Insertion */ for (int i=0;i<n;i++) strcpy(names[i],srcNames[i]);
        insertionSort(names, n, &c[4]);
        /* Heap */ for (int i=0;i<n;i++) strcpy(names[i],srcNames[i]);
        heapSort(names, n, &c[5]);

        printHeader("SORTING ALGORITHM COMPARISON");
        printf("  %-20s %-12s %-15s %-15s\n", "Algorithm", "Comparisons", "Time Complexity", "Paradigm");
        printf("  %-20s %-12s %-15s %-15s\n", "--------------------", "------------", "---------------", "---------------");
        const char *tc[]={"O(n^2)","O(n^2)","O(n log n)","O(n log n)","O(n^2)","O(n log n)"};
        const char *pg[]={"Brute Force","Brute Force","Divide&Conquer","Divide&Conquer","Decrease&Conquer","Transform&Conquer"};
        for (int i = 0; i < 6; i++)
            printf("  %-20s %-12d %-15s %-15s\n", algoNames[i], c[i], tc[i], pg[i]);

        /* Show final sorted list */
        for (int i=0;i<n;i++) strcpy(names[i],srcNames[i]);
        c[2]=0; mergeSort(names, 0, n-1, &c[2]);
        displaySorted(names, n, "Merge Sort (shown)", c[2]);
    } else {
        printf("  Invalid choice.\n");
    }
}

#endif /* SORTING_H */
