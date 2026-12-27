/*
 * 19_undo_redo.c
 * --------------
 * विषय : दो stacks से UNDO / REDO - text editors ऐसे करते हैं।
 *
 *   type "x"  : action UNDO पर push, redo stack ख़ाली करें
 *   undo      : UNDO से pop, उसका असर उलटें, REDO पर push
 *   redo      : REDO से pop, फिर लगाएँ, UNDO पर push
 * कुछ undos के बाद नया action REDO ख़ाली कर देता है (history की वह शाखा गई)।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char ch; } Action;            /* action = "एक अक्षर जोड़ें" */

static char text[256];
static int len;
static Action undo_s[256], redo_s[256];
static int undo_top, redo_top;

void type_char(char c)
{
    text[len++] = c; text[len] = '\0';
    undo_s[undo_top++] = (Action){c};
    redo_top = 0;                              /* नया action redo history को अमान्य करता है */
}

int undo(void)
{
    if (!undo_top) return 0;
    Action a = undo_s[--undo_top];
    text[--len] = '\0';                        /* "append" का उल्टा = आख़िरी char हटाएँ */
    redo_s[redo_top++] = a;
    return 1;
}

int redo(void)
{
    if (!redo_top) return 0;
    Action a = redo_s[--redo_top];
    text[len++] = a.ch; text[len] = '\0';
    undo_s[undo_top++] = a;
    return 1;
}

int main(void)
{
    for (const char *p = "hello"; *p; p++) type_char(*p);
    undo(); undo();                           assert(strcmp(text, "hel") == 0);
    redo();                                   assert(strcmp(text, "hell") == 0);
    type_char('p');                           assert(strcmp(text, "hellp") == 0);
    assert(!redo());                          /* typing ने redo history ख़ाली कर दी */
    while (undo())
        ;                                     /* सब undo करें */
    assert(strcmp(text, "") == 0);
    while (redo())
        ;                                     /* सब redo करें */
    assert(strcmp(text, "hellp") == 0);
    printf("final text: %s\n", text);
    return 0;
}
