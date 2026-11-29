#ifndef DOCUMENT_H
#define DOCUMENT_H

#include "types.h"

struct stack;
typedef struct stack HistoryNode;

// DLL for lines(text)
typedef struct node{
    char* line;
    struct node* prev;
    struct node* next;

}LineNode;


// Document info
typedef struct{
    LineNode* first_line;           // first line
    LineNode* last_line;            // last line
    LineNode* cursor_line;          // points to the line where the cursor is currently present

    int cur_pos;                    // stores the cursor's character position (column wise) in that line.

    char* clipboard;                // copied text

    HistoryNode* undo_stack_top;    // undo stack
    HistoryNode* redo_stack_top;    // redo stack

}Document;



// initialize document DLL
void initialize_document(Document* document);

// insert empty line
STATUS insert_line(Document* document, char* text);

// display the data
void print_document(Document* document);

// Delete characters
STATUS delete_char(Document* document, int num_chars);

// copy the text
STATUS copy_text(Document* document, int start_pos, int end_pos);

// paste the text
STATUS paste_text(Document* document);

// cut the text
STATUS cut_text(Document* document, int start_pos, int end_pos);

// find the text
STATUS find_text(Document* document, char* search_text);

// replace the text
STATUS replace_text(Document* document, char* old_text, char* new_text);




#endif