/* video.c: the rehearsal video beside the dance: which of its frames is shown, and into the window with it.
 * In:     the video's frames, and the moment of the song
 * Out:    the frame of that moment, in the window
 * Test:   tests/5_play/test_video.c
 *
 * The video and the song begin together, so the song's moment alone says which frame it is; nothing is counted. */
#include "video.h"
#include "gpu.h"
#include "private_files.h"
#include "report.h"
#include "times.h"
#include "video_file.h"
#include "video_ps.h"
#include "video_vs.h"

static ID3D12PipelineState *pipeline;
static const wchar_t *name;
static struct video_about about;
static bool usable, hidden;
static struct video_frame frame;           /* the one that is to be seen */
static int on_card;                        /* the number of the one in the card's memory; -1 for none */

void video_start(const struct dance_text *text, const wchar_t *data)
{
    wchar_t path[2 * MAX_PATH];
    char why[REASON_ROOM];
    pipeline = gpu_pipeline(video_vs, sizeof video_vs, video_ps, sizeof video_ps, GPU_ON_WINDOW);
    name = text->video;
    on_card = -1;
    if (!private_files_find(data, name, path)) return;
    usable = video_file_open(path, &about, why);
    if (usable) gpu_video_make(about.width, about.height);
    else private_files_cannot_use(name, why);
}

void video_stop(void)
{
    video_file_close();
    ID3D12PipelineState_Release(pipeline);
}

void video_show_or_not(void)
{
    hidden = !hidden;
    if (hidden && usable) video_file_rest();
}

bool video_beside(int *width, int *height)
{
    *width = about.width;
    *height = about.height;
    return usable && !hidden;
}

bool video_wait_for(double moment, struct stretch repeated)
{
    if (!usable || hidden) return false;
    char why[REASON_ROOM];
    struct video_repeated frames = { dance_text_frame_of(repeated.from, about.rate), dance_text_last_frame(repeated.to, about.rate) };
    if (repeated.from == repeated.to) frames = (struct video_repeated){ 0 };
    double since = times_now();
    frame = video_file_take(dance_text_frame_of(moment, about.rate), frames, why);
    if (frame.waited) times_waited(since);
    if (frame.bytes) return frame.waited;
    usable = false;
    private_files_cannot_use(name, why);
    return false;
}

void video_draw(ID3D12GraphicsCommandList *list, struct area area)
{
    if (!usable || hidden || !area.width) return;
    if (frame.number != on_card) gpu_video_change(frame.bytes, about.row);
    on_card = frame.number;
    gpu_draw_into(area.left, area.top, area.width, area.height);
    const struct { int corner[2]; float pixels[2]; int size[2]; } place = {
        { area.left, area.top }, { (float)about.width / (float)area.width, (float)about.height / (float)area.height }, { about.width, about.height } };
    ID3D12GraphicsCommandList_SetPipelineState(list, pipeline);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(list, GPU_ROOT_CONSTANTS, sizeof place / 4, &place, 0);
    ID3D12GraphicsCommandList_DrawInstanced(list, 3, 1, 0, 0);
}

void video_write_down(void)
{
    if (!usable) report_line("video none");
    else if (hidden) report_line("video hidden");
    else report_line("video shown frame %d", frame.number);
}
