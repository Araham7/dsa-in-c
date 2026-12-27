/* Problem 31: StringBuilder - a growable string.
 *             sb_append_char, sb_append_str; capacity doubles when full.
 *             Always keep it '\0'-terminated so sb.data is a valid C string.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct {
    char  *data;
    size_t len;   /* characters stored (without '\0') */
    size_t cap;   /* bytes allocated (including room for '\0') */
} StringBuilder;

int sb_init(StringBuilder *sb)
{
    sb->cap = 8;
    sb->len = 0;
    sb->data = malloc(sb->cap);
    if (!sb->data) return 0;
    sb->data[0] = '\0';
    return 1;
}

/* make sure there is room for 'extra' more characters + '\0' */
static int sb_reserve(StringBuilder *sb, size_t extra)
{
    size_t need = sb->len + extra + 1;
    if (need <= sb->cap) return 1;
    size_t new_cap = sb->cap;
    while (new_cap < need) new_cap *= 2;        /* doubling */
    char *tmp = realloc(sb->data, new_cap);
    if (!tmp) return 0;
    sb->data = tmp;
    sb->cap = new_cap;
    return 1;
}

int sb_append_char(StringBuilder *sb, char c)
{
    if (!sb_reserve(sb, 1)) return 0;
    sb->data[sb->len++] = c;
    sb->data[sb->len] = '\0';
    return 1;
}

int sb_append_str(StringBuilder *sb, const char *s)
{
    size_t n = strlen(s);
    if (!sb_reserve(sb, n)) return 0;
    memcpy(sb->data + sb->len, s, n + 1);       /* +1 copies the '\0' too */
    sb->len += n;
    return 1;
}

void sb_free(StringBuilder *sb) { free(sb->data); sb->data = NULL; sb->len = sb->cap = 0; }

int main(void)
{
    StringBuilder sb;
    assert(sb_init(&sb));
    sb_append_str(&sb, "Data");
    sb_append_char(&sb, ' ');
    sb_append_str(&sb, "Structures in C are fun");
    for (char c = '0'; c <= '9'; c++) sb_append_char(&sb, c);
    printf("\"%s\" len=%zu cap=%zu\n", sb.data, sb.len, sb.cap);
    assert(strcmp(sb.data, "Data Structures in C are fun0123456789") == 0);
    assert(sb.len == strlen(sb.data) && sb.cap > sb.len);
    sb_free(&sb);
    printf("p31 OK\n");
    return 0;
}
