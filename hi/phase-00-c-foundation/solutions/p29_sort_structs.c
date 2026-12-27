/* प्रश्न 29: Player struct के ऐरे को qsort से सॉर्ट करें:
 *             स्कोर घटते क्रम में, और बराबर स्कोर पर नाम बढ़ते क्रम में।
 * कई कुंजी वाला कम्पेरेटर: पहली कुंजी की तुलना करें; सिर्फ़ बराबर हो तो अगली।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct { char name[16]; int score; } Player;

int cmp_player(const void *a, const void *b)
{
    const Player *p = a, *q = b;           /* C में void* अपने आप बदल जाता है */
    if (p->score != q->score)
        return (q->score > p->score) - (q->score < p->score);  /* घटते क्रम */
    return strcmp(p->name, q->name);                           /* बढ़ते क्रम  */
}

int main(void)
{
    Player ps[] = { {"rohit", 50}, {"anil", 70}, {"zara", 50}, {"bina", 70}, {"om", 10} };
    int n = sizeof ps / sizeof ps[0];
    qsort(ps, n, sizeof ps[0], cmp_player);
    for (int i = 0; i < n; i++) printf("%-6s %d\n", ps[i].name, ps[i].score);

    const char *expect[] = {"anil", "bina", "rohit", "zara", "om"};
    for (int i = 0; i < n; i++) assert(strcmp(ps[i].name, expect[i]) == 0);
    printf("p29 OK\n");
    return 0;
}
