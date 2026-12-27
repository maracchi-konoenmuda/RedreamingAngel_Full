/* video.hlsl: a frame of the rehearsal video, as large as its place in the window.
 * In:     the frame's brightness, and its color at half the size
 * Out:    its colors in the window; at its own size pixel for pixel, and smaller without flicker
 * Test:   tests/5_play/test_video.c */
struct placed {
    int2 corner;                                     /* of its place, in the window's pixels */
    float2 pixels;                                   /* of the frame, for one of the window */
    int2 size;                                       /* of the frame */
};
ConstantBuffer<placed> video : register(b0);
Texture2D<float2> brightness : register(t23);        /* the second is 0 */
Texture2D<float2> color : register(t24);             /* blue, red */

/* One triangle that covers all. */
float4 video_vs(uint id : SV_VertexID) : SV_Position { return float4(id == 1 ? 3 : -1, id == 2 ? -3 : 1, 0, 1); }

/* The mean over a piece of the frame, each pixel by as much of it as lies in the piece: so nothing small is missed, or it would flicker.
 * A piece as large as one pixel lies between four of them where the frame is enlarged, and goes over from one to the next. */
float2 mean(Texture2D<float2> from, float2 middle, float2 piece, int2 size)
{
    float2 low = middle - piece / 2, high = middle + piece / 2, sum = 0;
    float all = 0;
    for (int y = (int)floor(low.y); y < high.y; y++) for (int x = (int)floor(low.x); x < high.x; x++) {
        float2 inside = min(high, float2(x, y) + 1) - max(low, float2(x, y));
        sum += inside.x * inside.y * from.Load(int3(clamp(int2(x, y), 0, size - 1), 0));
        all += inside.x * inside.y;
    }
    return sum / all;
}

/* BT.709 in its limited range: brightness from 16 to 235, colors from 16 to 240. The window takes the colors as the video has them, for the screen. */
float4 video_ps(float4 position : SV_Position) : SV_Target
{
    float2 middle = (position.xy - video.corner) * video.pixels;
    float y = (mean(brightness, middle, max(video.pixels, 1), video.size).x * 255 - 16) / 219;
    /* A color lies at the left one of its two pixels, and between its two rows (H.264's usual place for it). */
    float2 c = (mean(color, middle / 2 + float2(0.25, 0), max(video.pixels / 2, 1), video.size >> 1) * 255 - 128) / 224;
    return float4(y + 1.5748 * c.y, y - 0.187324 * c.x - 0.468124 * c.y, y + 1.8556 * c.x, 1);
}
