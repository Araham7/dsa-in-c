/* Problem 27: Student structs ka array. Functions likho jo
 *             (a) topper dhoondhe (struct ka pointer return kare),
 *             (b) average CGPA nikaale,
 *             (c) diye gaye CGPA se upar ke students gine.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct {
    int    roll;
    char   name[32];
    double cgpa;
} Student;

const Student *topper(const Student *s, int n)
{
    if (n == 0) return NULL;
    const Student *best = &s[0];
    for (int i = 1; i < n; i++)
        if (s[i].cgpa > best->cgpa)
            best = &s[i];
    return best;
}

double average(const Student *s, int n)
{
    if (n == 0) return 0.0;
    double sum = 0;
    for (int i = 0; i < n; i++) sum += s[i].cgpa;
    return sum / n;
}

int count_above(const Student *s, int n, double limit)
{
    int c = 0;
    for (const Student *p = s; p < s + n; p++)   /* structs par pointer walk */
        if (p->cgpa > limit) c++;
    return c;
}

int main(void)
{
    Student cls[] = {
        {1, "Asha",  8.2},
        {2, "Bilal", 9.4},
        {3, "Chen",  7.5},
        {4, "Dev",   9.0},
    };
    int n = sizeof cls / sizeof cls[0];

    const Student *t = topper(cls, n);
    printf("topper: %s (%.1f)\n", t->name, t->cgpa);
    assert(strcmp(t->name, "Bilal") == 0);

    double avg = average(cls, n);
    printf("average: %.3f\n", avg);
    assert(avg > 8.52 && avg < 8.53);           /* 34.1 / 4 = 8.525 */

    assert(count_above(cls, n, 8.5) == 2);
    printf("p27 OK\n");
    return 0;
}
