/* সমস্যা 08: Meeting rooms II: meeting [s, e)-এর জন্য ন্যূনতম ঘর (10-এ শেষ
 *             হওয়া meeting 10-এ শুরু হওয়াটির জন্য ঘর খালি করে)। প্রতিটি meeting-কে
 *             একটি ঘর ASSIGN-ও করো।
 * Assignment সংস্করণ: meeting start অনুযায়ী sort করো; ব্যস্ত ঘরের জন্য (end time, room)-এর
 * MIN-HEAP; প্রতিটি meeting-এর আগে শেষ হওয়া প্রতিটি ঘর খালি করো; ক্ষুদ্রতম নম্বরের
 * ফাঁকা ঘর আবার ব্যবহার করো (ফাঁকা ঘরের আরেকটি min-heap), নইলে
 * নতুন খোলো।  খোলা ঘরের সংখ্যা = উত্তর।
 * যাচাই: উত্তর = যেকোনো মুহূর্তে max overlap; বরাদ্দ কখনো double-book করে না।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { int s, e, id; } M;
static int by_start(const void *a, const void *b) { return ((const M *)a)->s - ((const M *)b)->s; }

int assign_rooms(M *m, int n, int *room)               /* room[id] = room number */
{
    qsort(m, n, sizeof(M), by_start);
    Heap busy = {0}, freeh = {0};                      /* busy key = end * 4096 + room */
    int rooms = 0;
    for (int i = 0; i < n; i++) {
        while (busy.n && heap_top(&busy) / 4096 <= m[i].s) heap_push(&freeh, heap_pop(&busy) % 4096);
        int r = freeh.n ? (int)heap_pop(&freeh) : rooms++;
        room[m[i].id] = r;
        heap_push(&busy, (long long)m[i].e * 4096 + r);
    }
    heap_free(&busy); heap_free(&freeh);
    return rooms;
}

int main(void)
{
    M x[300], orig[300];
    int room[300];
    for (int it = 0; it < 1000; it++) {
        int n = rnd(0, 300);
        for (int i = 0; i < n; i++) { x[i].s = rnd(0, 200); x[i].e = x[i].s + rnd(1, 40); x[i].id = i; orig[i] = x[i]; }
        int got = assign_rooms(x, n, room), most = 0;
        for (int t = 0; t <= 240; t++) { int c = 0; for (int i = 0; i < n; i++) c += orig[i].s <= t && t < orig[i].e; if (c > most) most = c; }
        assert(got == most);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if (room[i] == room[j]) assert(orig[i].e <= orig[j].s || orig[j].e <= orig[i].s);   /* এক ঘরে কোনো সংঘাত নেই */
    }
    printf("p08 OK\n");
    return 0;
}
