/* gpu_rays.h: Direct3D 12 for drawing by rays: shapes that a ray can meet, programs that send rays, and pictures and buffers that these write.
 * In:     compiled programs, triangles, and where each shape stands
 * Out:    what a program finds under the numbers and places given here; or in plain words why this card cannot do it
 * Test:   tests/5_play/test_hall.c */
#pragma once
#include "gpu.h"
#include "reason.h"
#include "space.h"

enum { RAYS_VIEWS = 256 };                 /* pictures and textures that a program finds by their number, below this */

/* Before all others here. False: this card cannot, or is to be left out; then none of the others may be called but the next, which then does nothing. */
bool gpu_rays_start(char why[REASON_ROOM]);
void gpu_rays_stop(void);                  /* no picture may still be using anything of it */

ID3D12PipelineState *gpu_rays_program(const void *code, size_t size);    /* all have to have the same roots */
ID3D12Resource *gpu_rays_buffer(size_t size);                            /* that programs write */
ID3D12Resource *gpu_rays_picture(int number, DXGI_FORMAT format, UINT width, UINT height);    /* the same; from now on it has that number */
void gpu_rays_texture(int number, int texture);                          /* one of gpu_texture's gets that number */

/* Triangles: three corners each, 4 bytes long, that name vertices whose first 12 bytes say where they are. */
struct gpu_mesh { ID3D12Resource *vertices, *corners; UINT vertex_count, vertex_size, first_corner, corner_count; };
ID3D12Resource *gpu_rays_shape(const struct gpu_mesh *mesh);

/* What stands in the picture that is being drawn. id: what a ray that meets it finds; seen_as: bits, of which a ray looks for some. */
struct gpu_standing { ID3D12Resource *shape; struct matrix at; UINT id, seen_as; };
D3D12_GPU_VIRTUAL_ADDRESS gpu_rays_around(const struct gpu_standing *standing, UINT count);

/* Between the two only programs run in the picture's list. */
void gpu_rays_begin(void);
void gpu_rays_run(ID3D12PipelineState *program, UINT groups_across, UINT groups_down);    /* and what comes after it finds what it wrote */
void gpu_rays_end(void);
