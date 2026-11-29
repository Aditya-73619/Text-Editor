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


// save all data from document to undo/redo stack
STATUS save_history_state(Document* document, HistoryNode** stack_top);

// save document info in undo stack
STATUS save_undo_state(Document* document);

// undo operation
STATUS undo(Document* document);

// delete unnecessary snapshots(node) from stack
STATUS discard_undo_stack(Document* document);

// save document info in redo stack
STATUS save_redo_state(Document* document);

// redo operation
STATUS redo(Document* document);

// delete unnecessary snapshots(node) from stack
STATUS discard_redo_stack(Document* document);

// Clear the whole undo/redo stack
STATUS clear_history_stack(HistoryNode** stack_top);






#endif