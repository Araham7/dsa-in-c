/*
 * 08_strings.c
 * ------------
 * Topic : C mein strings = NULL character '\0' par khatam hone wala char array.
 *
 *   char s[] = "CAT";
 *   +-----+-----+-----+------+
 *   | 'C' | 'A' | 'T' | '\0' |    -> 4 bytes, 3 nahi!
 *   +-----+-----+-----+------+
 *
 * Hum yahan strlen/strcpy/strcmp/strcat ke APNE versions likhte hain, taaki aap dekh sako
 * ki wo theek kaise kaam karte hain (string.h andar yahi karta hai).
 */

#include <stdio.h>

/* '\0' tak characters gino */
size_t my_strlen(const char *s)
{
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

/* src ko dest mein copy karo (dest mein kaafi jagah honi chahiye!) */
char *my_strcpy(char *dest, const char *src)
{
    size_t i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';          /* terminator kabhi mat bhoolo */
    return dest;
}

/* a<b ho to <0, barabar ho to 0, a>b ho to >0 return karta hai (dictionary kram) */
int my_strcmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {   /* jab tak barabar, aage badho */
        a++;
        b++;
    }
    /* unsigned char ke roop mein compare karo taaki 127 se upar ke characters sahi chalein */
    return (unsigned char)*a - (unsigned char)*b;
}

/* src ko dest ke end mein jodo */
char *my_strcat(char *dest, const char *src)
{
    char *p = dest + my_strlen(dest);  /* dest ke '\0' par chhalaang */
    while (*src != '\0')
        *p++ = *src++;                 /* char copy karo, phir dono pointers khiskao */
    *p = '\0';
    return dest;
}

/* Do indices se string ko in place reverse karo */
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
    char a[] = "CAT";                  /* 4 chars ka badla ja sakne wala array              */
    const char *lit = "literal";       /* READ-ONLY string literal ka pointer    */
    char buf[50];                      /* copy/concat ke liye kaafi bada buffer        */

    printf("sizeof(a) = %zu, my_strlen(a) = %zu\n", sizeof(a), my_strlen(a));

    my_strcpy(buf, "Hello");
    my_strcat(buf, ", World");
    printf("buf = \"%s\"\n", buf);

    printf("my_strcmp(\"apple\",\"apricot\") = %d (negative => apple first)\n",
           my_strcmp("apple", "apricot"));
    printf("my_strcmp(\"same\",\"same\") = %d\n", my_strcmp("same", "same"));

    my_reverse(a);
    printf("reversed a = %s\n", a);

    /* lit[0] = 'L';  <-- GALAT: string literal badalna undefined behaviour hai */
    printf("lit = %s\n", lit);

    /* Characters chhote integers hain (ASCII) */
    char ch = 'a';
    printf("'a' = %d, 'a' - 32 = '%c', digit '7' - '0' = %d\n", ch, ch - 32, '7' - '0');

    /* Safe input padhna: fgets size ki seema rakhta hai (scanf("%s") overflow kar sakta hai).
       Example (chalaya nahi gaya taaki program ko input na chahiye):
         char line[100];
         fgets(line, sizeof line, stdin);
    */
    return 0;
}
