/*
 * 09_dutch_flag.c
 * ---------------
 * Topic : Dutch National Flag (3-way partition) - 0, 1, 2 wale array ko
 *         EK pass, O(1) space mein sort karo (Dijkstra ka algorithm).
 *
 * Teen pointers array ko chaar hisson mein baant-te hain:
 *   [0 .. low-1]   = 0s
 *   [low .. mid-1] = 1s
 *   [mid .. high]  = anjaan
 *   [high+1 .. ]   = 2s
 *
 *   a[mid] == 0 -> a[low] se swap,  low++, mid++
 *   a[mid] == 1 -> mid++
 *   a[mid] == 2 -> a[high] se swap, high--   (mid ko aage MAT badhao: badle mein aayi
 *                                               value abhi dekhi nahi gayi)
 * 3-way Quick Sort ke andar use hota hai (Phase 5).
 */

#include <stdio.h>
#include <assert.h>

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

void sort_colors(int *a, int n)
{
    int low = 0, mid = 0, high = n - 1;
    while (mid <= high) {
        if (a[mid] == 0)      swap(&a[low++], &a[mid++]);
        else if (a[mid] == 1) mid++;
        else                  swap(&a[mid], &a[high--]);
    }
}

/* saamanyikaran: pivot value ke aas-paas partition: < pivot | == pivot | > pivot */
void three_way(int *a, int n, int pivot)
{
    int low = 0, mid = 0, high = n - 1;
    while (mid <= high) {
        if (a[mid] < pivot)       swap(&a[low++], &a[mid++]);
        else if (a[mid] == pivot) mid++;
        else                      swap(&a[mid], &a[high--]);
    }
}

int main(void)
{
    int a[] = {2, 0, 2, 1, 1, 0, 0, 2, 1};
    sort_colors(a, 9);
    printf("sorted colors: ");
    for (int i = 0; i < 9; i++) printf("%d ", a[i]);
    printf("\n");
    for (int i = 1; i < 9; i++) assert(a[i - 1] <= a[i]);

    int b[] = {9, 4, 7, 4, 1, 8, 4, 2};
    three_way(b, 8, 4);
    printf("three-way around 4: ");
    for (int i = 0; i < 8; i++) printf("%d ", b[i]);
    printf("\n");
    return 0;
}
