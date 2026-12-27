/*
 * 19_undo_redo.c
 * --------------
 * বিষয় : দুটি stack দিয়ে UNDO / REDO - text editor এভাবেই করে।
 *
 *   type "x"  : action UNDO-তে push, redo stack খালি করো
 *   undo      : UNDO থেকে pop, তার প্রভাব উল্টাও, REDO-তে push
 *   redo      : REDO থেকে pop, আবার প্রয়োগ, UNDO-তে push
 * কিছু undo-র পর নতুন action REDO খালি করে (history-র সেই শাখা গেল)।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char ch; } Action;            /* action = "একটি অক্ষর যোগ" */

static char text[256];
static int len;
static Action undo_s[256], redo_s[256];
static int undo_top, redo_top;

void type_char(char c)
{
    text[len++] = c; text[len] = '\0';
    undo_s[undo_top++] = (Action){c};
    redo_top = 0;                              /* নতুন action redo history বাতিল করে */
}

int undo(void)
{
    if (!undo_top) return 0;
    Action a = undo_s[--undo_top];
    text[--len] = '\0';                        /* "append"-এর উল্টো = শেষ char সরাও */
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
    assert(!redo());                          /* typing redo history খালি করেছে */
    while (undo())
        ;                                     /* সব undo করো */
    assert(strcmp(text, "") == 0);
    while (redo())
        ;                                     /* সব redo করো */
    assert(strcmp(text, "hellp") == 0);
    printf("final text: %s\n", text);
    return 0;
}
