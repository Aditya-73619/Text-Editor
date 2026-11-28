#ifndef CURSOR_NAVIGATIONS_H
#define CURSOR_NAVIGATIONS_H

#include "document.h"


// move cursor left
STATUS move_left(Document* document);

// move cursor right
STATUS move_right(Document* document);

// move cursor to start of line
STATUS move_sol(Document* document);

// move cursor to end of line
STATUS move_eol(Document* document);

// move cursor to start of file
STATUS move_sof(Document* document);

// move cursor to start of file
STATUS move_eof(Document* document);

// move cursor up
STATUS move_up(Document* document);

// move cursor down
STATUS move_down(Document* document);


#endif