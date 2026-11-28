#include "document.h"




void initialize_document(Document* document)
{
    document->first_line = NULL;
    document->last_line = NULL;
    document->cursor_line = NULL;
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
    if(document->first_line == NULL){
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