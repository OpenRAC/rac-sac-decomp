/* LEVEL_PostRender__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the level's static mesh once more in the pass after the main one, inside
 * a profiler block.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

extern const char D_L01_00291C58[];
extern unsigned int D_L01_0024D210;
extern unsigned long D_L01_0024D220;
extern MATRIX4 D_L01_0031A850;

extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void GDEMESH_RenderStaticMesh__FP7MATRIX4UiUlbN23(MATRIX4 *matrix, unsigned int mesh,
    unsigned long flags, int unk_4, int unk_5, int unk_6);

void LEVEL_PostRender__Fv(void)
{
    PROFILER_BeginBlock__FPCcUi(D_L01_00291C58, 1);
    GDEMESH_RenderStaticMesh__FP7MATRIX4UiUlbN23(&D_L01_0031A850, D_L01_0024D210, D_L01_0024D220, 1, 1, 0);
    PROFILER_EndBlock__FPCc(D_L01_00291C58);
}
