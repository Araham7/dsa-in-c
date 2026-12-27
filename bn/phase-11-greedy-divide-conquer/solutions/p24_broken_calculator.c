/* সমস্যা 24: Broken calculator: X থেকে শুরু, operation "double" (x2) আর
 *             "decrement" (-1)। Y-তে পৌঁছাতে ন্যূনতম operation?
 *   X=2, Y=3 -> 2 (2 -> 4 -> 3);   X=5, Y=8 -> 2 (5 -> 4 -> 8);   X=3, Y=10 -> 3
 * Inverse operation (জোড় হলে অর্ধেক, +1) দিয়ে Y থেকে উল্টো কাজ করো: যখন Y > X,
 * Y জোড় হলে অর্ধেক করা সবসময় অন্তত সমান ভালো, আর বিজোড় Y-কে আগে +1 করতে
 * হয়। যখন Y <= X, শুধু decrement বাকি: X - Y যোগ করো।  O(log Y)।
 * সামনের দিকে greedy ("Y-এর নিচে থাকলে double") ভুল - উল্টো দৃষ্টিভঙ্গিই
 * greedy পছন্দকে স্পষ্ট করে।
 * মানের ওপর BFS দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

long long broken_calc(long long X, long long Y)
{
    long long ops = 0;
    while (Y > X) { Y = Y % 2 ? Y + 1 : Y / 2; ops++; }
    return ops + X - Y;
}

static int bfs(int X, int Y)
{
    static int dist[4096];
    int q[4096], h = 0, t = 0;
    memset(dist, -1, sizeof dist);
    dist[X] = 0; q[t++] = X;
    while (h < t) {
        int u = q[h++];
        if (u == Y) return dist[u];
        int nx[2] = {2 * u, u - 1};
        for (int k = 0; k < 2; k++) if (nx[k] >= 1 && nx[k] < 4096 && dist[nx[k]] < 0) { dist[nx[k]] = dist[u] + 1; q[t++] = nx[k]; }
    }
    return -1;
}

int main(void)
{
    assert(broken_calc(2, 3) == 2 && broken_calc(5, 8) == 2 && broken_calc(3, 10) == 3 && broken_calc(1024, 1) == 1023);
    for (int X = 1; X <= 120; X++) for (int Y = 1; Y <= 300; Y++) assert(broken_calc(X, Y) == bfs(X, Y));
    printf("p24 OK\n");
    return 0;
}
