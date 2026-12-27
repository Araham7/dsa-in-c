/* प्रश्न 24: Broken calculator: X से शुरू, operations "double" (x2) और
 *             "decrement" (-1)। Y तक पहुँचने के न्यूनतम operations?
 *   X=2, Y=3 -> 2 (2 -> 4 -> 3);   X=5, Y=8 -> 2 (5 -> 4 -> 8);   X=3, Y=10 -> 3
 * Inverse operations (सम हो तो आधा, +1) के साथ Y से उल्टा काम करें: जब Y > X,
 * Y सम हो तो आधा करना हमेशा उतना ही अच्छा है, और विषम Y को पहले +1 करना
 * पड़ता है। जब Y <= X, सिर्फ़ decrements बचते हैं: X - Y जोड़ें।  O(log Y)।
 * आगे की ओर greedy ("Y से नीचे हो तो double") ग़लत है - उल्टा नज़रिया ही
 * greedy choice को साफ़ बनाता है।
 * Values पर BFS से जाँचा गया।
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
