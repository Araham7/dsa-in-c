/* प्रश्न 26: overlap न करने वाले intervals की SORTED सूची में नया interval
 *             insert करें, ज़रूरत पर merge करते हुए। O(n), sorting नहीं चाहिए।
 *   [[1,3],[6,9]] + [2,5] -> [[1,5],[6,9]]
 *   [[1,2],[3,5],[6,7],[8,10],[12,16]] + [4,8] -> [[1,2],[3,10],[12,16]]
 * तीन चरण: new.start से पहले ख़त्म होने वाले intervals कॉपी करें; overlap करने वाले सब merge करें
 * (new को बढ़ाएँ); बाकी कॉपी करें।
 */
#include <stdio.h>
#include <assert.h>

typedef struct { int s, e; } Iv;

int insert(const Iv *v, int n, Iv nw, Iv *out)
{
    int i = 0, k = 0;
    while (i < n && v[i].e < nw.s) out[k++] = v[i++];          /* पूरी तरह पहले */
    while (i < n && v[i].s <= nw.e) {                          /* overlap करता */
        if (v[i].s < nw.s) nw.s = v[i].s;
        if (v[i].e > nw.e) nw.e = v[i].e;
        i++;
    }
    out[k++] = nw;
    while (i < n) out[k++] = v[i++];                           /* पूरी तरह बाद में */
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

    k = insert(b, 5, (Iv){20, 25}, out);       /* अंत में जाता है */
    assert(k == 6 && out[5].s == 20);
    k = insert(NULL, 0, (Iv){1, 1}, out);
    assert(k == 1);
    printf("p26 OK\n");
    return 0;
}
