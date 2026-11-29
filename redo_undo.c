#include "redo_undo.h"






STATUS save_history_state(Document* document, HistoryNode** stack_top)
{
    HistoryNode* new_node = malloc(sizeof(HistoryNode));

    if(new_node== NULL)         // memory allocation validation
        return e_failure;

    // Initializing the HistoryNode
    new_node->lines = NULL;
    new_node->line_count = 0;
    new_node->cursor_line = 0;
    new_node->cursor_pos = 0;
    new_node->next = NULL;


    // count document lines
    LineNode* temp = document->first_line;

    while(temp){
        new_node->line_count++;
        temp = temp->next;
    }


    if(new_node->line_count > 0){
        new_node->lines = malloc(new_node->line_count * sizeof(char*));

        if(new_node->lines == NULL && new_node->line_count > 0){        // memory allocation validation
            free(new_node);
            printf("Error: Memory allocation failed\n");
            return e_failure;
        }
    }

    int i=0;
    temp = document->first_line;

    while(temp){
        new_node->lines[i] = malloc(strlen(temp->line) + 1);

        if(new_node->lines[i] == NULL){                             // memory allocation validation
            for(int j=0;j<i;j++)                                    // free all lines
                free(new_node->lines[j]);

            free(new_node->lines);  
            free(new_node);

            printf("Memory allocation failed\n");

            return e_failure;
        }

        strcpy(new_node->lines[i], temp->line);
        
        i++;
        temp = temp->next;
    }


    // saving cursor position
    new_node->cursor_line = 0;
    temp = document->first_line;

    while(temp != NULL && temp != document->cursor_line){
        new_node->cursor_line++;
        temp = temp->next;
    }


    new_node->cursor_pos = document->cur_pos;


    // push new_node onto stack top
    new_node->next = *stack_top;
    *stack_top = new_node;


    return e_success;
}


STATUS undo(Document* document)
{
    // if stack is empty
    if(document->undo_stack_top == NULL){
        printf("Error: Nothing to undo\n");
        return e_failure;
    }


    HistoryNode* u_temp = document->undo_stack_top;               // pointer pointing to the top of stack


    // delete current document lines
    LineNode* current = document->first_line;                   // pointer pointing to first line of document

    while(current){
        LineNode* next = current->next;

        free(current->line);
        free(current);

        current = next;
    }

    // Reset document members
    document->first_line = NULL;
    document->last_line = NULL;
    document->cursor_line = NULL;
    document->cur_pos = 0;


    // Restore document lines
    for(int i=0 ; i < u_temp->line_count ; i++)
    {
        if(insert_line(document, u_temp->lines[i]) == e_failure){

            // Delete the document
            LineNode* current = document->first_line;

            while(current){
                LineNode* next = current->next;

                free(current->line);
                free(current);

                current = next;
            }

            document->first_line = NULL;
            document->last_line = NULL;
            document->cursor_line = NULL;
            document->cur_pos = 0;


            printf("Error: Unable to restore the document\n");
            return e_failure;
        }
    }

    // Restore cursor position of document
    document->cursor_line = document->first_line;

    for(int i=0; i < u_temp->cursor_line ; i++){
        if(document->cursor_line != NULL)
            document->cursor_line = document->cursor_line->next;
    }

    document->cur_pos = u_temp->cursor_pos;


    // Remove stack top and move to next node of stack
    document->undo_stack_top = u_temp->next;                  // Move to the next node

    for(int i=0 ; i < u_temp->line_count ; i++)               // free each line
        free(u_temp->lines[i]);

    free(u_temp->lines);                                      // free 'lines' member
    free(u_temp);                                             // free node

    return e_success;
}

STATUS save_undo_state(Document* document)
{
    if(save_history_state(document, &document->undo_stack_top) == e_failure)
        return e_failure;

    return e_success;
}

STATUS discard_undo_stack(Document* document)
{
    // if stack empty
    if(document->undo_stack_top == NULL)
        return e_failure;

    HistoryNode* temp = document->undo_stack_top;
    document->undo_stack_top = document->undo_stack_top->next;              // move top

    for(int i=0; i < temp->line_count ; i++)                                // free each line
        free(temp->lines[i]);

    free(temp->lines);
    free(temp);

    return e_success;
}


STATUS save_redo_state(Document* document)
{
    if(save_history_state(document, &document->redo_stack_top) == e_failure)
        return e_failure;

    return e_success;
}