/* Lvl07CameraBottom_TypeInit__FP8MobyType -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up what the cameras share: the flashlights, the timing rates, the light cone's
 * mesh and material and the ramp of a decal.
 *
 * Adapted from rac-sac-decomp src/levels/21_shower/Arena4CameraBottom_TypeInit__FP8MobyType.c.
 */

struct MobyType;

typedef struct DRAW_VertexUVPos {
    short u, v;                     /* 0x00 */
    short x, y, z;                  /* 0x04 */
} DRAW_VertexUVPos;

/* Three durations and their reciprocals. */
typedef struct TimingConfig {
    float unk_00;                   /* 0x00 */
    float times[3];                 /* 0x04 */
    float rates[3];                 /* 0x10 */
} TimingConfig;

extern TimingConfig D_L01_0026C4F0;
extern int D_L01_0026C50C;
extern DRAW_VertexUVPos *D_L01_0026C510;
extern unsigned int D_L01_003B24C0;
extern int D_L01_00325444;
extern char D_L01_0026C5A8[];

extern void Flashlight_Init__Fv(void);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(void *config);
extern int DRAW_GetCylinderVertexCount__Fi(int sides);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(DRAW_VertexUVPos *verts, int count, int sides,
    float radius0, float radius1, int capped);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

static __inline__ void *ApeAlloc(unsigned int size)
{
    if (size != 0) {
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return 0;
}

/* Takes video memory when there is some, main memory otherwise. */
static __inline__ void AllocVertices(DRAW_VertexUVPos **verts, unsigned int size)
{
    *verts = VRAM_Alloc__FUi(size);
    if (*verts == 0) {
        *verts = ApeAlloc(size);
    }
}

static __inline__ float Reciprocal(float x)
{
    return 1.0f / x;
}

static __inline__ void RefreshConfig(TimingConfig *config)
{
    config->rates[0] = Reciprocal(config->times[0]);
    config->rates[1] = Reciprocal(config->times[1]);
    config->rates[2] = Reciprocal(config->times[2]);
}

#define SET_MATERIAL DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

void Lvl07CameraBottom_TypeInit__FP8MobyType(struct MobyType *self)
{
    Flashlight_Init__Fv();
    RefreshConfig(&D_L01_0026C4F0);
    D_L01_0026C50C = DRAW_GetCylinderVertexCount__Fi(12);
    AllocVertices(&D_L01_0026C510, D_L01_0026C50C * sizeof(DRAW_VertexUVPos));
    DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(D_L01_0026C510, D_L01_0026C50C, 12, 0.2f, 1.0f, 1);
    D_L01_003B24C0 = SET_MATERIAL(0x11, D_L01_00325444, 0, 1, 1, 1, 0, 3, 2, 0);
    DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(D_L01_0026C5A8);
}
