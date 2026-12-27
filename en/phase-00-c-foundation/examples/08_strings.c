/*
 * 08_strings.c
 * ------------
 * Topic : Strings in C = array of char ending with the NULL character '\0'.
 *
 *   char s[] = "CAT";
 *   +-----+-----+-----+------+
 *   | 'C' | 'A' | 'T' | '\0' |    -> 4 bytes, not 3!
 *   +-----+-----+-----+------+
 *
 * We write our OWN versions of strlen/strcpy/strcmp/strcat here, so you see
 * exactly how they work (this is what string.h does internally).
 */

#include <stdio.h>

/* Count characters until '\0' */
size_t my_strlen(const char *s)
{
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

/* Copy src into dest (dest must have enough space!) */
char *my_strcpy(char *dest, const char *src)
{
    size_t i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';          /* never forget the terminator */
    return dest;
}

/* Returns <0 if a<b, 0 if equal, >0 if a>b (dictionary order) */
int my_strcmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {   /* walk while equal */
        a++;
        b++;
    }
    /* compare as unsigned char so characters above 127 behave correctly */
    return (unsigned char)*a - (unsigned char)*b;
}

/* Append src at the end of dest */
char *my_strcat(char *dest, const char *src)
{
    char *p = dest + my_strlen(dest);  /* jump to dest's '\0' */
    while (*src != '\0')
        *p++ = *src++;                 /* copy char, then move both pointers */
    *p = '\0';
    return dest;
}

/* Reverse a string in place using two indices */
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
    char a[] = "CAT";                  /* modifiable array of 4 chars              */
    const char *lit = "literal";       /* pointer to a READ-ONLY string literal    */
    char buf[50];                      /* big enough buffer for copy/concat        */

    printf("sizeof(a) = %zu, my_strlen(a) = %zu\n", sizeof(a), my_strlen(a));

    my_strcpy(buf, "Hello");
    my_strcat(buf, ", World");
    printf("buf = \"%s\"\n", buf);

    printf("my_strcmp(\"apple\",\"apricot\") = %d (negative => apple first)\n",
           my_strcmp("apple", "apricot"));
    printf("my_strcmp(\"same\",\"same\") = %d\n", my_strcmp("same", "same"));

    my_reverse(a);
    printf("reversed a = %s\n", a);

    /* lit[0] = 'L';  <-- WRONG: modifying a string literal is undefined behaviour */
    printf("lit = %s\n", lit);

    /* Characters are small integers (ASCII) */
    char ch = 'a';
    printf("'a' = %d, 'a' - 32 = '%c', digit '7' - '0' = %d\n", ch, ch - 32, '7' - '0');

    /* Safe input reading: fgets limits the size (scanf("%s") can overflow).
       Example (not executed so the program needs no input):
         char line[100];
         fgets(line, sizeof line, stdin);
    */
    return 0;
}
