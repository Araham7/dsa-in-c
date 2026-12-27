/* प्रश्न 23: int make_range(int n, int **out) n int का ऐरे आवंटित करता है
 *             जो 1..n से भरा हो और उसे 'out' के ज़रिए कॉलर को देता है।
 *             सफलता पर 1, विफलता पर 0 लौटाएँ (और *out = NULL करें)।
 * int** क्यों? फ़ंक्शन को कॉलर का पॉइंटर बदलना है।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int make_range(int n, int **out)
{
    *out = NULL;
    if (n <= 0) return 0;
    int *arr = malloc(n * sizeof *arr);
    if (arr == NULL) return 0;
    for (int i = 0; i < n; i++)
        arr[i] = i + 1;
    *out = arr;                 /* कॉलर का पॉइंटर अब हमारे ब्लॉक की ओर इशारा करता है */
    return 1;
}

int main(void)
{
    int *nums = NULL;
    assert(make_range(5, &nums));
    for (int i = 0; i < 5; i++) assert(nums[i] == i + 1);
    free(nums);                 /* स्वामित्व main को दे दिया गया */

    int *none = (int *)1;       /* कोई भी मान: फ़ंक्शन को इसे NULL करना होगा */
    assert(!make_range(0, &none) && none == NULL);
    printf("p23 OK\n");
    return 0;
}
