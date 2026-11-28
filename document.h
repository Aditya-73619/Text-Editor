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
    LineNode* first_line;
    LineNode* last_line;
    LineNode* cursor_line;      // points to the line where the cursor currently is

    int cur_pos;                // stores the cursor's character position in that line.

}Document;



// initialize document DLL
void initialize_document(Document* document);

// insert empty line
STATUS insert_line(Document* document, char* text);

// display the data
void print_document(Document* document);

// Delete characters
STATUS delete_char(Document* document, int num_chars);


#endif