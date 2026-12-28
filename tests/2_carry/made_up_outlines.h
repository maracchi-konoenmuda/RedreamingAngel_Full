/* made_up_outlines.h: the outlines of the made-up dancers, as src/1_read would write them: of each in each picture only the soles.
 * In:     how they dance and what the camera does, by made_up_dancing.h
 * Out:    dancers.outlines beside the readings; or it is taken away again */
#pragma once
#include "made_up_dancing.h"

static void remove_file(const wchar_t *name) { wchar_t path[MAX_PATH]; swprintf_s(path, MAX_PATH, L"%s\\%s", HERE, name); DeleteFileW(path); }
static void remove_outlines(void) { remove_file(L"7_read_again\\Two\\dancers.outlines"); }

/* An oval 9 cm wide and 24 cm long about the middle between ankle and ball. */
static uint8_t mask[540][960];
static uint32_t runs[540 * 960];
static uint8_t outlines[32 << 20];
static void write_outlines_of_soles(void)
{
    size_t size = 20;
    int head[3] = { (int)(atof(READING_BEGINS) * 60 + 0.5), PICTURES, THREE };
    memcpy(outlines + size, head, sizeof head); size += sizeof head;
    for (int who = 0; who < THREE; who++, size += 64) { memset(outlines + size, 0, 64); strcpy_s((char *)outlines + size, 64, MADE_UP[who].name); }
    for (int p = 0; p < PICTURES; p++) for (int who = 0; who < THREE; who++) {
        double t = picture_seconds(p);
        struct dancing d = they_dance(t);
        memset(mask, 0, sizeof mask);
        for (int right = 0; right < 2; right++) for (int i = -40; i <= 40; i++) for (int k = -60; k <= 60; k++) {
            double x = i / 40.0, y = k / 60.0, seen[3];
            struct place ankle = d.at[right * J_RIGHT + J_FOOT], ball = d.at[right * J_RIGHT + J_BALL], ahead = one_long((struct place){ ball.x - ankle.x, 0, ball.z - ankle.z });
            if (x * x + y * y > 1) continue;
            double over_x = 0.045 * x * ahead.z + 0.12 * y * ahead.x, over_z = -0.045 * x * ahead.x + 0.12 * y * ahead.z;
            seen_by_moving_camera((double[]){ MADE_UP[who].mark[0] / atof(STUDIO_LARGER) + (ankle.x + ball.x) / 2 + over_x, ball.y - 0.035, MADE_UP[who].mark[1] / atof(STUDIO_LARGER) + (ankle.z + ball.z) / 2 + over_z }, t, seen);
            int column = (int)((seen[0] / seen[2] * FOCAL + MIDDLE[0]) / 2), row = (int)((seen[1] / seen[2] * FOCAL + MIDDLE[1]) / 2);
            if (column >= 0 && column < 960 && row >= 0 && row < 540) mask[row][column] = 1;
        }
        uint32_t count = 0, length = 0;
        uint8_t inside = 0;
        for (int i = 0; i < 540 * 960; i++, length++) if (mask[0][i] != inside) { runs[count++] = length; length = 0; inside = !inside; }
        runs[count++] = length;
        if (size + (count + 1) * 4 > sizeof outlines) { printf("the made-up outlines are too large\n"); exit(1); }
        memcpy(outlines + size, &count, 4);
        memcpy(outlines + size + 4, runs, count * 4);
        size += (count + 1) * 4;
    }
    uint32_t after_mark[3] = { 1, (uint32_t)size, made_up_checksum(outlines + 20, size - 20) };
    memcpy(outlines, "SUN OUTL", 8);
    memcpy(outlines + 8, after_mark, sizeof after_mark);
    write_file(HERE, L"7_read_again\\Two\\dancers.outlines", outlines, size);
}
