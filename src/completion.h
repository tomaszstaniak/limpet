#ifndef XTERM_COMPLETION_H
#define XTERM_COMPLETION_H
#include "line_editor.h"
#define XCOMP_MAX 128
#define XCOMP_NOTE 80
/* Bounded, caller-owned TAB transaction. Names are decoded UTF-8; matching
 * folds ASCII only. Never evaluates Shell expressions or filesystem patterns. */
typedef struct {
    char directory[XLINE_CAPACITY], prefix[XLINE_CAPACITY];
    char names[XCOMP_MAX][XLINE_CAPACITY];
    char notes[XCOMP_MAX][XCOMP_NOTE];   /* what a word means, or empty */
    char expected[XLINE_CAPACITY];
    size_t start, end, cursor, count, next;
    size_t words;   /* the first `words` names are a command's keywords and
                       allowed words: offered before files, in their own order */
    int command, quoted, limited, applied;
} XCompletion;
int completion_prepare(XCompletion *, const XLineEditor *);
int completion_add(XCompletion *, const char *name, int kind);
/* kind: 0 file/command, 1 directory ('/'), 2 volume/device/assign (':'). */
/* A keyword or allowed word of the command (completion_args.h): sorted
 * among the words, ahead of every file. Add these before the files. */
int completion_add_word(XCompletion *, const char *word);
/* The same with a description, note[0..length), shown beside the word in
 * the list of matches. Cut to XCOMP_NOTE - 1 bytes at a character's end. */
int completion_add_word_note(XCompletion *, const char *word, const char *note, size_t length);
/* The match the last TAB put in: its index, or XCOMP_MAX before the first. */
size_t completion_shown(const XCompletion *);
/* Puts the match with this index in, as a TAB that arrived at it would. */
int completion_pick(XCompletion *, XLineEditor *, size_t index);
int completion_apply(XCompletion *, XLineEditor *, int reverse);
/* Whether the next TAB continues this transaction. Not after its only
 * match was applied: the next TAB then starts at the following word. */
int completion_current(const XCompletion *, const XLineEditor *);
#endif
