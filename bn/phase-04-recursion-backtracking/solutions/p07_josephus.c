/* সমস্যা 07: Josephus সমস্যা। বৃত্তে n জন (0..n-1 নম্বর); প্রতি
 *             k-তম জনকে সরানো হয়; কে বাঁচে?
 *   J(1, k) = 0
 *   J(n, k) = (J(n-1, k) + k) % n
 * কেন: প্রথম সরানোর পর বাকি n-1 জন একটি নতুন বৃত্ত গড়ে
 * যা k ঘর পরে শুরু; ছোট উত্তরকে k ঘর পিছিয়ে দাও।
 * সরাসরি simulation দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int josephus(int n, int k) { return n == 1 ? 0 : (josephus(n - 1, k) + k) % n; }

int simulate(int n, int k)
{
    int *alive = malloc(n * sizeof *alive), cnt = n, pos = 0;
    if (!alive) return -1;
    for (int i = 0; i < n; i++) alive[i] = i;
    while (cnt > 1) {
        pos = (pos + k - 1) % cnt;                 /* সরানো ব্যক্তির index */
        for (int i = pos; i < cnt - 1; i++) alive[i] = alive[i + 1];
        cnt--;
    }
    int s = alive[0];
    free(alive);
    return s;
}

int main(void)
{
    assert(josephus(7, 3) == 3);                  /* চিরাচরিত: 1-based নম্বরে ব্যক্তি 4 */
    for (int n = 1; n <= 200; n++)
        for (int k = 1; k <= 10; k++) assert(josephus(n, k) == simulate(n, k));
    printf("n=41, k=3: survivor is position %d (1-based)\np07 OK\n", josephus(41, 3) + 1);
    return 0;
}
