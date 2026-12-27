/* made_up_bytes.h: a file in the format of the private ones, put together number by number.
 * In:     numbers and words
 * Out:    file_bytes, with the head that such a file has; and any bytes as a file on the disk */
#pragma once
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CHARACTER_ROOM = 4 << 20 };
static uint8_t file_bytes[CHARACTER_ROOM];
static size_t file_size;

static void put(const void *bytes, size_t size)
{
    if (file_size + size > sizeof file_bytes) { printf("the made-up character is too large\n"); exit(1); }
    memcpy(file_bytes + file_size, bytes, size);
    file_size += size;
}
static void put_number(uint32_t n) { put(&n, sizeof n); }
static void put_float(double f) { float value = (float)f; put(&value, sizeof value); }
static void put_floats(int count, const double *f) { for (int i = 0; i < count; i++) put_float(f[i]); }
static void put_words(const char *text, size_t room)
{
    char words[128] = { 0 };
    strcpy_s(words, sizeof words, text);
    put(words, room);
}

static void number_at(size_t at, uint32_t n) { memcpy(file_bytes + at, &n, sizeof n); }    /* in place of the one that is there */

static uint32_t made_up_checksum(const uint8_t *bytes, size_t size)    /* CRC-32, bit by bit */
{
    uint32_t sum = UINT32_MAX;
    for (size_t i = 0; i < size; i++) {
        sum ^= bytes[i];
        for (int bit = 0; bit < 8; bit++) sum = sum >> 1 ^ (sum & 1 ? 0xEDB88320u : 0);
    }
    return ~sum;
}

/* Writes the file's head, and gives back the checksum in it. */
static uint32_t close_file(const char *mark, uint32_t version)
{
    uint32_t head[3] = { version, (uint32_t)file_size, made_up_checksum(file_bytes + 20, file_size - 20) };
    memcpy(file_bytes, mark, 8);
    memcpy(file_bytes + 8, head, sizeof head);
    return head[2];
}

static void write_file(const wchar_t *folder, const wchar_t *name, const void *bytes, size_t size)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, name);
    FILE *file = _wfopen(path, L"wb");
    if (!file || fwrite(bytes, 1, size, file) != size) { printf("cannot write %ls\n", path); exit(1); }
    fclose(file);
}
