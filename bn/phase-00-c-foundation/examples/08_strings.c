/*
 * 08_strings.c
 * ------------
 * বিষয় : C-তে স্ট্রিং = NULL ক্যারেক্টার '\0'-এ শেষ হওয়া char অ্যারে।
 *
 *   char s[] = "CAT";
 *   +-----+-----+-----+------+
 *   | 'C' | 'A' | 'T' | '\0' |    -> 4 বাইট, 3 নয়!
 *   +-----+-----+-----+------+
 *
 * আমরা এখানে strlen/strcpy/strcmp/strcat-এর নিজস্ব সংস্করণ লিখি, যাতে দেখতে পাও
 * ঠিক কীভাবে কাজ করে (string.h ভেতরে এটাই করে)।
 */

#include <stdio.h>

/* '\0' পর্যন্ত ক্যারেক্টার গোনো */
size_t my_strlen(const char *s)
{
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

/* src-কে dest-এ কপি করো (dest-এ যথেষ্ট জায়গা থাকতে হবে!) */
char *my_strcpy(char *dest, const char *src)
{
    size_t i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';          /* টার্মিনেটর কখনো ভুলো না */
    return dest;
}

/* a<b হলে <0, সমান হলে 0, a>b হলে >0 ফেরত দেয় (অভিধান ক্রম) */
int my_strcmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {   /* সমান থাকা পর্যন্ত এগোও */
        a++;
        b++;
    }
    /* unsigned char হিসেবে তুলনা করো যাতে 127-এর ওপরের ক্যারেক্টার ঠিকঠাক চলে */
    return (unsigned char)*a - (unsigned char)*b;
}

/* src-কে dest-এর শেষে জোড়ো */
char *my_strcat(char *dest, const char *src)
{
    char *p = dest + my_strlen(dest);  /* dest-এর '\0'-এ লাফ */
    while (*src != '\0')
        *p++ = *src++;                 /* char কপি করো, তারপর দুটো পয়েন্টার সরাও */
    *p = '\0';
    return dest;
}

/* দুটি ইনডেক্স দিয়ে স্ট্রিং নিজের জায়গায় উল্টাও */
void my_reverse(char *s)
{
    size_t n = my_strlen(s);
    if (n == 0) return;
    size_t i = 0, j = n - 1;
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        i++;
        j--;
    }
}

int main(void)
{
    char a[] = "CAT";                  /* 4টি char-এর বদলানো যায় এমন অ্যারে              */
    const char *lit = "literal";       /* শুধু-পড়া-যায় স্ট্রিং লিটারালের পয়েন্টার    */
    char buf[50];                      /* copy/concat-এর জন্য যথেষ্ট বড় বাফার        */

    printf("sizeof(a) = %zu, my_strlen(a) = %zu\n", sizeof(a), my_strlen(a));

    my_strcpy(buf, "Hello");
    my_strcat(buf, ", World");
    printf("buf = \"%s\"\n", buf);

    printf("my_strcmp(\"apple\",\"apricot\") = %d (negative => apple first)\n",
           my_strcmp("apple", "apricot"));
    printf("my_strcmp(\"same\",\"same\") = %d\n", my_strcmp("same", "same"));

    my_reverse(a);
    printf("reversed a = %s\n", a);

    /* lit[0] = 'L';  <-- ভুল: স্ট্রিং লিটারাল বদলানো অসংজ্ঞায়িত আচরণ */
    printf("lit = %s\n", lit);

    /* ক্যারেক্টার হলো ছোট পূর্ণসংখ্যা (ASCII) */
    char ch = 'a';
    printf("'a' = %d, 'a' - 32 = '%c', digit '7' - '0' = %d\n", ch, ch - 32, '7' - '0');

    /* নিরাপদে ইনপুট পড়া: fgets আকার সীমিত রাখে (scanf("%s") ওভারফ্লো করতে পারে)।
       উদাহরণ (চালানো হয়নি যাতে প্রোগ্রামের ইনপুট না লাগে):
         char line[100];
         fgets(line, sizeof line, stdin);
    */
    return 0;
}
