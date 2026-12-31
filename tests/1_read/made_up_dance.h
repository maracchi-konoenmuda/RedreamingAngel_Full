/* made_up_dance.h: a made-up dance in a folder of its own, build/tools/read.exe called on it, and what it says.
 * In:     build/tools/read.exe
 * Out:    said: what it said; notes: which programs it called */
#pragma once
#include "made_up_models.h"

static wchar_t HERE[MAX_PATH];         /* build\tests\made-up-<test>: each test has a folder of its own, as they run at the same time */
enum { FIRST = 130, FRAMES = 100 };    /* bar 3, from 2.5 to 3.5 s, and 20 frames on either side */
static int passed, failed;
static char said[65536], notes[65536];

static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\nand called:\n%s\n", what, said, notes); }
}

static const wchar_t *at(const wchar_t *name)
{
    static wchar_t paths[4][MAX_PATH];
    static int next;
    wchar_t *path = paths[next++ % 4];
    swprintf_s(path, MAX_PATH, L"%s\\%s", HERE, name);
    return path;
}
static size_t read_file(const wchar_t *name, void *bytes, size_t room)    /* 0 if it is not there */
{
    FILE *file = _wfopen(at(name), L"rb");
    size_t size = file ? fread(bytes, 1, room, file) : 0;
    if (file) fclose(file);
    return size;
}
static void write_text(const wchar_t *name, const char *text)
{
    FILE *file = _wfopen(at(name), L"wb");
    if (file) { fputs(text, file); fclose(file); }
}
static int is_there(const wchar_t *name) { return GetFileAttributesW(at(name)) != INVALID_FILE_ATTRIBUTES; }
static void make(const wchar_t *folder) { CreateDirectoryW(at(folder), NULL); }

/* Only in the test's own folder, and only what a run puts there. */
static void empty(const wchar_t *folder)
{
    wchar_t path[MAX_PATH];
    WIN32_FIND_DATAW found;
    swprintf_s(path, MAX_PATH, L"%s\\*", at(folder));
    HANDLE search = FindFirstFileW(path, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileW(search, &found)) {
        if (!wcscmp(found.cFileName, L".") || !wcscmp(found.cFileName, L"..")) continue;
        swprintf_s(path, MAX_PATH, L"%s\\%s", folder, found.cFileName);
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) empty(path);
        else DeleteFileW(at(path));
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    RemoveDirectoryW(at(folder));
}

static int run_with(const char *fault, const char *options)
{
    char command[2048];
    SetEnvironmentVariableA("MADE_UP_FAULT", fault);
    DeleteFileW(at(L"notes.txt"));
    sprintf_s(command, sizeof command, "\"build\\tools\\read.exe --data %ls\\data --dance %ls\\dance.txt %s >%ls\\said.txt 2>&1\"", HERE, HERE, options, HERE);
    int code = system(command);
    said[read_file(L"said.txt", said, sizeof said - 1)] = 0;
    notes[read_file(L"notes.txt", notes, sizeof notes - 1)] = 0;
    return code;
}
static int run(const char *fault, const char *options, const char *section)
{
    char all[1024];
    sprintf_s(all, sizeof all, "--around 20 %s \"%s\"", options, section);
    return run_with(fault, all);
}
static int says(const char *words) { return strstr(said, words) != NULL; }
static int calls(const char *word)
{
    int count = 0;
    for (const char *from = notes; (from = strstr(from, word)) != NULL; from++) count++;
    return count;
}

static const char WHO[] = "# seconds, who, two places\n2.6 Ada 660 400 660 600\n2.600 Bea Two  1060 400 1060 600\n3.4 Ada 660 400 660 600\n";

static void set_up(void)
{
    static const wchar_t *const FOLDERS[] = { L"", L"data", L"data\\1", L"data\\3_measures", L"data\\7_read_again", L"models", L"models\\env", L"models\\env\\Scripts",
                                              L"models\\env-sam3", L"models\\env-sam3\\Scripts", L"bin" };
    static const wchar_t *const PLAYED[] = { L"models\\env\\Scripts\\python.exe", L"models\\env-sam3\\Scripts\\python.exe", L"bin\\ffmpeg.exe" };
    wchar_t own[MAX_PATH], full[MAX_PATH], path[32768], before[32000];
    char models[MAX_PATH * 3];
    GetModuleFileNameW(NULL, own, MAX_PATH);
    swprintf_s(HERE, MAX_PATH, L"build\\tests\\made-up-%.*s", (int)wcscspn(wcsrchr(own, L'\\') + 1, L"."), wcsrchr(own, L'\\') + 1);
    for (int i = 0; i < _countof(FOLDERS); i++) make(FOLDERS[i]);
    for (int i = 0; i < _countof(PLAYED); i++) CopyFileW(own, at(PLAYED[i]), FALSE);
    GetFullPathNameW(at(L"models"), MAX_PATH, full, NULL);
    WideCharToMultiByte(CP_UTF8, 0, full, -1, models, sizeof models, NULL, NULL);
    write_text(L"data\\7_read_again\\models.txt", models);
    write_text(L"data\\1\\song.wav", "a song");
    write_text(L"data\\1\\video.mp4", "a video");
    write_text(L"data\\3_measures\\camera.json", "{\n \"focal\": 1000,\n \"middle\": [\n  950,\n  540\n ]\n}");
    write_text(L"data\\7_read_again\\who-is-who.txt", WHO);
    write_text(L"dance.txt", "name Made up\nsong 1/song.wav\nvideo 1/video.mp4\ntempo 240\nbeats 4\nfirst-bar 0.5\nbegins 0\nsection 1-2 open Start\nsection 3-3 open Middle\n"
                             "section 4-6 open Late\nsection 7-9 open After\ndancer Ada\nmark 0 0\nfile a\ndance b\ndancer Bea Two\nmark 1 0\nfile c\ndance d\n");
    GetFullPathNameW(at(L"notes.txt"), MAX_PATH, full, NULL);
    SetEnvironmentVariableW(L"MADE_UP_NOTES", full);
    GetFullPathNameW(at(L"bin"), MAX_PATH, full, NULL);
    GetEnvironmentVariableW(L"PATH", before, _countof(before));
    swprintf_s(path, _countof(path), L"%s;%s", full, before);
    SetEnvironmentVariableW(L"PATH", path);
}
