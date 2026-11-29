#include "text_editor.h"

STATUS display_help()
{
    printf("\nText Editor Commands\n");
    printf("insert              -> Create new blank line\n");
    printf("insert <text>       -> Insert Text\n");
    printf("delete <num_chars>  -> Delete Characters\n");
    printf("undo                -> Undo Operation\n");
    printf("redo                -> Redo Operation\n");
    printf("print               -> Display Document\n");
    printf("help                -> Display Commands\n");
    printf("exit                -> Exit editor\n");


    return e_success;
}

STATUS start_text_editor(Document* document)
{
    initialize_document(document);

    printf("=========================================================\n");
    printf("                    TEXT EDITOR V1.0\n");
    printf("=========================================================\n");

    char command[COMMAND_SIZE];

    while(1)
    {
        printf("-------------------------------\n");
        printf("Enter Command: ");
        fgets(command, sizeof(command), stdin);
        printf("\n");

        // find index of '\n' and replace it with '\0'
        command[strcspn(command,"\n")] = '\0';

        // Exiting Text Editor
        if(strcmp(command,"exit") == 0){
            close_file(document);
            printf("Exiting Text Editor...\n");
            break;
        }

        // display commands
        else if(strcmp(command,"help") == 0)
            display_help();

        // insert blank line
        else if(strcmp(command,"insert") == 0){
            if(save_undo_state(document) == e_success){
                if(insert_line(document, "") == e_success){
                    clear_history_stack(&document->redo_stack_top);
                    printf("Blank line inserted successfully\n");
                }
                else{
                    discard_undo_stack(document);
                    printf("Error: Failed to insert blank line\n");
                }
            }
            else
                printf("Error: Unable to save undo state\n");
        }

        // insert <text>
        else if(strncmp(command,"insert ",7) == 0){
            char* text = command + 7;

            if(save_undo_state(document) == e_success){
                if(insert_line(document,text) == e_success){
                    clear_history_stack(&document->redo_stack_top);
                    printf("Text inserted successfully\n");
                }
                else{
                    discard_undo_stack(document);
                    printf("Error: Failed to insert Text\n");
                }
            }
            else
                printf("Error: Unable to save undo state\n");
        }

        // print
        else if(strcmp(command,"print") == 0)
            print_document(document);
        
        // delete
        else if(strncmp(command, "delete ", 7) == 0){
            int num_char = atoi(command + 7);
            
            if(save_undo_state(document) == e_success){
                if(delete_char(document, num_char) == e_success){
                    clear_history_stack(&document->redo_stack_top);
                    printf("Characters delted succesfully\n");
                }
                else{
                    discard_undo_stack(document);
                    printf("Error: Delete count too large\n");
                }
            }
            else
                printf("Error: Unable to save undo state\n");
        }

        // move_cursor left
        else if(strcmp(command,"left") == 0){
            if(move_left(document) == e_success)
                printf("Cursor moved left successfully\n");
            else 
                printf("Error: Unable to move the cursor\n");
        }

        // move_cursor right
        else if(strcmp(command,"right") == 0){
            if(move_right(document) == e_success)
                printf("Cursor moved right successfully\n");
            else 
                printf("Error: Unable to move the cursor\n");
        }

        // move_cursor sol (start of line)
        else if(strcmp(command,"sol") == 0){
            if(move_sol(document) == e_success)
                printf("Cursor moved to the start of line successfully\n");
            else
                printf("Error: Unable to move the cursor\n");
        }

        // move_cursor eol (end of line)
        else if(strcmp(command,"eol") == 0){
            if(move_eol(document) == e_success)
                printf("Cursor moved to the end of line successfully\n");
            else
                printf("Error: Unable to move the cursor\n");
        }

        // move_cursor sof (start of file)
        else if(strcmp(command,"sof") == 0){
            if(move_sof(document) == e_success)
                printf("Cursor moved to the start of file successfully\n");
            else    
                printf("Error: Unable to move the cursor\n");
        }

        // move_cursor eof (end of file)
        else if(strcmp(command,"eof") == 0){
            if(move_eof(document) == e_success)
                printf("Cursor moved to the end of file successfully\n");
            else
                printf("Error: Unable to move the cursor\n");
            
        }

        // move_cursor up (by 1 line)
        else if(strcmp(command,"up") == 0){
            if(move_up(document) == e_success)
                printf("Cursor moved up successfully\n");
            else
                printf("Error: Unable to move the cursor\n");
        }

        // move_cursor down (by 1 line)
        else if(strcmp(command,"down") == 0){
            if(move_down(document) == e_success)
                printf("Cursor moved down successfully\n");
            else
                printf("Error: Unable to move the cursor\n");
        }

        // copy 
        else if(strncmp(command,"copy ",5) == 0){
            int start_pos, end_pos;

            sscanf(command + 5, "%d %d" ,&start_pos, &end_pos);
            
            if(copy_text(document,start_pos,end_pos) == e_success)
                printf("Text copied successfully\n");
            else
                printf("Error: Unable to copy the text\n");
        }

        // paste
        else if(strcmp(command,"paste") == 0){
            if(save_undo_state(document) == e_success){
                if(paste_text(document) == e_success){
                    clear_history_stack(&document->redo_stack_top);
                    printf("Text pasted successfully\n");
                }
                else{
                    discard_undo_stack(document);    
                    printf("Error: Unable to paste the text\n");
                }
            }
            else
                printf("Error: Unable to save undo state\n");
        }

        // cut
        else if(strncmp(command,"cut ", 4) == 0){
            int start_pos, end_pos;

            sscanf(command + 4, "%d %d" , &start_pos, &end_pos);

            if(save_undo_state(document) == e_success){
                if(cut_text(document, start_pos, end_pos) == e_success){
                    clear_history_stack(&document->redo_stack_top);
                    printf("Text cut is successfull\n");
                }
                else{
                    discard_undo_stack(document);
                    printf("Error: Unable to cut the text\n");
                }
            }
            else
                printf("Error: Unable to save undo state\n");
        }

        // find (find text)
        else if(strncmp(command,"find ", 5) == 0)
            find_text(document, command + 5);
        
        // replace (text replacement)
        else if(strncmp(command,"replace ", 8) == 0){
            char old_text[100];
            char new_text[100];

            sscanf(command + 8, "%99s %99s" , old_text, new_text);
            
            if(save_undo_state(document) == e_success){
                if(replace_text(document, old_text, new_text) == e_success){
                    clear_history_stack(&document->redo_stack_top);
                    printf("Text replacement is successful\n");
                }
                else{
                    discard_undo_stack(document);
                    printf("Error: Unable to replace the text\n");
                }
            }
            else
                printf("Error: Unable to save undo state\n");
        }

        // undo
        else if(strcmp(command,"undo") == 0){
            if(undo(document) == e_success)
                printf("Undo is successful\n");
            else
                printf("Error: Unable to perform undo\n");
        }

        // redo
        else if(strcmp(command,"redo") == 0){
            if(redo(document) == e_success)
                printf("Redo is successful\n");
            else
                printf("Error: Unable to perform redo\n");
        }

        // save <file_name>
        else if(strncmp(command, "save ", 5) == 0){
            char* file_name = command + 5;

            if(save_file(document,file_name) == e_success)
                printf("File saved successfully\n");
            else
                printf("Error: Unable to save file\n");
        }

        // open <file_name>
        else if(strncmp(command, "open ", 5) == 0){
            char* file_name = command + 5;

            if(open_file(document,file_name) == e_success)
                printf("File opened successfully\n");
            else
                printf("Error: Unable to open file\n");
        }

        // close 
        else if(strcmp(command, "close") == 0){
            if(close_file(document) == e_success)
                printf("Document closed successfully\n");
            else
                printf("Error: Unable to close file\n");
        }


        
        else 
            printf("Unknown command\n");
    }

    return e_success;
}
