/*
 * 17_stability_demo.c
 * -------------------
 * Topic : What "STABLE" means and why it matters.
 *
 * A sort is STABLE if records with EQUAL keys keep their original relative order.
 * Example: students already sorted by NAME; now sort by MARKS. With a stable sort,
 * students with equal marks stay in name order -> "sorted by marks, then name".
 * This is how multi-key sorting is done in spreadsheets: sort by the LEAST
 * important key first, then stable-sort by more important keys.
 *
 * Insertion sort (stable) vs selection sort (not stable) on the same records.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char name[8]; int marks; } Student;

void insertion_by_marks(Student *s, int n)          /* stable */
{
    for (int i = 1; i < n; i++) {
        Student key = s[i];
        int j = i - 1;
        while (j >= 0 && s[j].marks > key.marks) { s[j + 1] = s[j]; j--; }   /* strict > keeps ties in order */
        s[j + 1] = key;
    }
}

void selection_by_marks(Student *s, int n)          /* NOT stable: long-distance swaps */
{
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) if (s[j].marks < s[m].marks) m = j;
        Student t = s[i]; s[i] = s[m]; s[m] = t;
    }
}

void show(const char *title, const Student *s, int n)
{
    printf("%-26s", title);
    for (int i = 0; i < n; i++) printf("%s(%d) ", s[i].name, s[i].marks);
    printf("\n");
}

int main(void)
{
    /* already in alphabetical order */
    Student base[] = { {"Amit", 80}, {"Bina", 70}, {"Chen", 80}, {"Dev", 70}, {"Esha", 90} };
    Student a[5], b[5];
    memcpy(a, base, sizeof base);
    memcpy(b, base, sizeof base);
    show("input (by name):", base, 5);
    insertion_by_marks(a, 5);
    show("insertion (stable):", a, 5);
    selection_by_marks(b, 5);
    show("selection (unstable):", b, 5);
    assert(strcmp(a[0].name, "Bina") == 0 && strcmp(a[1].name, "Dev") == 0);   /* ties kept in name order */
    assert(strcmp(b[0].name, "Bina") == 0 && strcmp(b[1].name, "Dev") == 0);
    assert(strcmp(b[2].name, "Chen") == 0);   /* selection swapped Chen ahead of Amit: order broken */
    return 0;
}
