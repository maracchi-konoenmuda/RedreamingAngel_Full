/* compiled.h: a stretch of the dance that stands in code is compiled at once when somebody has changed it, so that a wish written there shows without build.cmd.
 * In:     the file with the code; build/obj/code.txt, in which build.cmd says where the compiler is and what it is told
 * Out:    its library, under a new name each time; or what the compiler says is wrong
 * Test:   tests/2_wish/test_wish_in_code.c */
#pragma once
#include "dance_code.h"

void compiled_begin(void);                           /* from now on every dance's text that is read finds its code so. The compiler is looked for once */
double compiled_took(void);                          /* s; how long compiling took since this was asked the last time; 0 if nothing had changed */
void compiled_end(void);                             /* deletes the libraries that were made */
