#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H


#include "types.h"
#include "document.h"
#include "cursor_navigations.h"
#include "redo_undo.h"
#include "file_ops.h"




#define COMMAND_SIZE 100

// Display banner
STATUS start_text_editor(Document* document);

// Display commands 
STATUS display_help(void);





#endif