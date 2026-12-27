/*
 * 17_stability_demo.c
 * -------------------
 * বিষয় : "STABLE" মানে কী আর কেন গুরুত্বপূর্ণ।
 *
 * Sort STABLE যদি সমান key-এর record মূল আপেক্ষিক ক্রম রাখে।
 * উদাহরণ: ছাত্ররা আগেই নাম অনুযায়ী sorted; এখন নম্বর অনুযায়ী sort করো। Stable sort-এ
 * সমান নম্বরের ছাত্ররা নামের ক্রমে থাকে -> "নম্বর, তারপর নাম অনুযায়ী sorted"।
 * Spreadsheet-এ multi-key sorting এভাবেই: সবচেয়ে কম গুরুত্বপূর্ণ key দিয়ে
 * আগে sort করো, তারপর বেশি গুরুত্বপূর্ণ key দিয়ে stable-sort।
 *
 * একই record-এ insertion sort (stable) বনাম selection sort (stable নয়)।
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
        while (j >= 0 && s[j].marks > key.marks) { s[j + 1] = s[j]; j--; }   /* কঠোর > সমতা ক্রমে রাখে */
        s[j + 1] = key;
    }
}

void selection_by_marks(Student *s, int n)          /* stable নয়: দূরের অদলবদল */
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
    /* আগেই বর্ণানুক্রমে */
    Student base[] = { {"Amit", 80}, {"Bina", 70}, {"Chen", 80}, {"Dev", 70}, {"Esha", 90} };
    Student a[5], b[5];
    memcpy(a, base, sizeof base);
    memcpy(b, base, sizeof base);
    show("input (by name):", base, 5);
    insertion_by_marks(a, 5);
    show("insertion (stable):", a, 5);
    selection_by_marks(b, 5);
    show("selection (unstable):", b, 5);
    assert(strcmp(a[0].name, "Bina") == 0 && strcmp(a[1].name, "Dev") == 0);   /* সমতা নামের ক্রমে রাখা */
    assert(strcmp(b[0].name, "Bina") == 0 && strcmp(b[1].name, "Dev") == 0);
    assert(strcmp(b[2].name, "Chen") == 0);   /* selection Chen-কে Amit-এর আগে অদলবদল করেছে: ক্রম ভেঙেছে */
    return 0;
}
