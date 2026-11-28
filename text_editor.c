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
        printf("\nEnter Command: ");
        fgets(command, sizeof(command), stdin);
        printf("\n");

        // find index of '\n' and replace it with '\0'
        command[strcspn(command,"\n")] = '\0';

        // Exiting Text Editor
        if(strcmp(command,"exit") == 0){
            printf("Exiting Text Editor...\n");
            break;
        }

        else if(strcmp(command,"help") == 0)
            display_help();

        // insert blank line
        else if(strcmp(command,"insert") == 0){
            if(insert_line(document, "") == e_success)
                printf("Blank line inserted successfully\n");
            else
                printf("Error: Failed to insert blank line\n");
        }

        // insert <text>
        else if(strncmp(command,"insert ",7) == 0){
            char* text = command + 7;

            if(insert_line(document,text) == e_success)
                printf("Text inserted successfully\n");
            else
                printf("Error: Failed to insert Text\n");
        }

        // print
        else if(strcmp(command,"print") == 0)
            print_document(document);
        
        // delete
        else if(strncmp(command, "delete ", 7) == 0){
            int num_char = command[7] - '0';
            printf("%d\n",num_char);
            delete_char(document, num_char);
        }



        
        else 
            printf("Unknown command\n");
            
    }

    return e_success;
}
