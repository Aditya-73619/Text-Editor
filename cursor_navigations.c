#include "cursor_navigations.h"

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