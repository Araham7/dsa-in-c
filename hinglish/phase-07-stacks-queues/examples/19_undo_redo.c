/*
 * 19_undo_redo.c
 * --------------
 * Topic : Do stacks se UNDO / REDO - text editors aise karte hain.
 *
 *   type "x"  : action UNDO par push, redo stack KHAALI karo
 *   undo      : UNDO se pop, uska asar ulto, REDO par push
 *   redo      : REDO se pop, phir lagao, UNDO par push
 * Kuch undos ke baad naya action REDO khaali kar deta hai (history ki woh shaakha gayi).
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char ch; } Action;            /* action = "ek character jodo" */

static char text[256];
static int len;
static Action undo_s[256], redo_s[256];
static int undo_top, redo_top;

void type_char(char c)
{
    text[len++] = c; text[len] = '\0';
    undo_s[undo_top++] = (Action){c};
    redo_top = 0;                              /* naya action redo history ko amaanya karta hai */
}

int undo(void)
{
    if (!undo_top) return 0;
    Action a = undo_s[--undo_top];
    text[--len] = '\0';                        /* "append" ka ulta = aakhri char hatao */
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
    assert(!redo());                          /* typing ne redo history khaali kar di */
    while (undo())
        ;                                     /* sab undo karo */
    assert(strcmp(text, "") == 0);
    while (redo())
        ;                                     /* sab redo karo */
    assert(strcmp(text, "hellp") == 0);
    printf("final text: %s\n", text);
    return 0;
}
