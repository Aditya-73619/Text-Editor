#ifndef FILE_OPS_H
#define FILE_OPS_H

#include "document.h"
#include "redo_undo.h"

// save document data into file
STATUS save_file(Document* document, char* file_name);

// load file data into document
STATUS open_file(Document* document, char* file_name);

// close the document
STATUS close_file(Document* document);

#endif