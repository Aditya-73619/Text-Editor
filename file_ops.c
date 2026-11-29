#include "file_ops.h"


STATUS save_file(Document* document, char* file_name)
{
    FILE* fptr = fopen(file_name, "w");

    if(fptr == NULL){                               // file open validation
        printf("Error: File not opened\n");
        return e_failure;
    }

    // write in file
    LineNode* d_temp = document->first_line;

    while(d_temp){
        fprintf(fptr, "%s\n" , d_temp->line);
        
        d_temp = d_temp->next;
    }

    fclose(fptr);

    return e_success;
}


STATUS open_file(Document* document, char* file_name)
{
    FILE* fptr = fopen(file_name, "r");

    if(fptr == NULL){                                   // file open validation
        printf("Error: File not opened\n");
        return e_failure;
    }


    LineNode* d_temp = document->first_line;

    char buffer[1000];

    // data copied form file to document
    while(fgets(buffer, sizeof(buffer), fptr) != NULL){
        buffer[strcspn(buffer, "\n")] = '\0';

        if(insert_line(document, buffer) == e_failure){
            printf("Error: Unable to insert line into document from file\n");
            return e_failure;
        }
    }

    fclose(fptr);

    return e_success;
}


STATUS close_file(Document* document)
{
    // if document is empty
    if(document->first_line == NULL)
        return e_success;

    LineNode* d_temp = document->first_line;

    // free all lines
    while(d_temp){
        LineNode* next = d_temp->next;

        free(d_temp->line);
        free(d_temp);

        d_temp = next;
    }

    // Reset all pointers of document
    document->first_line = NULL;
    document->last_line = NULL;
    document->cursor_line = NULL;
    document->cur_pos = 0;

    // Reset clipboard
    free(document->clipboard);
    document->clipboard = NULL;

    // Clear undo, redo stack history
    clear_history_stack(&document->undo_stack_top);
    clear_history_stack(&document->redo_stack_top);


    return e_success;
}