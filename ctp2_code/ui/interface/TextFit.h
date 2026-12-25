#ifndef CTP2_TEXT_FIT_H
#define CTP2_TEXT_FIT_H

#include "c3types.h"
#include "auitypes.h"

class aui_Control;

// Shorten only the label. Retain the source for editing and sorting.
AUI_ERRCODE ui_TruncateString(aui_Control *control, const MBCHAR *str);

#endif
