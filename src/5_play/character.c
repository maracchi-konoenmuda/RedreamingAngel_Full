/* character.c: reads a character's file of the earlier project, and checks what could lead out of it.
 * In:     a .character file, and an .outfit file that goes with it
 * Out:    her bones, textures, materials, parts and face shapes, and two of her clips; the same of her in the other outfit
 * Test:   tests/5_play/test_dance.c */
#include "character.h"
#include <windows.h>
#include <dxgiformat.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The file holds these as they are. */
_Static_assert(sizeof(struct file_head) == 20 && sizeof(struct file_bone) == 108 && sizeof(struct file_texture) == 84, "as in the file");
_Static_assert(sizeof(struct file_material) == 876 && sizeof(struct stuff) == 128 && offsetof(struct file_material, stuffs) == 180, "as in the file");
_Static_assert(sizeof(struct vertex) == 92 && sizeof(struct file_joint) == 52 && sizeof(struct file_patch) == 12, "as in the file");
_Static_assert(sizeof(struct file_part) == 112 && sizeof(struct file_shape) == 72 && sizeof(struct file_shift) == 16, "as in the file");
_Static_assert(sizeof(struct file_clip) == 556 && sizeof(struct file_track) == 12, "as in the file");

enum { VERSION = 26 };                       /* the last one that the earlier project wrote */
enum { MOST_THINGS = 4096 };                 /* of each kind; no character of the game has a tenth of it */
enum { LARGEST_TEXTURE = 16384, MOST_MIPS = 15 };    /* pixels, what Direct3D 12 allows; so often it can be halved down to 1, itself counted */

/* Of an outfit: which of the default outfit's each of its things is, or -1. */
struct shared { const int32_t *bones, *textures, *shapes, *clips; };

/* defaults: NULL while a default outfit is read. */
struct reader { const uint8_t *next; size_t left; char *why; const char *dance; const struct character *defaults; struct shared shared; };

static bool refuse(char *why, const char *format, ...)
{
    va_list values;
    va_start(values, format);
    _vsnprintf_s(why, REASON_ROOM, _TRUNCATE, format, values);
    va_end(values);
    return false;
}

/* The next so many things, or NULL if the file ends before. */
static const void *take(struct reader *r, size_t count, size_t size, const char *what)
{
    if (count > r->left / size) { refuse(r->why, "it ends in the middle of %s.", what); return NULL; }
    const void *taken = r->next;
    r->next += count * size;
    r->left -= count * size;
    return taken;
}

/* CRC-32, eight bytes at a time, each by a table of its own: byte by byte it takes seconds, as the files are large. */
static uint32_t checksum_of(const uint8_t *bytes, size_t size)
{
    static uint32_t tables[8][256];          /* what a byte comes to with so many more after it */
    for (uint32_t i = 0; i < 256; i++) {
        tables[0][i] = i;
        for (int bit = 0; bit < 8; bit++) tables[0][i] = tables[0][i] >> 1 ^ (tables[0][i] & 1 ? 0xEDB88320u : 0);
    }
    for (int after = 1; after < 8; after++)
        for (int i = 0; i < 256; i++) tables[after][i] = tables[after - 1][i] >> 8 ^ tables[0][tables[after - 1][i] & 255];

    uint32_t sum = UINT32_MAX;
    size_t at = 0;
    for (; size - at >= 8; at += 8) {
        uint32_t next = 0;
        for (int i = 0; i < 4; i++) next ^= tables[7 - i][(sum >> 8 * i ^ bytes[at + i]) & 255] ^ tables[3 - i][bytes[at + 4 + i]];
        sum = next;
    }
    for (; at < size; at++) sum = sum >> 8 ^ tables[0][(sum ^ bytes[at]) & 255];
    return ~sum;
}

/* Windows reads the parts of the file as they are needed; a character has hundreds of megabytes. */
static const uint8_t *open_file(const wchar_t *path, size_t *size, char *why)
{
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) { refuse(why, "Windows cannot open it (error %lu).", GetLastError()); return NULL; }
    LARGE_INTEGER length = { 0 };
    GetFileSizeEx(file, &length);
    *size = (size_t)length.QuadPart;
    if (*size < sizeof(struct file_head)) { CloseHandle(file); refuse(why, "it is not a character's file."); return NULL; }
    HANDLE mapping = CreateFileMappingW(file, NULL, PAGE_READONLY, 0, 0, NULL);
    const uint8_t *bytes = mapping ? MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0) : NULL;
    if (!bytes) refuse(why, "Windows cannot read it (error %lu).", GetLastError());
    if (mapping) CloseHandle(mapping);
    CloseHandle(file);
    return bytes;
}

static bool check_head(const uint8_t *file, size_t size, char *why)
{
    const struct file_head *head = (const struct file_head *)file;
    if (memcmp(head->kind, "CHARACTR", sizeof head->kind)) return refuse(why, "it is not a character's file.");
    if (head->version != VERSION) return refuse(why, "it is of version %u, and version %d is needed.", head->version, VERSION);
    if (size < head->length) return refuse(why, "it is cut off: %zu of its %u bytes are there.", size, head->length);
    if (size > head->length || checksum_of(file + sizeof *head, size - sizeof *head) != head->checksum)
        return refuse(why, "it is damaged: its checksum is wrong.");
    return true;
}

static bool ends(const char *text, size_t room) { return memchr(text, 0, room) != NULL; }

static bool read_bones(struct character *c, struct reader *r)
{
    if (!(c->bones = take(r, c->bone_count, sizeof *c->bones, "the bones"))) return false;
    for (uint32_t i = 0; i < c->bone_count; i++)
        if (!ends(c->bones[i].name, NAME_ROOM) || c->bones[i].parent < -1 || c->bones[i].parent >= (int32_t)i)
            return refuse(r->why, "bone %u hangs from a bone that does not come before it.", i);
    return true;
}

bool texture_is_packed(uint32_t format) { return format == DXGI_FORMAT_BC7_UNORM || format == DXGI_FORMAT_BC7_UNORM_SRGB || format == DXGI_FORMAT_BC6H_UF16; }

static uint64_t size_of_texture(const struct file_texture *t)    /* 0 if there can be no such texture */
{
    bool packed = texture_is_packed(t->format);
    if (!packed && t->format != DXGI_FORMAT_R8G8B8A8_UNORM && t->format != DXGI_FORMAT_R8G8B8A8_UNORM_SRGB) return 0;
    if (!t->width || !t->height || t->width > LARGEST_TEXTURE || t->height > LARGEST_TEXTURE || (packed && (t->width % 4 || t->height % 4))) return 0;
    if (!t->mips || t->mips > MOST_MIPS || !(max(t->width, t->height) >> (t->mips - 1))) return 0;
    uint64_t size = 0;
    for (uint32_t mip = 0; mip < t->mips; mip++) {
        uint64_t width = max(t->width >> mip, 1), height = max(t->height >> mip, 1);
        size += packed ? (width + 3) / 4 * ((height + 3) / 4) * 16 : width * height * 4;
    }
    return size;
}

static bool read_textures(struct character *c, struct reader *r)
{
    for (uint32_t i = 0; i < c->texture_count; i++) {
        c->textures[i].in_default = r->defaults ? r->shared.textures[i] : -1;
        if (c->textures[i].in_default >= 0) {
            c->textures[i].head = r->defaults->textures[c->textures[i].in_default].head;
            c->textures[i].bytes = r->defaults->textures[c->textures[i].in_default].bytes;
            continue;
        }
        const struct file_texture *head = c->textures[i].head = take(r, 1, sizeof *head, "a texture");
        if (!head) return false;
        if (!head->size || size_of_texture(head) != head->size) return refuse(r->why, "texture %u is of no kind or size that can be.", i);
        if (!(c->textures[i].bytes = take(r, ((size_t)head->size + 3) / 4, 4, "a texture"))) return false;
    }
    return true;
}

static bool no_texture(const struct character *c, int32_t texture) { return texture < 0 || (uint32_t)texture >= c->texture_count; }

/* A drawn look needs its three textures, but not every stuff has a matcap; a face and eyes need the face's map. */
static bool lacks_texture(const struct character *c, const struct file_material *m)
{
    if ((m->texture != -1 && no_texture(c, m->texture)) || (m->look == LOOK_EYES && no_texture(c, m->eye_colors))) return true;
    if ((m->look == LOOK_FACE || m->look == LOOK_EYES) && no_texture(c, m->face_map)) return true;
    if (m->look != LOOK_DRAWN) return false;
    for (int i = 0; i < STUFFS; i++) if (m->matcaps[i] != -1 && no_texture(c, m->matcaps[i])) return true;
    return no_texture(c, m->normals) || no_texture(c, m->made_of) || no_texture(c, m->finish);
}

static bool read_materials(struct character *c, struct reader *r)
{
    if (!(c->materials = take(r, c->material_count, sizeof *c->materials, "the materials"))) return false;
    for (uint32_t i = 0; i < c->material_count; i++) {
        const struct file_material *m = &c->materials[i];
        if (m->look >= LOOKS) return refuse(r->why, "material %u is drawn in a way that is not known.", i);
        if (lacks_texture(c, m)) return refuse(r->why, "material %u has a texture that is not there.", i);
    }
    return true;
}

static bool read_part(const struct character *c, struct part *part, struct reader *r)
{
    const struct file_part *head = part->head = take(r, 1, sizeof *head, "a part");
    if (!head) return false;
    if (!ends(head->name, NAME_ROOM)) return refuse(r->why, "a part has no proper name.");
    if (head->head != NO_BONE && head->head >= c->bone_count) return refuse(r->why, "part %s belongs to a head that is not there.", head->name);
    if (!(part->vertices = take(r, head->vertices, sizeof *part->vertices, "a part"))
        || !(part->joints = take(r, head->joints, sizeof *part->joints, "a part"))
        || !(part->indices = take(r, head->indices, sizeof *part->indices, "a part"))
        || !(part->patches = take(r, head->patches, sizeof *part->patches, "a part"))) return false;
    for (uint32_t i = 0; i < head->joints; i++)
        if (part->joints[i].bone >= c->bone_count) return refuse(r->why, "part %s hangs on a bone that is not there.", head->name);
    for (uint32_t i = 0; i < head->vertices; i++)
        for (int k = 0; k < 4; k++)
            if (part->vertices[i].joints.of[k] >= head->joints) return refuse(r->why, "part %s has a corner that hangs on nothing.", head->name);
    for (uint32_t i = 0; i < head->indices; i++)
        if (part->indices[i] >= head->vertices) return refuse(r->why, "part %s has a triangle with a corner that is not there.", head->name);
    for (uint32_t i = 0; i < head->patches; i++)
        if (part->patches[i].first > head->indices || part->patches[i].count > head->indices - part->patches[i].first)
            return refuse(r->why, "part %s has triangles that are not there.", head->name);
    return true;
}

static bool read_shape(const struct character *c, struct shape *shape, struct reader *r)
{
    const struct file_shape *head = shape->head = take(r, 1, sizeof *head, "a shape");
    if (!head) return false;
    if (head->part >= c->part_count) return refuse(r->why, "a shape is of a part that is not there.");
    if (!(shape->shifts = take(r, head->shifts, sizeof *shape->shifts, "a shape"))) return false;
    for (uint32_t i = 0; i < head->shifts; i++)
        if (shape->shifts[i].vertex >= c->parts[head->part].head->vertices) return refuse(r->why, "a shape moves what is not there.");
    return true;
}

uint32_t track_numbers(uint32_t moves)
{
    /* place, turn, size, shape; and what the dance has no use for: way, turn as a whole, blink, seen, camera */
    static const uint8_t NUMBERS[TRACKS_KNOWN] = { 3, 4, 3, 1, 3, 4, 1, 1, 9 };
    return moves < TRACKS_KNOWN ? NUMBERS[moves] : 0;
}

/* wanted: NULL for a clip that is only passed over. */
static bool read_tracks(const struct character *c, const struct file_clip *head, struct clip *wanted, struct reader *r)
{
    if (wanted) {
        if (!head->frames || !(head->rate > 0) || !(head->length > 0) || head->tracks > r->left / sizeof(struct file_track))
            return refuse(r->why, "clip %s makes no sense.", head->name);
        wanted->head = head;
        wanted->tracks = calloc((size_t)head->tracks + 1, sizeof *wanted->tracks);
        if (!wanted->tracks) return refuse(r->why, "there is no memory for it.");
    }
    for (uint32_t i = 0; i < head->tracks; i++) {
        const struct file_track *track = take(r, 1, sizeof *track, "a clip");
        if (!track) return false;
        uint32_t numbers = track_numbers(track->moves);
        if (!numbers) return refuse(r->why, "clip %s moves something that is not known.", head->name);
        const float *keys = take(r, track->keys, numbers * sizeof *keys, "a clip");
        if (!keys) return false;
        if (!wanted || track->moves >= TRACKS_USED) continue;
        if (track->target >= (track->moves == TRACK_SHAPE ? c->shape_count : c->bone_count))
            return refuse(r->why, "clip %s moves what is not there.", head->name);
        if (track->keys != 1 && track->keys != head->frames)
            return refuse(r->why, "clip %s has not a key for each of its frames.", head->name);
        wanted->tracks[wanted->track_count++] = (struct track){ *track, keys };
    }
    return true;
}

static bool is_dance(const char *name, const char *dance)
{
    size_t length = strlen(name), end = strlen(dance);
    return length > end && !strcmp(name + length - end, dance);
}

static bool read_clips(struct character *c, struct reader *r)
{
    for (uint32_t i = 0; i < c->clip_count; i++) {
        const struct file_clip *head = take(r, 1, sizeof *head, "a clip");
        if (!head) return false;
        if (!ends(head->name, sizeof head->name)) return refuse(r->why, "a clip has no proper name.");
        bool can = !head->why_not[0];
        struct clip *wanted = can && head->use == CLIP_STAND && !c->stands.head ? &c->stands
                            : can && is_dance(head->name, r->dance) && !c->dances.head ? &c->dances : NULL;
        if (wanted) wanted->number = i;
        if (!read_tracks(c, head, wanted, r)) return false;
        if (c->stands.head && c->dances.head) return true;    /* the rest is not needed */
    }
    return refuse(r->why, c->dances.head ? "it holds no clip in which she stands." : "it does not hold this dance.");
}

/* Fills in where each of the default outfit's things is in this one, or -1. */
static bool turn_round(const int32_t *in_default, uint32_t count, uint32_t default_count, int32_t *in_outfit, char *why)
{
    for (uint32_t i = 0; i < default_count; i++) in_outfit[i] = -1;
    for (uint32_t i = 0; i < count; i++) {
        int32_t there = in_default[i];
        if (there == -1) continue;
        if (there < 0 || (uint32_t)there >= default_count || in_outfit[there] != -1)
            return refuse(why, "it shares something with the default outfit that is not there.");
        in_outfit[there] = (int32_t)i;
    }
    return true;
}

/* The default outfit's tracks, as far as this one has what they move, and after them its own. */
static bool join_clip(struct clip *own, const struct clip *defaults, const int32_t *bones, const int32_t *shapes, char *why)
{
    const struct file_clip *a = own->head, *b = defaults->head;
    if (strcmp(a->name, b->name) || a->use != b->use || a->goes_round != b->goes_round)
        return refuse(why, "clip %s is not that of the default outfit.", a->name);
    if (a->frames != b->frames || a->rate != b->rate || a->length != b->length)
        return refuse(why, "clip %s is not as long as that of the default outfit.", a->name);
    struct track *all = calloc((size_t)own->track_count + defaults->track_count + 1, sizeof *all);
    if (!all) return refuse(why, "there is no memory for it.");
    uint32_t count = 0;
    for (uint32_t i = 0; i < defaults->track_count; i++) {
        struct track track = defaults->tracks[i];
        int32_t target = (track.head.moves == TRACK_SHAPE ? shapes : bones)[track.head.target];
        if (target < 0) continue;
        track.head.target = (uint32_t)target;
        all[count++] = track;
    }
    if (own->track_count) memcpy(all + count, own->tracks, own->track_count * sizeof *all);
    free(own->tracks);
    own->tracks = all;
    own->track_count += count;
    return true;
}

/* Of the clips of the outfit only those that she uses in her default outfit. */
static bool read_outfit_clips(struct character *c, struct reader *r)
{
    static int32_t bones[MOST_THINGS], shapes[MOST_THINGS], others[MOST_THINGS];
    const struct character *d = r->defaults;
    if (!turn_round(r->shared.bones, c->bone_count, d->bone_count, bones, r->why)
        || !turn_round(r->shared.shapes, c->shape_count, d->shape_count, shapes, r->why)
        || !turn_round(r->shared.clips, c->clip_count, d->clip_count, others, r->why)) return false;
    for (uint32_t i = 0; i < c->clip_count; i++) {
        const struct file_clip *head = take(r, 1, sizeof *head, "a clip");
        if (!head) return false;
        if (!ends(head->name, sizeof head->name)) return refuse(r->why, "a clip has no proper name.");
        const struct clip *like = r->shared.clips[i] == (int32_t)d->stands.number ? &d->stands : r->shared.clips[i] == (int32_t)d->dances.number ? &d->dances : NULL;
        struct clip *wanted = !like ? NULL : like == &d->stands ? &c->stands : &c->dances;
        if (wanted) wanted->number = i;
        if (!read_tracks(c, head, wanted, r)) return false;
        if (wanted && !join_clip(wanted, like, bones, shapes, r->why)) return false;
        if (c->stands.head && c->dances.head) return true;
    }
    return refuse(r->why, c->dances.head ? "it holds no clip in which she stands." : "it does not hold this dance.");
}

/* What an outfit says of itself before all else: that it goes with the default outfit, and what it shares with that. */
static bool read_shared(const struct character *c, struct reader *r)
{
    static int32_t textures[MOST_THINGS];
    if (!(r->shared.bones = take(r, c->bone_count, sizeof(int32_t), "what it shares"))
        || !(r->shared.textures = take(r, c->texture_count, sizeof(int32_t), "what it shares"))
        || !(r->shared.shapes = take(r, c->shape_count, sizeof(int32_t), "what it shares"))
        || !(r->shared.clips = take(r, c->clip_count, sizeof(int32_t), "what it shares"))) return false;
    return turn_round(r->shared.textures, c->texture_count, r->defaults->texture_count, textures, r->why);
}

static bool read_character(struct character *c, struct reader *r)
{
    const char *names = take(r, 2, NAME_ROOM, "its name");
    const uint32_t *outfit = names ? take(r, 1, sizeof *outfit, "its first numbers") : NULL;
    const uint32_t *counts = outfit ? take(r, 7, sizeof *counts, "its first numbers") : NULL;
    if (!counts) return false;
    if (!ends(names, NAME_ROOM)) return refuse(r->why, "she has no proper name.");
    c->name = names;
    if (!r->defaults && *outfit) return refuse(r->why, "it is an outfit's file, not a character's.");
    if (r->defaults && !*outfit) return refuse(r->why, "it is a character's file, not an outfit's.");
    if (r->defaults && (*outfit != ((const struct file_head *)r->defaults->file)->checksum || strcmp(names, r->defaults->name)))
        return refuse(r->why, "it was not made together with the file of her default outfit.");
    for (int i = 0; i < 7; i++) if (counts[i] > MOST_THINGS) return refuse(r->why, "it claims to hold more than any character has.");
    c->bone_count = counts[0];
    c->texture_count = counts[1];
    c->material_count = counts[2];
    c->part_count = counts[3];
    c->shape_count = counts[4];
    c->clip_count = counts[5];
    c->textures = calloc((size_t)c->texture_count + 1, sizeof *c->textures);
    c->parts = calloc((size_t)c->part_count + 1, sizeof *c->parts);
    c->shapes = calloc((size_t)c->shape_count + 1, sizeof *c->shapes);
    if (!c->textures || !c->parts || !c->shapes) return refuse(r->why, "there is no memory for it.");

    if (!c->bone_count) return refuse(r->why, "she has no bones.");
    if (r->defaults && !read_shared(c, r)) return false;
    if (!read_bones(c, r) || !read_textures(c, r) || !read_materials(c, r)) return false;
    for (uint32_t i = 0; i < c->part_count; i++) if (!read_part(c, &c->parts[i], r)) return false;
    for (uint32_t i = 0; i < c->shape_count; i++) if (!read_shape(c, &c->shapes[i], r)) return false;
    return r->defaults ? read_outfit_clips(c, r) : read_clips(c, r);
}

static bool open_either(const wchar_t *path, const char *dance, const struct character *defaults, struct character *c, char *why)
{
    size_t size;
    *c = (struct character){ 0 };
    if (!(c->file = open_file(path, &size, why))) return false;
    struct reader r = { c->file + sizeof(struct file_head), size - sizeof(struct file_head), why, dance, defaults };
    if (check_head(c->file, size, why) && read_character(c, &r)) return true;
    character_close(c);
    return false;
}

bool character_open(const wchar_t *path, const char *dance, struct character *c, char why[REASON_ROOM])
{
    return open_either(path, dance, NULL, c, why);
}

bool character_open_outfit(const wchar_t *path, const struct character *defaults, struct character *c, char why[REASON_ROOM])
{
    return open_either(path, NULL, defaults, c, why);
}

void character_close(struct character *c)
{
    free(c->textures);
    free(c->parts);
    free(c->shapes);
    free(c->stands.tracks);
    free(c->dances.tracks);
    if (c->file) UnmapViewOfFile(c->file);
    *c = (struct character){ 0 };
}
