/* प्रश्न 06: Unix-style absolute path को सरल करें।
 *   "/home//user/./docs/../pics/" -> "/home/user/pics"
 *   "/../" -> "/",   "/a/b/../../c" -> "/c"
 * '/' पर तोड़ें। हर directory नाम push करें; "." कुछ नहीं करता; ".." pop करता है (अगर
 * संभव हो)। अंत में stack को '/' से जोड़ें।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

void simplify(const char *path, char *out)
{
    char parts[64][64];
    int top = 0;
    for (const char *p = path; *p; ) {
        while (*p == '/') p++;
        const char *q = p;
        while (*q && *q != '/') q++;
        int len = (int)(q - p);
        if (len == 0) break;
        if (len == 1 && p[0] == '.') { /* वहीं रहें */ }
        else if (len == 2 && p[0] == '.' && p[1] == '.') { if (top) top--; }   /* ऊपर जाएँ */
        else { memcpy(parts[top], p, len); parts[top][len] = '\0'; top++; }
        p = q;
    }
    out[0] = '\0';
    if (!top) { strcpy(out, "/"); return; }
    for (int i = 0; i < top; i++) { strcat(out, "/"); strcat(out, parts[i]); }
}

int main(void)
{
    char out[256];
    simplify("/home//user/./docs/../pics/", out); assert(strcmp(out, "/home/user/pics") == 0);
    simplify("/../", out);                        assert(strcmp(out, "/") == 0);
    simplify("/a/b/../../c", out);                assert(strcmp(out, "/c") == 0);
    simplify("/a/./b/../../c/", out);             assert(strcmp(out, "/c") == 0);
    simplify("/...", out);                        assert(strcmp(out, "/...") == 0);   /* "..." एक असली नाम है */
    printf("p06 OK\n");
    return 0;
}
