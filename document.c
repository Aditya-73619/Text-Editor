#include "document.h"




void initialize_document(Document* document)
{
    // Initializing all members of document
    document->first_line = NULL;
    document->last_line = NULL;
    document->cursor_line = NULL;

    document->cur_pos = 0;
    
    document->clipboard = NULL;

    document->undo_stack_top = NULL;
    document->redo_stack_top = NULL;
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

STATUS find_text(Document* document, char* search_text)
{
    // if document empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // if search_text is empty
    if(search_text[0] == '\0'){
        printf("Error: Search text cannot be empty\n");
        return e_failure;
    }

    LineNode* temp = document->first_line;
    int line_no = 1;

    while(temp){
        char* col_pos = strstr(temp->line, search_text);

        // text found
        if(col_pos != NULL){
            int col = col_pos - temp->line;

            printf("Text found at line %d and column %d\n",line_no,col);

            return e_success;
        }

        line_no++;
        temp = temp->next;
    }

    printf("Text not found\n");
    return e_failure;
}

STATUS replace_text(Document* document, char* old_text, char* new_text)
{
    // if document is empty
    if(document->first_line == NULL){
        printf("Error: Document is empty\n");
        return e_failure;
    }

    // if new_text is empty
    if(new_text == NULL){
        printf("Error: Search_text cannot be empty\n");
        return e_failure;
    }


    LineNode* temp = document->first_line;

    while(temp){
        char* pos = strstr(temp->line, old_text);

        // text found
        if(pos != NULL){
            int start = pos - temp->line;
            int line_len = strlen(temp->line);
            int old_len = strlen(old_text);
            int new_len = strlen(new_text);

            int new_size = line_len - old_len + new_len;

            char* updated_line = malloc(new_size + 1);

            if(updated_line == NULL)                    // memory allocation validation
                return e_failure;

            // copy content before old text
            strncpy(updated_line,temp->line, start);

            // copy new text
            strcpy(updated_line + start, new_text);

            // copy remaining text (including '\0')
            strcpy(updated_line + start + new_len, pos + old_len);

            free(temp->line);
            temp->line = updated_line;

            // adjust cursor
            if(document->cursor_line == temp){                      // if cursor is int current line
                if(document->cur_pos > start)                       // if cursor pos is > start of old text
                    document->cur_pos = start + new_len;            // move at end of new_text
                else if(document->cur_pos >= start + old_len)       // if cursor pos is at last or beyond
                    document->cur_pos += new_len - old_len;         // move at the end (\0)
            }

            printf("Text replacement Successful\n");
            return e_success;
        }

        temp = temp->next;
    }

    printf("Text to replace not found\n");
    return e_failure;
}