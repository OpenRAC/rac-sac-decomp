/* MineLauncher_InitType__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the shared fresnel sphere of the mine launcher, in video memory when
 * there is room, and looks up its sound and the type of its mines.
 */

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    unsigned int uv;            /* 0x00 */
    unsigned int color;         /* 0x04 */
    short x;                    /* 0x08 */
    short y;                    /* 0x0A */
    short z;                    /* 0x0C */
    short pad_0E;
} DRAW_VertexUVColorPos;

typedef struct MobyType MobyType;

extern SOUND_ASSET_HANDLE D_L03_003DA700;
extern int D_L03_003DD740;
extern DRAW_VertexUVColorPos *D_L03_003DD73C;
extern MobyType *D_L03_00295EA4;

extern int DRAW_GetSphereVertexCount__Fii(int rings, int segments);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(DRAW_VertexUVColorPos *verts, int count, int rings, int segments, float start, float end, float power);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern MobyType *MOBY_GetType__FUi(unsigned int id);

static __inline__ void *AllocVertices(unsigned int size)
{
    void *mem = VRAM_Alloc__FUi(size);

    if (mem == 0 && size != 0) {
        mem = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return mem;
}

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void MineLauncher_InitType__FP8MobyType(MobyType *type)
{
    int count = DRAW_GetSphereVertexCount__Fii(6, 15);
    DRAW_VertexUVColorPos *verts = AllocVertices(count * sizeof(DRAW_VertexUVColorPos));

    DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(verts, count, 6, 15, 0.0f, 1.57079637f, 2.0f);
    D_L03_003DD73C = verts;
    D_L03_003DD740 = count;
    LoadSound(&D_L03_003DA700, 0xAA2CD93E, 0x8FCE367C);
    D_L03_00295EA4 = MOBY_GetType__FUi(0x5F3D3E27);
}
