#ifndef CTP2_TEXT_FIT_H
#define CTP2_TEXT_FIT_H

#include "ctp2_inttypes.h"

class aui_Control;

// Shorten only the label. Retain the source for editing and sorting.
void ui_TruncateString(aui_Control *control, const MBCHAR *str);

#endif
