/*
 * 17_priority_queue_array.c
 * -------------------------
 * Topic : PRIORITY QUEUE - always remove the item with the HIGHEST priority
 *         (not the oldest). Two simple array versions; the fast O(log n) version
 *         with a heap comes in Phase 9.
 *
 *   unsorted array : insert O(1) (append),         remove-max O(n) (scan)
 *   sorted array   : insert O(n) (shift into place), remove-max O(1) (last item)
 *   binary heap    : insert O(log n),               remove-max O(log n)   <- Phase 9
 *
 * Example: a hospital emergency room - the most critical patient is treated
 * first, not the one who arrived first.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char name[12]; int severity; } Patient;

/* sorted array version: kept in increasing severity, max at the end */
typedef struct { Patient p[32]; int n; } PQ;

void pq_insert(PQ *q, Patient x)
{
    int i = q->n - 1;
    while (i >= 0 && q->p[i].severity > x.severity) { q->p[i + 1] = q->p[i]; i--; }   /* shift (stable for ties) */
    q->p[i + 1] = x;
    q->n++;
}

int pq_pop_max(PQ *q, Patient *out)
{
    if (!q->n) return 0;
    *out = q->p[--q->n];
    return 1;
}

int main(void)
{
    PQ er = {.n = 0};
    pq_insert(&er, (Patient){"Ravi", 3});
    pq_insert(&er, (Patient){"Meena", 9});
    pq_insert(&er, (Patient){"Arjun", 5});
    pq_insert(&er, (Patient){"Sana", 9});
    Patient p;
    const char *order[] = {"Sana", "Meena", "Arjun", "Ravi"};
    printf("treatment order: ");
    for (int i = 0; pq_pop_max(&er, &p); i++) {
        printf("%s(%d) ", p.name, p.severity);
        assert(strcmp(p.name, order[i]) == 0);
    }
    printf("\n");
    return 0;
}
