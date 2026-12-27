/*
 * 17_static_pool_list.c
 * ---------------------
 * विषय : Malloc के बिना linked list - nodes एक निश्चित ऐरे में रहते हैं और 'next'
 *         पॉइंटर की बजाय एक INDEX है (-1 का अर्थ NULL)।
 *
 * क्यों: embedded firmware अक्सर malloc मना करता है (fragmentation, heap नहीं, सख़्त
 * real-time गारंटी)। N nodes का pool और न इस्तेमाल हुए slots की FREE LIST देती है
 * पूरी तरह अनुमानित मेमोरी के साथ O(1) allocate और release।
 *
 *   pool:   [0] [1] [2] [3] [4] ...
 *   free list: 0 -> 1 -> 2 -> 3 -> ... (शुरू में हर slot ख़ाली)
 *   alloc = free list से pop,  release = वापस उस पर push
 */

#include <stdio.h>
#include <assert.h>

#define POOL 8
#define NIL (-1)

typedef struct { int data, next; } Slot;

static Slot pool[POOL];
static int free_head;

void pool_init(void)
{
    for (int i = 0; i < POOL - 1; i++) pool[i].next = i + 1;   /* सभी slots जोड़ें */
    pool[POOL - 1].next = NIL;
    free_head = 0;
}

int pool_alloc(int value)
{
    if (free_head == NIL) return NIL;           /* pool ख़त्म */
    int i = free_head;
    free_head = pool[i].next;
    pool[i].data = value;
    pool[i].next = NIL;
    return i;
}

void pool_release(int i) { pool[i].next = free_head; free_head = i; }

/* indices पर list ऑपरेशन */
void push_front(int *head, int v)
{
    int n = pool_alloc(v);
    assert(n != NIL);
    pool[n].next = *head;
    *head = n;
}

int remove_value(int *head, int v)
{
    for (int *link = head; *link != NIL; link = &pool[*link].next)
        if (pool[*link].data == v) {
            int dead = *link;
            *link = pool[dead].next;
            pool_release(dead);
            return 1;
        }
    return 0;
}

int count_free(void) { int c = 0; for (int i = free_head; i != NIL; i = pool[i].next) c++; return c; }

int main(void)
{
    pool_init();
    int head = NIL;
    for (int v = 1; v <= 5; v++) push_front(&head, v * 10);
    printf("list: ");
    for (int i = head; i != NIL; i = pool[i].next) printf("%d(slot %d) ", pool[i].data, i);
    printf("\n");
    assert(count_free() == POOL - 5);
    assert(remove_value(&head, 30) && !remove_value(&head, 99));
    assert(count_free() == POOL - 4);
    push_front(&head, 99);                       /* release किया slot दोबारा इस्तेमाल करता है */
    for (int v = 0; v < 3; v++) push_front(&head, v);
    assert(count_free() == 0 && pool_alloc(1) == NIL);   /* ख़त्म: report हुआ, क्रैश नहीं */
    printf("pool full, free slots = %d\n", count_free());
    return 0;
}
