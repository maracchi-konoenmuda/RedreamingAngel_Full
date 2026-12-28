/* reason.c: why a file cannot be used, in plain words.
 * In:     words and values, as printf takes them
 * Out:    one sentence
 * Test:   tests/5_play/test_dance.c */
#include "reason.h"
#include <stdarg.h>
#include <stdio.h>

bool refuse(char why[REASON_ROOM], const char *format, ...)
{
    va_list values;
    va_start(values, format);
    _vsnprintf_s(why, REASON_ROOM, _TRUNCATE, format, values);
    va_end(values);
    return false;
}

const char *with_number(const char *format, int number)
{
    static char says[REASON_ROOM];
    _snprintf_s(says, sizeof says, _TRUNCATE, format, number);
    return says;
}
