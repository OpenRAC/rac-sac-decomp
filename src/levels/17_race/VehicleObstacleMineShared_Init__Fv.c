/* VehicleObstacleMineShared_Init__Fv -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the coloured sphere shared by the mines the first time it is needed, in
 * video memory when there is room and in main memory otherwise.
 */

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;    /* 0x00 */
    unsigned int color; /* 0x04 */
    short x, y, z;      /* 0x08 */
    short unk_0E;
} DRAW_VertexUVColorPos; /* 0x10 */

extern DRAW_VertexUVColorPos *D_L17_001FAC00;

extern int DRAW_GetSphereVertexCount__Fii(int rings, int segments);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormColoredSphere__FP21DRAW_VertexUVColorPosiiifUifUi(DRAW_VertexUVColorPos *verts, int count, int rings,
    int segments, float startAngle, unsigned int startColor, float endAngle, unsigned int endColor);

static __inline__ void *Allocate(unsigned int size)
{
    if (size != 0) {
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return 0;
}

void VehicleObstacleMineShared_Init__Fv(void)
{
    if (D_L17_001FAC00 == 0) {
        int count = DRAW_GetSphereVertexCount__Fii(8, 16);
        unsigned int size = count * sizeof(DRAW_VertexUVColorPos);

        D_L17_001FAC00 = VRAM_Alloc__FUi(size);
        if (D_L17_001FAC00 == 0) {
            D_L17_001FAC00 = Allocate(size);
        }
        DRAW_FormColoredSphere__FP21DRAW_VertexUVColorPosiiifUifUi(D_L17_001FAC00, count, 8, 16, 0.69813174f, 0xFFFFFF,
            1.57079637f, 0xFFFFFFFF);
    }
}
