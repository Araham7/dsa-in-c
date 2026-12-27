/*
 * 17_priority_queue_array.c
 * -------------------------
 * विषय : PRIORITY QUEUE - हमेशा सबसे ज़्यादा priority वाली वस्तु हटाएँ
 *         (सबसे पुरानी नहीं)। दो सरल ऐरे संस्करण; heap वाला तेज़ O(log n) संस्करण
 *         Phase 9 में आता है।
 *
 *   unsorted ऐरे : insert O(1) (जोड़ें),           remove-max O(n) (scan)
 *   sorted ऐरे   : insert O(n) (जगह पर खिसकाएँ), remove-max O(1) (आख़िरी वस्तु)
 *   binary heap    : insert O(log n),               remove-max O(log n)   <- Phase 9
 *
 * उदाहरण: अस्पताल का emergency room - सबसे गंभीर मरीज़ का इलाज पहले
 * होता है, पहले आने वाले का नहीं।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char name[12]; int severity; } Patient;

/* sorted ऐरे संस्करण: बढ़ती गंभीरता में रखा, max अंत में */
typedef struct { Patient p[32]; int n; } PQ;

void pq_insert(PQ *q, Patient x)
{
    int i = q->n - 1;
    while (i >= 0 && q->p[i].severity > x.severity) { q->p[i + 1] = q->p[i]; i--; }   /* खिसकाएँ (बराबरी के लिए stable) */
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
