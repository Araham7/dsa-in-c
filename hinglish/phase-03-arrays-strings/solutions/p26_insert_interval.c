/* Problem 26: Na overlap karne wale intervals ki SORTED list mein naya interval
 *             insert karo, zaroorat par merge karte hue. O(n), sorting nahi chahiye.
 *   [[1,3],[6,9]] + [2,5] -> [[1,5],[6,9]]
 *   [[1,2],[3,5],[6,7],[8,10],[12,16]] + [4,8] -> [[1,2],[3,10],[12,16]]
 * Teen charan: new.start se pehle khatam hone wale intervals copy karo; overlap karne wale sab merge karo
 * (new ko badhao); baaki copy karo.
 */
#include <stdio.h>
#include <assert.h>

typedef struct { int s, e; } Iv;

int insert(const Iv *v, int n, Iv nw, Iv *out)
{
    int i = 0, k = 0;
    while (i < n && v[i].e < nw.s) out[k++] = v[i++];          /* poori tarah pehle */
    while (i < n && v[i].s <= nw.e) {                          /* overlap karta */
        if (v[i].s < nw.s) nw.s = v[i].s;
        if (v[i].e > nw.e) nw.e = v[i].e;
        i++;
    }
    out[k++] = nw;
    while (i < n) out[k++] = v[i++];                           /* poori tarah baad mein */
    return k;
}

int main(void)
{
    Iv out[10];
    Iv a[] = { {1, 3}, {6, 9} };
    int k = insert(a, 2, (Iv){2, 5}, out);
    assert(k == 2 && out[0].s == 1 && out[0].e == 5 && out[1].s == 6);

    Iv b[] = { {1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16} };
    k = insert(b, 5, (Iv){4, 8}, out);
    assert(k == 3 && out[1].s == 3 && out[1].e == 10 && out[2].s == 12);

    k = insert(b, 5, (Iv){20, 25}, out);       /* aakhir mein jaata hai */
    assert(k == 6 && out[5].s == 20);
    k = insert(NULL, 0, (Iv){1, 1}, out);
    assert(k == 1);
    printf("p26 OK\n");
    return 0;
}
