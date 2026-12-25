/* LEVEL_Render__Fv -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the sky layers that are switched on, then the level's static mesh with its
 * curved surfaces when it belongs to this pass.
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

struct ApeGeomDef;

extern const char D_L01_00291C48[];
extern unsigned char D_L01_0024D218;
extern unsigned int D_L01_0024D214;
extern MATRIX4 D_L01_0031A890[8];
extern unsigned int D_L01_0031AA90[8];
extern unsigned int D_L01_0031AAB0[8];
extern unsigned char g_update_levelPostRender;
extern unsigned int D_L01_0024D210;
extern struct ApeGeomDef *D_L01_0024D21C;
extern unsigned long D_L01_0024D220;
extern MATRIX4 D_L01_0031A850;

extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void GDEMESH_RenderStaticMeshSimple__FP7MATRIX4UiUi(MATRIX4 *matrix, unsigned int mesh,
    unsigned int flags);
extern void GDEMESH_RenderStaticMesh__FP7MATRIX4UiUlbN23(MATRIX4 *matrix, unsigned int mesh,
    unsigned long flags, int unk_4, int unk_5, int unk_6);
extern struct ApeGeomDef *GDEMESH_GetMesh__Fi(int index);
extern void NURBS_Render__FP7MATRIX4P10ApeGeomDefPC10ApeGeomDef(MATRIX4 *matrix, struct ApeGeomDef *surface,
    const struct ApeGeomDef *mesh);

void LEVEL_Render__Fv(void)
{
    int i;

    PROFILER_BeginBlock__FPCcUi(D_L01_00291C48, 1);
    for (i = 0; i < D_L01_0024D218; i++) {
        if (D_L01_0024D214 & (1 << i)) {
            GDEMESH_RenderStaticMeshSimple__FP7MATRIX4UiUi(&D_L01_0031A890[i], D_L01_0031AAB0[i],
                D_L01_0031AA90[i]);
        }
    }
    if (g_update_levelPostRender && D_L01_0024D210 != 0xFFFFFFFF) {
        GDEMESH_RenderStaticMesh__FP7MATRIX4UiUlbN23(&D_L01_0031A850, D_L01_0024D210, D_L01_0024D220, 1, 1, 1);
        NURBS_Render__FP7MATRIX4P10ApeGeomDefPC10ApeGeomDef(&D_L01_0031A850, D_L01_0024D21C,
            GDEMESH_GetMesh__Fi(D_L01_0024D210));
    }
    PROFILER_EndBlock__FPCc(D_L01_00291C48);
}
