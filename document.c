#include "document.h"




void initialize_document(Document* document)
{
    document->first_line = NULL;
    document->last_line = NULL;
    document->cursor_line = NULL;
    document->clipboard = NULL;
    document->cur_pos = 0;
}

STATUS insert_line(Document* document, char* text)
{
    LineNode* new_node = malloc(sizeof(LineNode));

    if(new_node == NULL)                        // Memory allocation validation
        return e_failure;

    new_node->prev = NULL;
    new_node->next = NULL;


    // Allocate memory for an empty string
    new_node->line = malloc(strlen(text) + 1);

    if(new_node->line == NULL){                 // Memory allocation validation
        free(new_node);
        return e_failure;
    }

    strcpy(new_node->line, text);               // copy the text in line in DLL


    // if document is empty
    if(document->first_line == NULL){
        document->first_line = new_node;
        document->last_line = new_node;
    }
    // if document is not empty
    else{
        new_node->prev = document->last_line;
        document->last_line->next = new_node;
        document->last_line = new_node; 
    }
    
    // update cursor
    document->cursor_line = new_node;           // cursor line pos
    document->cur_pos = strlen(text);           // cursor column wise pos

    return e_success;
}

void print_document(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Document is empty\n");
        printf("Cursor position: Line 1, Column 0\n");
        return;
    }

    // printing the data
    LineNode* temp = document->first_line;
    int line_no = 1;
    int cur_lin_no = 1;

    while(temp){
        printf("Line %d: %s\n",line_no,temp->line);

        if(temp == document->cursor_line)
            cur_lin_no = line_no;
        
        line_no++;
        temp = temp->next;
    }

    printf("Cursor position: Line %d, Column %d\n",cur_lin_no,document->cur_pos);
}

STATUS delete_char(Document* document, int num_chars)
{
    // if document is empty
    if(document->cursor_line == NULL){
        printf("Error: No data in the document\n");
        return e_failure;
    }

    // if wrong num_chars value
    if((num_chars <= 0) || (num_chars > document->cur_pos)){
        printf("Error: Invalid number of characters to be deleted\n");
        return e_failure;
    }

    // deleting num_chars no. of characters from curr pos of cursor
    int start = document->cur_pos - num_chars;
    int len = strlen(document->cursor_line->line);

    for(int i=start ; i <= len - num_chars ; i++){
        document->cursor_line->line[i] = document->cursor_line->line[i + num_chars];
    }

    document->cur_pos = start;
    
    return e_success;
}

STATUS move_left(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // if cursor is in start position
    if(document->cur_pos == 0){
        printf("Error: Cursor is already at the beginning\n");
        return e_failure;
    }

    document->cur_pos--;

    return e_success;
}

STATUS move_right(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // if cursor is already at the end position
    if(document->cur_pos > strlen(document->cursor_line->line)){
        printf("Error: Cursor is already at the end\n");
        return e_failure;
    }

    document->cur_pos++;

    return e_success;
}

STATUS move_sol(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // move cursor to the start of current line
    document->cur_pos = 0;

    return e_success;
}

STATUS move_eol(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // move cursor to the end of current line
    document->cur_pos = strlen(document->cursor_line->line);

    return e_success;
}

STATUS move_sof(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // move cursor to first line
    document->cursor_line = document->first_line;

    // move cursor to beginning of line
    document->cur_pos = 0;

    return e_success; 
}

STATUS move_eof(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // move cursor to first line
    document->cursor_line = document->last_line;

    // move cursor to end of line
    document->cur_pos = strlen(document->cursor_line->line);

    return e_success;
}

STATUS move_up(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // if cursor is already at first line
    if(document->cursor_line == document->first_line){
        printf("Error: Cursor already at the first line\n");
        return e_failure;
    }

    // move cursor to previous line
    document->cursor_line = document->cursor_line->prev;

    // adjust cursor position
    if(document->cur_pos > strlen(document->cursor_line->line))
        document->cur_pos = strlen(document->cursor_line->line);


    return e_success;
}

STATUS move_down(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // if cursor is already at last line
    if(document->cursor_line == document->last_line){
        printf("Error: Cursor already at the last line\n");
        return e_failure;
    }

    // move cursor to previous line
    document->cursor_line = document->cursor_line->next;

    // adjust cursor position
    if(document->cur_pos > strlen(document->cursor_line->line))
        document->cur_pos = strlen(document->cursor_line->line);


    return e_success;
}

STATUS copy_text(Document* document, int start_pos, int end_pos)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }


    int len = strlen(document->cursor_line->line);


    // pos validations
    if(start_pos < 0 || end_pos <= start_pos || end_pos > len){
        printf("Error: Invalid copy positions\n");
        return e_failure;
    }

    // calculate no. of characters to copy
    int size = end_pos - start_pos;

    // allocate memory for clipboard
    char* copied_text = malloc(size + 1);

    if(copied_text == NULL)                     // memory allocation validation
        return e_failure;

    // copy selected characters
    strncpy(copied_text, document->cursor_line->line + start_pos, size);
    copied_text[size] = '\0';

    // clipboard update
    free(document->clipboard);
    document->clipboard = copied_text;

    return e_success;
}

STATUS paste_text(Document* document)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // if clipboard is empty
    if(document->clipboard == NULL){
        printf("Error: Clipboard is empty\n");
        return e_failure;
    }

    int len = strlen(document->cursor_line->line);
    int clip_len = strlen(document->clipboard);

    // memory allocation for updated line
    char* updated_line = malloc(len + clip_len + 1);

    if(updated_line == NULL)                        // memory allocation validation
        return e_failure;


    // copy characters before cursor
    strncpy(updated_line, document->cursor_line->line, document->cur_pos);

    // copy clipboard content
    strcpy(updated_line + document->cur_pos, document->clipboard);

    // copy remaining characters after cursor
    strcpy(updated_line + document->cur_pos + clip_len, document->cursor_line->line + document->cur_pos);

    
    // replace old line
    free(document->cursor_line->line);
    document->cursor_line->line = updated_line;

    // update cursor
    document->cur_pos += clip_len;


    return e_success;
}

STATUS cut_text(Document* document, int start_pos, int end_pos)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    int len = strlen(document->cursor_line->line);

    // validate the positions
    if(start_pos < 0 || end_pos <= start_pos || end_pos > len){
        printf("Error: Invalid cut positions\n");
        return e_failure;
    }

    // copy selected text to clipboard
    if(copy_text(document,start_pos,end_pos) == e_failure) 
        return e_failure;

    
    int size = end_pos - start_pos;

    for(int i=start_pos ; i <= len-size ; i++)
        document->cursor_line->line[i] = document->cursor_line->line[i + size];
    

    // adjust the cursor position
    if(document->cur_pos > start_pos)
        document->cur_pos = start_pos;

    return e_success;
}