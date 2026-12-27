/*
 * 11_structs.c
 * ------------
 * Topic : struct (jude data ka group), typedef, . aur -> operators,
 *         functions ko structs bhejna, aur memory padding.
 */

#include <stdio.h>
#include <string.h>   /* strcpy */

/* Saadhaaran struct declaration: type ka naam 'struct student' hai */
struct student {
    int    roll;
    char   name[20];
    double cgpa;
};

/* typedef chhota naam deta hai taaki 'struct point' ki jagah 'Point' likh sakein */
typedef struct point {
    int x;
    int y;
} Point;

/* BY VALUE bhejne se poora struct copy hota hai (chhote structs ke liye theek) */
int manhattan(Point a, Point b)
{
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

/* POINTER bhejna: koi copy nahi, aur function original badal sakta hai.
   p->x  (*p).x ka chhota roop hai  */
void move_point(Point *p, int dx, int dy)
{
    p->x += dx;
    p->y += dy;
}

/* Padding demo: compiler khaali bytes daalta hai taaki members aligned rahein */
struct padded   { char c; int i; char d; };   /* shayad 12 bytes */
struct reorder  { int i; char c; char d; };   /* shayad 8 bytes  */

int main(void)
{
    struct student s1;                 /* declare karo, phir member-by-member bharo */
    s1.roll = 1;
    strcpy(s1.name, "Araham");         /* arrays = se assign nahi hote, isliye copy karo */
    s1.cgpa = 8.7;

    /* designated initialiser: saaf aur kram-swatantra */
    struct student s2 = { .roll = 2, .name = "Diya", .cgpa = 9.1 };

    printf("%d %s %.1f\n", s1.roll, s1.name, s1.cgpa);
    printf("%d %s %.1f\n", s2.roll, s2.name, s2.cgpa);

    /* structs ka array */
    Point pts[3] = { {0, 0}, {3, 4}, {-1, 2} };
    printf("manhattan(pts[0], pts[1]) = %d\n", manhattan(pts[0], pts[1]));

    move_point(&pts[2], 5, 5);
    printf("pts[2] after move = (%d, %d)\n", pts[2].x, pts[2].y);

    /* struct ka pointer */
    Point *pp = &pts[1];
    printf("pp->x = %d, (*pp).y = %d\n", pp->x, (*pp).y);

    /* struct assignment saare members copy karta hai (andar ke arrays bhi!) */
    struct student copy = s1;
    copy.name[0] = 'X';
    printf("original name: %s, copy name: %s\n", s1.name, copy.name);

    printf("sizeof(struct padded)  = %zu\n", sizeof(struct padded));
    printf("sizeof(struct reorder) = %zu  (same members, less padding)\n",
           sizeof(struct reorder));
    return 0;
}
