/*
 * 08_strings.c
 * ------------
 * विषय : C में स्ट्रिंग = NULL कैरेक्टर '\0' पर ख़त्म होने वाला char ऐरे।
 *
 *   char s[] = "CAT";
 *   +-----+-----+-----+------+
 *   | 'C' | 'A' | 'T' | '\0' |    -> 4 बाइट, 3 नहीं!
 *   +-----+-----+-----+------+
 *
 * हम यहाँ strlen/strcpy/strcmp/strcat के अपने संस्करण लिखते हैं, ताकि आप देख सकें
 * कि वे ठीक कैसे काम करते हैं (string.h अंदर यही करता है)।
 */

#include <stdio.h>

/* '\0' तक कैरेक्टर गिनें */
size_t my_strlen(const char *s)
{
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}

/* src को dest में कॉपी करें (dest में पर्याप्त जगह होनी चाहिए!) */
char *my_strcpy(char *dest, const char *src)
{
    size_t i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';          /* टर्मिनेटर कभी न भूलें */
    return dest;
}

/* a<b हो तो <0, बराबर हो तो 0, a>b हो तो >0 लौटाता है (शब्दकोश क्रम) */
int my_strcmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {   /* जब तक बराबर, आगे बढ़ें */
        a++;
        b++;
    }
    /* unsigned char के रूप में तुलना करें ताकि 127 से ऊपर के कैरेक्टर सही चलें */
    return (unsigned char)*a - (unsigned char)*b;
}

/* src को dest के अंत में जोड़ें */
char *my_strcat(char *dest, const char *src)
{
    char *p = dest + my_strlen(dest);  /* dest के '\0' पर छलाँग */
    while (*src != '\0')
        *p++ = *src++;                 /* char कॉपी करें, फिर दोनों पॉइंटर खिसकाएँ */
    *p = '\0';
    return dest;
}

/* दो इंडेक्स से स्ट्रिंग को उसी जगह उलटें */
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
    char a[] = "CAT";                  /* 4 कैरेक्टर का बदला जा सकने वाला ऐरे              */
    const char *lit = "literal";       /* केवल-पढ़ने-योग्य स्ट्रिंग लिटरल का पॉइंटर    */
    char buf[50];                      /* copy/concat के लिए पर्याप्त बड़ा बफ़र        */

    printf("sizeof(a) = %zu, my_strlen(a) = %zu\n", sizeof(a), my_strlen(a));

    my_strcpy(buf, "Hello");
    my_strcat(buf, ", World");
    printf("buf = \"%s\"\n", buf);

    printf("my_strcmp(\"apple\",\"apricot\") = %d (negative => apple first)\n",
           my_strcmp("apple", "apricot"));
    printf("my_strcmp(\"same\",\"same\") = %d\n", my_strcmp("same", "same"));

    my_reverse(a);
    printf("reversed a = %s\n", a);

    /* lit[0] = 'L';  <-- ग़लत: स्ट्रिंग लिटरल बदलना अपरिभाषित व्यवहार है */
    printf("lit = %s\n", lit);

    /* कैरेक्टर छोटे पूर्णांक हैं (ASCII) */
    char ch = 'a';
    printf("'a' = %d, 'a' - 32 = '%c', digit '7' - '0' = %d\n", ch, ch - 32, '7' - '0');

    /* सुरक्षित इनपुट पढ़ना: fgets आकार सीमित रखता है (scanf("%s") ओवरफ़्लो कर सकता है)।
       उदाहरण (चलाया नहीं गया ताकि प्रोग्राम को इनपुट न चाहिए):
         char line[100];
         fgets(line, sizeof line, stdin);
    */
    return 0;
}
