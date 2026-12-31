/* compiled_code.h: for tests that write a dance's code themselves: compiles a folder of it as build.cmd does, into the library that the programs look for beside it.
 * In:     a folder with .c files; build/obj/code.txt, in which build.cmd says where the compiler is, what it is told, and what the linker is
 * Out:    the_dance.dll in that folder; what the compiler said, in a file beside it */
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What the compiler ended with: 0 if all is right. folder: as seen from the project's folder, with \ in it. */
static int compile_folder(const char *folder)
{
    static char lines[3][1024], command[8192];
    FILE *file = fopen("build\\obj\\code.txt", "r");
    for (int i = 0; file && i < 3; i++) if (fgets(lines[i], sizeof lines[i], file)) lines[i][strcspn(lines[i], "\r\n")] = 0;
    if (file) fclose(file);
    if (!lines[0][0] || !lines[1][0] || !lines[2][0]) return -1;
    sprintf_s(command, sizeof command, "\"\"%s\" %s /Fo\"%s\\\\\" /Fe\"%s\\the_dance.dll\" \"%s\\*.c\" %s >\"%s\\compiler.txt\" 2>&1\"", lines[0], lines[1], folder, folder, folder, lines[2], folder);
    return system(command);
}
