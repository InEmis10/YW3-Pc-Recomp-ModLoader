#ifndef YW3MODLOADER_API_GUI_H
#define YW3MODLOADER_API_GUI_H

// api->gui : la bibliothèque gui (C++) présentée aux mods en C (Yw3Gui, dans yw3mod.h).
#include "yw3mod.h"

const Yw3Gui *api_gui();

// La superposition encadre les rappels YW3_EVENT_FRAME : hors de ce cadre, le dessin ne fait rien.
void api_gui_set_frame(bool in_frame);

#endif // YW3MODLOADER_API_GUI_H
