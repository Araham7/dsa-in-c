/*
 * 19_undo_redo.c
 * --------------
 * Topic : UNDO / REDO with two stacks - how text editors do it.
 *
 *   type "x"  : push the action on UNDO, CLEAR the redo stack
 *   undo      : pop from UNDO, reverse its effect, push it on REDO
 *   redo      : pop from REDO, apply it again, push it on UNDO
 * Doing a new action after some undos clears REDO (that branch of history is gone).
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

typedef struct { char ch; } Action;            /* action = "append one character" */

static char text[256];
static int len;
static Action undo_s[256], redo_s[256];
static int undo_top, redo_top;

void type_char(char c)
{
    text[len++] = c; text[len] = '\0';
    undo_s[undo_top++] = (Action){c};
    redo_top = 0;                              /* new action invalidates redo history */
}

int undo(void)
{
    if (!undo_top) return 0;
    Action a = undo_s[--undo_top];
    text[--len] = '\0';                        /* reverse "append" = remove last char */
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
    assert(!redo());                          /* redo history was cleared by typing */
    while (undo())
        ;                                     /* undo everything */
    assert(strcmp(text, "") == 0);
    while (redo())
        ;                                     /* redo everything */
    assert(strcmp(text, "hellp") == 0);
    printf("final text: %s\n", text);
    return 0;
}
