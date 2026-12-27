/*
 * 11_structs.c
 * ------------
 * বিষয় : struct (সম্পর্কিত ডেটার দল), typedef, . আর -> অপারেটর,
 *         ফাংশনে struct পাঠানো, আর মেমরি প্যাডিং।
 */

#include <stdio.h>
#include <string.h>   /* strcpy */

/* সাধারণ struct ঘোষণা: টাইপের নাম 'struct student' */
struct student {
    int    roll;
    char   name[20];
    double cgpa;
};

/* typedef ছোট নাম দেয় যাতে 'struct point'-এর বদলে 'Point' লিখতে পারি */
typedef struct point {
    int x;
    int y;
} Point;

/* BY VALUE পাঠালে পুরো struct কপি হয় (ছোট struct-এর জন্য ঠিক আছে) */
int manhattan(Point a, Point b)
{
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

/* পয়েন্টার পাঠানো: কোনো কপি নেই, আর ফাংশন আসলটা বদলাতে পারে।
   p->x  হলো (*p).x-এর সংক্ষিপ্ত রূপ  */
void move_point(Point *p, int dx, int dy)
{
    p->x += dx;
    p->y += dy;
}

/* প্যাডিং ডেমো: কম্পাইলার ফাঁকা বাইট ঢোকায় যাতে মেম্বারগুলো সারিবদ্ধ থাকে */
struct padded   { char c; int i; char d; };   /* সম্ভবত 12 বাইট */
struct reorder  { int i; char c; char d; };   /* সম্ভবত 8 বাইট  */

int main(void)
{
    struct student s1;                 /* ঘোষণা করো, তারপর প্রতিটি মেম্বার ভরো */
    s1.roll = 1;
    strcpy(s1.name, "Araham");         /* অ্যারে = দিয়ে অ্যাসাইন হয় না, তাই কপি করো */
    s1.cgpa = 8.7;

    /* designated initialiser: স্পষ্ট আর ক্রম-নিরপেক্ষ */
    struct student s2 = { .roll = 2, .name = "Diya", .cgpa = 9.1 };

    printf("%d %s %.1f\n", s1.roll, s1.name, s1.cgpa);
    printf("%d %s %.1f\n", s2.roll, s2.name, s2.cgpa);

    /* স্ট্রাক্টের অ্যারে */
    Point pts[3] = { {0, 0}, {3, 4}, {-1, 2} };
    printf("manhattan(pts[0], pts[1]) = %d\n", manhattan(pts[0], pts[1]));

    move_point(&pts[2], 5, 5);
    printf("pts[2] after move = (%d, %d)\n", pts[2].x, pts[2].y);

    /* struct-এর পয়েন্টার */
    Point *pp = &pts[1];
    printf("pp->x = %d, (*pp).y = %d\n", pp->x, (*pp).y);

    /* struct অ্যাসাইনমেন্ট সব মেম্বার কপি করে (ভেতরের অ্যারেও!) */
    struct student copy = s1;
    copy.name[0] = 'X';
    printf("original name: %s, copy name: %s\n", s1.name, copy.name);

    printf("sizeof(struct padded)  = %zu\n", sizeof(struct padded));
    printf("sizeof(struct reorder) = %zu  (same members, less padding)\n",
           sizeof(struct reorder));
    return 0;
}
