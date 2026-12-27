/* উদাহরণ 09: Andrew's MONOTONE CHAIN দিয়ে O(n log n)-এ CONVEX HULL।
 *
 * Convex hull হলো সব বিন্দু ধারণকারী ক্ষুদ্রতম convex polygon - কল্পনা করো
 * পেরেকের চারপাশে টানা রাবার ব্যান্ড।
 * 1. বিন্দু (x, y) অনুযায়ী sort করো
 * 2. LOWER hull বাঁ থেকে ডানে বানাও: যতক্ষণ শেষ দুটি বিন্দু আর নতুনটি
 *    left turn বানায় না (cross <= 0), pop করো
 * 3. UPPER hull ডান থেকে বাঁয়ে একইভাবে বানাও
 * ফল: counter-clockwise, edge-এ কোনো collinear বিন্দু নেই।
 * বাস্তব জীবন: game-এ collision shape, GPS বিন্দুর set-এর outline, robot
 * motion planning, finance-এ "frontier" বাছা (efficient portfolio)।
 * যাচাই: প্রতিটি বিন্দু hull-এর ভেতরে বা ওপরে, hull কঠোরভাবে convex আর CCW,
 * আর hull edge-এর সংখ্যা O(n^3) brute force-এর সাথে মেলে: directed pair (a, b)
 * hull edge যদি প্রতিটি বিন্দু ab-র বাঁয়ে থাকে বা segment ab-তে থাকে।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static int cmp(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

int convex_hull(P *p, int n, P *h)                     /* hull size ফেরত দেয়; p sort হয়ে যায় */
{
    qsort(p, n, sizeof(P), cmp);
    int m = 0;
    for (int i = 0; i < n; i++) {                      /* হুবহু duplicate বাদ দাও */
        if (m && p[i].x == p[m - 1].x && p[i].y == p[m - 1].y) continue;
        p[m++] = p[i];
    }
    n = m;
    if (n < 3) { for (int i = 0; i < n; i++) h[i] = p[i]; return n; }
    int k = 0;
    for (int i = 0; i < n; i++) {                      /* lower hull */
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for (int i = n - 2, lower = k + 1; i >= 0; i--) {  /* upper hull */
        while (k >= lower && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    return k - 1;                                      /* প্রথম বিন্দু শেষে আবার যুক্ত হয়েছে */
}

int main(void)
{
    P pts[200], hull[400], orig[200];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 60);
        for (int i = 0; i < n; i++) { pts[i].x = rnd(-10, 10); pts[i].y = rnd(-10, 10); orig[i] = pts[i]; }
        int k = convex_hull(pts, n, hull);
        if (k >= 3) {
            for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], hull[(i + 2) % k]) > 0);   /* কঠোরভাবে convex, CCW */
            for (int j = 0; j < n; j++) for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], orig[j]) >= 0);   /* সব ভেতরে */
            /* brute force: সেই directed pair (a, b) গোনো যেখানে প্রতিটি অন্য আলাদা বিন্দু কঠোরভাবে বাঁয়ে, বা segment ab-তে */
            int edges = 0;
            for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
                if (orig[a].x == orig[b].x && orig[a].y == orig[b].y) continue;
                int ok = 1, dup_a = 0, dup_b = 0;
                for (int c = 0; c < a; c++) if (orig[c].x == orig[a].x && orig[c].y == orig[a].y) dup_a = 1;
                for (int c = 0; c < b; c++) if (orig[c].x == orig[b].x && orig[c].y == orig[b].y) dup_b = 1;
                if (dup_a || dup_b) continue;          /* প্রতিটি আলাদা বিন্দু একবার গোনো */
                for (int c = 0; c < n && ok; c++) {
                    long long cr = cross(orig[a], orig[b], orig[c]);
                    if (cr < 0) ok = 0;
                    if (cr == 0) {                     /* collinear বিন্দু a আর b-এর মাঝে থাকতে হবে */
                        long long dot = (orig[c].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[c].y - orig[a].y) * (orig[b].y - orig[a].y);
                        long long len2 = (orig[b].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[b].y - orig[a].y) * (orig[b].y - orig[a].y);
                        if (dot < 0 || dot > len2) ok = 0;
                    }
                }
                edges += ok;
            }
            assert(edges == k);                        /* hull edge (collinear থামা ছাড়া) */
        }
    }
    printf("convex hull OK\n");
    return 0;
}
