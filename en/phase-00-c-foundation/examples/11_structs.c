/*
 * 11_structs.c
 * ------------
 * Topic : struct (group related data), typedef, the . and -> operators,
 *         passing structs to functions, and memory padding.
 */

#include <stdio.h>
#include <string.h>   /* strcpy */

/* Plain struct declaration: the type name is 'struct student' */
struct student {
    int    roll;
    char   name[20];
    double cgpa;
};

/* typedef gives a short alias so we can write 'Point' instead of 'struct point' */
typedef struct point {
    int x;
    int y;
} Point;

/* Passing BY VALUE copies the whole struct (fine for small ones) */
int manhattan(Point a, Point b)
{
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

/* Passing a POINTER: no copy, and the function can modify the original.
   p->x  is shorthand for  (*p).x  */
void move_point(Point *p, int dx, int dy)
{
    p->x += dx;
    p->y += dy;
}

/* Padding demo: the compiler inserts empty bytes so members are aligned */
struct padded   { char c; int i; char d; };   /* likely 12 bytes */
struct reorder  { int i; char c; char d; };   /* likely 8 bytes  */

int main(void)
{
    struct student s1;                 /* declare, then fill member by member */
    s1.roll = 1;
    strcpy(s1.name, "Araham");         /* arrays can't be assigned with =, so copy */
    s1.cgpa = 8.7;

    /* designated initialiser: clear and order-independent */
    struct student s2 = { .roll = 2, .name = "Diya", .cgpa = 9.1 };

    printf("%d %s %.1f\n", s1.roll, s1.name, s1.cgpa);
    printf("%d %s %.1f\n", s2.roll, s2.name, s2.cgpa);

    /* array of structs */
    Point pts[3] = { {0, 0}, {3, 4}, {-1, 2} };
    printf("manhattan(pts[0], pts[1]) = %d\n", manhattan(pts[0], pts[1]));

    move_point(&pts[2], 5, 5);
    printf("pts[2] after move = (%d, %d)\n", pts[2].x, pts[2].y);

    /* pointer to struct */
    Point *pp = &pts[1];
    printf("pp->x = %d, (*pp).y = %d\n", pp->x, (*pp).y);

    /* struct assignment copies all members (even arrays inside it!) */
    struct student copy = s1;
    copy.name[0] = 'X';
    printf("original name: %s, copy name: %s\n", s1.name, copy.name);

    printf("sizeof(struct padded)  = %zu\n", sizeof(struct padded));
    printf("sizeof(struct reorder) = %zu  (same members, less padding)\n",
           sizeof(struct reorder));
    return 0;
}
