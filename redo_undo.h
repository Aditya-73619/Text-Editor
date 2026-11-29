#ifndef REDO_UNDO_H
#define REDO_UNDO_H

#include "document.h"


struct stack{
    char ** lines;
    int line_count;
    int cursor_line;
    int cursor_pos;

    struct stack* next;
};





STATUS save_undo_state(Document* document);

// undo operation
STATUS undo(Document* document);

// delete unnecessary snapshots from stack
STATUS discard_undo_stack(Document* document);






#endif