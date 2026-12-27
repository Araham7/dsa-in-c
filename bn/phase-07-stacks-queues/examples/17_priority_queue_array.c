/*
 * 17_priority_queue_array.c
 * -------------------------
 * বিষয় : PRIORITY QUEUE - সবসময় সর্বোচ্চ priority-র বস্তু সরাও
 *         (সবচেয়ে পুরোনো নয়)। দুটি সরল অ্যারে সংস্করণ; heap-এর দ্রুত O(log n) সংস্করণ
 *         Phase 9-এ আসে।
 *
 *   unsorted অ্যারে : insert O(1) (যোগ),           remove-max O(n) (scan)
 *   sorted অ্যারে   : insert O(n) (জায়গায় সরাও), remove-max O(1) (শেষ বস্তু)
 *   binary heap    : insert O(log n),               remove-max O(log n)   <- Phase 9
 *
 * উদাহরণ: হাসপাতালের emergency room - সবচেয়ে গুরুতর রোগীর চিকিৎসা আগে
 * হয়, আগে আসা জনের নয়।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char name[12]; int severity; } Patient;

/* sorted অ্যারে সংস্করণ: বাড়ন্ত গুরুত্বে রাখা, max শেষে */
typedef struct { Patient p[32]; int n; } PQ;

void pq_insert(PQ *q, Patient x)
{
    int i = q->n - 1;
    while (i >= 0 && q->p[i].severity > x.severity) { q->p[i + 1] = q->p[i]; i--; }   /* সরাও (সমতায় stable) */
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
