/*
 * 17_stability_demo.c
 * -------------------
 * Topic : "STABLE" ka matlab kya hai aur ye kyun maayne rakhta hai.
 *
 * Sort STABLE hai agar BARABAR keys wale records apna asli aapsi kram rakhein.
 * Udaharan: students pehle se NAAM se sorted; ab MARKS se sort karo. Stable sort ke saath,
 * barabar marks wale students naam ke kram mein rehte hain -> "marks se, phir naam se sorted".
 * Spreadsheets mein multi-key sorting aise hi hoti hai: SABSE KAM zaroori key se
 * pehle sort karo, phir zyada zaroori keys se stable-sort.
 *
 * Same records par insertion sort (stable) vs selection sort (stable nahi).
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
        while (j >= 0 && s[j].marks > key.marks) { s[j + 1] = s[j]; j--; }   /* sakht > barabari ko kram mein rakhta hai */
        s[j + 1] = key;
    }
}

void selection_by_marks(Student *s, int n)          /* stable NAHI: lambi doori ke swaps */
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
    /* pehle se alphabetical kram mein */
    Student base[] = { {"Amit", 80}, {"Bina", 70}, {"Chen", 80}, {"Dev", 70}, {"Esha", 90} };
    Student a[5], b[5];
    memcpy(a, base, sizeof base);
    memcpy(b, base, sizeof base);
    show("input (by name):", base, 5);
    insertion_by_marks(a, 5);
    show("insertion (stable):", a, 5);
    selection_by_marks(b, 5);
    show("selection (unstable):", b, 5);
    assert(strcmp(a[0].name, "Bina") == 0 && strcmp(a[1].name, "Dev") == 0);   /* barabari naam ke kram mein rakhi */
    assert(strcmp(b[0].name, "Bina") == 0 && strcmp(b[1].name, "Dev") == 0);
    assert(strcmp(b[2].name, "Chen") == 0);   /* selection ne Chen ko Amit se aage swap kiya: kram toota */
    return 0;
}
