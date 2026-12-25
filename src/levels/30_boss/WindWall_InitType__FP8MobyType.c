/* WindWall_InitType__FP8MobyType -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the moby type and builds the two shared meshes of the wind wall, a full
 * textured cylinder and a soft shaded half cylinder, in video memory or, when
 * that is full, in main memory.
 */

typedef struct MobyType MobyType;

typedef struct DRAW_VertexUVPos {
    unsigned short u, v;            /* 0x00 */
    short x, y, z;                  /* 0x04 */
} DRAW_VertexUVPos;

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    short x, y, z;                  /* 0x08 */
} DRAW_VertexUVColorPos;

extern int g_ww_full_ring_vert_count;
extern int g_ww_quarter_ring_vert_count;
extern MobyType *D_L30_0025E334;
extern DRAW_VertexUVPos *D_L30_0025E338;
extern DRAW_VertexUVColorPos *D_L30_0025E340;

extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff(DRAW_VertexUVPos *verts, int count, int scale, float height, float angle);
extern void DRAW_FormSoftShadedCylinder__FP21DRAW_VertexUVColorPosiiff(DRAW_VertexUVColorPos *verts, int count, int scale, float height, float angle);

static __inline__ void *AllocMain(unsigned int size)
{
    if (size) {
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return 0;
}

void WindWall_InitType__FP8MobyType(MobyType *type)
{
    DRAW_VertexUVPos *ring;
    DRAW_VertexUVColorPos *shade;

    D_L30_0025E334 = type;
    ring = VRAM_Alloc__FUi(g_ww_full_ring_vert_count * sizeof(DRAW_VertexUVPos));
    D_L30_0025E338 = ring;
    if (!ring) {
        D_L30_0025E338 = AllocMain(g_ww_full_ring_vert_count * sizeof(DRAW_VertexUVPos));
    }
    DRAW_FormCylinder__FP16DRAW_VertexUVPosiiff(D_L30_0025E338, g_ww_full_ring_vert_count, 20, 1.0f, 6.28318548f);
    shade = VRAM_Alloc__FUi(g_ww_quarter_ring_vert_count * sizeof(DRAW_VertexUVColorPos));
    D_L30_0025E340 = shade;
    if (!shade) {
        D_L30_0025E340 = AllocMain(g_ww_quarter_ring_vert_count * sizeof(DRAW_VertexUVColorPos));
    }
    DRAW_FormSoftShadedCylinder__FP21DRAW_VertexUVColorPosiiff(D_L30_0025E340, g_ww_quarter_ring_vert_count, 8, 1.0f, 3.14159274f);
}
