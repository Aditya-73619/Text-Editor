#ifndef DOCUMENT_H
#define DOCUMENT_H

#include "types.h"


// DLL for lines(text)
typedef struct node{
    char* line;
    struct node* prev;
    struct node* next;

}LineNode;


// Document info
typedef struct{
    LineNode* first_line;       // first line
    LineNode* last_line;        // last line
    LineNode* cursor_line;      // points to the line where the cursor is currently present

    int cur_pos;                // stores the cursor's character position (column wise) in that line.

    char* clipboard;            // copied text

}Document;



// initialize document DLL
void initialize_document(Document* document);

// insert empty line
STATUS insert_line(Document* document, char* text);

// display the data
void print_document(Document* document);

// Delete characters
STATUS delete_char(Document* document, int num_chars);

// move cursor left
STATUS move_left(Document* document);

// move cursor right
STATUS move_right(Document* document);

// move cursor to start of line
STATUS move_sol(Document* document);

// move cursor to end of line
STATUS move_eol(Document* document);

// move cursor to start of file
STATUS move_sof(Document* document);

// move cursor to start of file
STATUS move_eof(Document* document);

// move cursor up
STATUS move_up(Document* document);

// move cursor down
STATUS move_down(Document* document);

// copy the text
STATUS copy_text(Document* document, int start_pos, int end_pos);

// paste the text
STATUS paste_text(Document* document);

// cut the text
STATUS cut_text(Document* document, int start_pos, int end_pos);





#endif