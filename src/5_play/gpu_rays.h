/* gpu_rays.h: Direct3D 12 for drawing by rays: shapes that a ray can meet, programs that send rays, and pictures and buffers that these write.
 * In:     compiled programs, triangles, and where each shape stands
 * Out:    what a program finds under the numbers and places given here; or in plain words why this card cannot do it
 * Test:   tests/5_play/test_hall.c */
#pragma once
#include "gpu.h"
#include "reason.h"
#include "space.h"

enum { RAYS_VIEWS = 512 };                 /* pictures and textures that a program finds by their number, below this */

/* Before all others here. False: this card cannot, or is to be left out; then none of the others may be called but the next, which then does nothing. */
bool gpu_rays_start(char why[REASON_ROOM]);
void gpu_rays_stop(void);                  /* no picture may still be using anything of it. After it, it can be started again */

/* What is made here is NULL, as gpu_buffer_if_any's, if the card has no memory for it: gpu_had_all tells. What is made of something that is NULL is NULL too. */
ID3D12PipelineState *gpu_rays_program(const void *code, size_t size);    /* all have to have the same roots */
ID3D12Resource *gpu_rays_buffer(size_t size);                            /* that programs write */
ID3D12Resource *gpu_rays_picture(int number, DXGI_FORMAT format, UINT width, UINT height);    /* the same; from now on it has that number */
ID3D12Resource *gpu_rays_shared_buffer(size_t size, HANDLE *handle);     /* that CUDA works in too, by this handle, which is to be closed */
void gpu_rays_texture(int number, int texture);                          /* one of gpu_texture's gets that number */
void gpu_rays_own_texture(int number, ID3D12Resource *texture);          /* and so does one of gpu_texture_if_any's */

/* Triangles: three corners each, 4 bytes long, that name vertices whose first 12 bytes say where they are. */
struct gpu_mesh { ID3D12Resource *vertices, *corners; UINT vertex_count, vertex_size, first_corner, corner_count, first_vertex; bool lets_through, moves; };    /* first_vertex: which the number 0 names; lets_through: a ray only takes note of it, and goes on; moves: it is a gpu_shape's */
ID3D12Resource *gpu_rays_shape(const struct gpu_mesh *mesh);
/* One that is sorted anew in a picture's list, as its vertices have moved. All 0 at first. It needs room for the largest mesh that it will ever have: that is made beside the pictures, and none may be using it. */
struct gpu_shape { ID3D12Resource *shape, *aside; UINT64 room, aside_room; };
void gpu_rays_shape_room(struct gpu_shape *shape, const struct gpu_mesh *mesh);
/* only_moved: it was sorted before, of the same triangles, and no vertex has gone far. Then the order stays and only the boxes round them are measured anew, which takes a fraction of the time; but the further they go, the longer rays take. */
void gpu_rays_shape_anew(struct gpu_shape *shape, const struct gpu_mesh *mesh, bool only_moved);
void gpu_rays_shape_free(struct gpu_shape *shape);

/* What stands in the picture that is being drawn. id: what a ray that meets it finds; seen_as: bits, of which a ray looks for some; one_side: only triangles whose corners go clockwise are met by a ray that asks for that. */
struct gpu_standing { ID3D12Resource *shape; struct matrix at; UINT id, seen_as; bool one_side; };
void gpu_rays_around_room(UINT most);      /* room for so many in every picture, before the first */
D3D12_GPU_VIRTUAL_ADDRESS gpu_rays_around(const struct gpu_standing *standing, UINT count);    /* if it is asked for more than once in a picture, what was given before is gone once the card has come here */

/* Between the two only programs run in the picture's list. */
void gpu_rays_begin(void);
void gpu_rays_run(ID3D12PipelineState *program, UINT groups_across, UINT groups_down);    /* and what comes after it finds what it wrote */
void gpu_rays_run_beside(ID3D12PipelineState *program, UINT groups_across, UINT groups_down);    /* the same, but what comes after it may run at the same time, and must not need what it writes */
void gpu_rays_wrote(void);                 /* the same for whatever ran beside others until now */
void gpu_rays_written(ID3D12Resource *buffer);    /* one of gpu_rays_buffer's, by programs of this picture; from now on it is read */
void gpu_rays_end(void);

/* CUDA and Direct3D take turns on the card, by a fence that both know; the processor waits for neither. */
LUID gpu_rays_card(void);                  /* by which CUDA finds the same card */
HANDLE gpu_rays_fence(void);               /* made at the first call; to be closed. NULL: gpu_had_all tells why */
struct gpu_turn { UINT64 after, then; };   /* what the fence comes to when Direct3D has done its part, and what CUDA is to bring it to */
struct gpu_turn gpu_rays_give_turn(void);  /* between gpu_rays_begin and gpu_rays_end: what the list asked for so far goes to the card. After it CUDA is asked for its part */
void gpu_rays_take_turn(struct gpu_turn turn);    /* after that: what is asked from now on comes after CUDA's part. Whatever was set in the list has to be set again */
