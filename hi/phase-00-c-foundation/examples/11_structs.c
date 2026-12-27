/*
 * 11_structs.c
 * ------------
 * विषय : struct (संबंधित डेटा का समूह), typedef, . और -> ऑपरेटर,
 *         फ़ंक्शन को struct भेजना, और मेमोरी पैडिंग।
 */

#include <stdio.h>
#include <string.h>   /* strcpy */

/* साधारण struct घोषणा: टाइप का नाम 'struct student' है */
struct student {
    int    roll;
    char   name[20];
    double cgpa;
};

/* typedef छोटा नाम देता है ताकि 'struct point' की जगह 'Point' लिख सकें */
typedef struct point {
    int x;
    int y;
} Point;

/* BY VALUE भेजने से पूरा struct कॉपी होता है (छोटे struct के लिए ठीक) */
int manhattan(Point a, Point b)
{
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

/* पॉइंटर भेजना: कोई कॉपी नहीं, और फ़ंक्शन मूल को बदल सकता है।
   p->x  (*p).x का छोटा रूप है  */
void move_point(Point *p, int dx, int dy)
{
    p->x += dx;
    p->y += dy;
}

/* पैडिंग डेमो: कंपाइलर ख़ाली बाइट डालता है ताकि मेंबर संरेखित रहें */
struct padded   { char c; int i; char d; };   /* शायद 12 बाइट */
struct reorder  { int i; char c; char d; };   /* शायद 8 बाइट  */

int main(void)
{
    struct student s1;                 /* घोषित करें, फिर मेंबर-दर-मेंबर भरें */
    s1.roll = 1;
    strcpy(s1.name, "Araham");         /* ऐरे = से असाइन नहीं होते, इसलिए कॉपी करें */
    s1.cgpa = 8.7;

    /* designated initialiser: स्पष्ट और क्रम से स्वतंत्र */
    struct student s2 = { .roll = 2, .name = "Diya", .cgpa = 9.1 };

    printf("%d %s %.1f\n", s1.roll, s1.name, s1.cgpa);
    printf("%d %s %.1f\n", s2.roll, s2.name, s2.cgpa);

    /* स्ट्रक्ट का ऐरे */
    Point pts[3] = { {0, 0}, {3, 4}, {-1, 2} };
    printf("manhattan(pts[0], pts[1]) = %d\n", manhattan(pts[0], pts[1]));

    move_point(&pts[2], 5, 5);
    printf("pts[2] after move = (%d, %d)\n", pts[2].x, pts[2].y);

    /* struct का पॉइंटर */
    Point *pp = &pts[1];
    printf("pp->x = %d, (*pp).y = %d\n", pp->x, (*pp).y);

    /* struct असाइनमेंट सभी मेंबर कॉपी करता है (अंदर के ऐरे भी!) */
    struct student copy = s1;
    copy.name[0] = 'X';
    printf("original name: %s, copy name: %s\n", s1.name, copy.name);

    printf("sizeof(struct padded)  = %zu\n", sizeof(struct padded));
    printf("sizeof(struct reorder) = %zu  (same members, less padding)\n",
           sizeof(struct reorder));
    return 0;
}
