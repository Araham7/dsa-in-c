/*
 * 17_stability_demo.c
 * -------------------
 * विषय : "STABLE" का अर्थ क्या है और यह क्यों मायने रखता है।
 *
 * Sort STABLE है अगर बराबर keys वाले records अपना मूल आपसी क्रम रखें।
 * उदाहरण: छात्र पहले से नाम से sorted; अब अंकों से sort करें। Stable sort के साथ,
 * बराबर अंक वाले छात्र नाम के क्रम में रहते हैं -> "अंकों से, फिर नाम से sorted"।
 * Spreadsheets में multi-key sorting ऐसे ही होती है: सबसे कम ज़रूरी key से
 * पहले sort करें, फिर ज़्यादा ज़रूरी keys से stable-sort।
 *
 * समान records पर insertion sort (stable) बनाम selection sort (stable नहीं)।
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
        while (j >= 0 && s[j].marks > key.marks) { s[j + 1] = s[j]; j--; }   /* सख़्त > बराबरी को क्रम में रखता है */
        s[j + 1] = key;
    }
}

void selection_by_marks(Student *s, int n)          /* stable नहीं: लंबी दूरी के स्वैप */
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
    /* पहले से वर्णानुक्रम में */
    Student base[] = { {"Amit", 80}, {"Bina", 70}, {"Chen", 80}, {"Dev", 70}, {"Esha", 90} };
    Student a[5], b[5];
    memcpy(a, base, sizeof base);
    memcpy(b, base, sizeof base);
    show("input (by name):", base, 5);
    insertion_by_marks(a, 5);
    show("insertion (stable):", a, 5);
    selection_by_marks(b, 5);
    show("selection (unstable):", b, 5);
    assert(strcmp(a[0].name, "Bina") == 0 && strcmp(a[1].name, "Dev") == 0);   /* बराबरी नाम के क्रम में रखी */
    assert(strcmp(b[0].name, "Bina") == 0 && strcmp(b[1].name, "Dev") == 0);
    assert(strcmp(b[2].name, "Chen") == 0);   /* selection ने Chen को Amit से आगे स्वैप किया: क्रम टूटा */
    return 0;
}
