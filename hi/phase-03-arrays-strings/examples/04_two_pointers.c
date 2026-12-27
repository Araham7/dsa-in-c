/*
 * 04_two_pointers.c
 * -----------------
 * विषय : एक-दूसरे की ओर चलने वाले two pointers (विपरीत सिरे)।
 *
 * तब काम करता है जब डेटा SORTED (या सममित) हो और हर चरण सुरक्षित रूप से
 * एक सिरा छोड़ सके:
 *   sorted ऐरे में pair sum:  योग बहुत छोटा -> left++ ; बहुत बड़ा -> right--
 *   reverse / palindrome      :  a[l], a[r] स्वैप / तुलना, दोनों हिलाएँ
 * हर चरण एक पॉइंटर हिलाता है, इसलिए अधिकतम n चरण: O(n) समय, O(1) स्थान।
 *
 *   target 9, a = [1 2 4 5 7 11]
 *   l=1 r=11 sum 12 > 9 -> r--
 *   l=1 r=7  sum 8  < 9 -> l++
 *   l=2 r=7  sum 9  मिल गया
 */

#include <stdio.h>
#include <assert.h>

int pair_sum(const int *a, int n, int target, int *i_out, int *j_out)
{
    int l = 0, r = n - 1;
    while (l < r) {
        int s = a[l] + a[r];
        if (s == target) { *i_out = l; *j_out = r; return 1; }
        if (s < target) l++;     /* बड़ा योग चाहिए: सिर्फ़ l को दाएँ हिलाने से मदद मिलेगी */
        else            r--;     /* छोटा योग चाहिए */
    }
    return 0;
}

/* दो sorted ऐरे merge करें: "दो ऐरे पर two pointers" pattern */
int merge(const int *a, int n, const int *b, int m, int *out)
{
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) out[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < n) out[k++] = a[i++];
    while (j < m) out[k++] = b[j++];
    return k;
}

/* Sorted ऐरे में sum < target वाली जोड़ियाँ गिनें, O(n):
   अगर a[l] + a[r] < target, तो a[l] हर index l+1..r के साथ जोड़ी बनाता है */
long long count_pairs_less(const int *a, int n, int target)
{
    long long c = 0;
    int l = 0, r = n - 1;
    while (l < r) {
        if (a[l] + a[r] < target) { c += r - l; l++; }
        else r--;
    }
    return c;
}

int main(void)
{
    int a[] = {1, 2, 4, 5, 7, 11};
    int i, j;
    if (pair_sum(a, 6, 9, &i, &j)) printf("pair for 9: a[%d]=%d + a[%d]=%d\n", i, a[i], j, a[j]);
    assert(pair_sum(a, 6, 9, &i, &j) && a[i] + a[j] == 9);
    assert(!pair_sum(a, 6, 100, &i, &j));

    int b[] = {3, 6, 8};
    int out[9];
    int k = merge(a, 6, b, 3, out);
    printf("merged: ");
    for (int t = 0; t < k; t++) printf("%d ", out[t]);
    printf("\n");

    long long brute = 0;
    for (int x = 0; x < 6; x++) for (int y = x + 1; y < 6; y++) brute += (a[x] + a[y] < 10);
    assert(count_pairs_less(a, 6, 10) == brute);
    printf("pairs with sum < 10: %lld\n", brute);
    return 0;
}
