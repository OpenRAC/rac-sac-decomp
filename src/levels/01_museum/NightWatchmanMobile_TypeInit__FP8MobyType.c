/* NightWatchmanMobile_TypeInit__FP8MobyType -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all mobile night watchmen share: the flashlight, the laser bolts
 * and the mesh and material of the light cone.
 */

typedef struct MobyType {
    char pad_00[0x0C];
    struct Moby *mobys;                     /* 0x0C */
} MobyType;

typedef struct DRAW_VertexUVPos {
    unsigned short u;                       /* 0x00 */
    unsigned short v;                       /* 0x02 */
    short x;                                /* 0x04 */
    short y;                                /* 0x06 */
    short z;                                /* 0x08 */
} DRAW_VertexUVPos;

typedef struct SpotlightParams {
    float unk_00;
    float range[3];                         /* 0x04 */
    float invRange[3];                      /* 0x10 */
} SpotlightParams;

extern int D_L01_0026C6E8;
extern DRAW_VertexUVPos *D_L01_0026C6EC;
extern SpotlightParams D_L01_0026C6F0;
extern int D_L01_00325444;
extern char D_L01_003B08F8[];
extern char D_L01_003B25A0[];
extern unsigned int D_L01_003B2598;

extern void Flashlight_Init__Fv(void);
extern void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(void *config);
extern void LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(void *troupe, unsigned int owner, unsigned int attack, const void *config, struct Moby *mobys, const void *sound);
extern int DRAW_GetCylinderVertexCount__Fi(int sides);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(DRAW_VertexUVPos *verts, int count, int sides, float r0, float r1, int capped);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

static __inline__ void *Alloc(unsigned int size)
{
    if (size != 0)
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    return 0;
}

static __inline__ void AllocVertices(DRAW_VertexUVPos **verts, int count)
{
    unsigned int size = count * sizeof(DRAW_VertexUVPos);

    *verts = VRAM_Alloc__FUi(size);
    if (*verts == 0)
        *verts = Alloc(size);
}

static __inline__ void RefreshParams(SpotlightParams *params)
{
    params->invRange[0] = 1.0f / params->range[0];
    params->invRange[1] = 1.0f / params->range[1];
    params->invRange[2] = 1.0f / params->range[2];
}

void NightWatchmanMobile_TypeInit__FP8MobyType(MobyType *type)
{
    Flashlight_Init__Fv();
    LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(D_L01_003B08F8);
    LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(D_L01_003B25A0,
        0xC44E557F, 0x195FB77F, D_L01_003B08F8, type->mobys, 0);
    RefreshParams(&D_L01_0026C6F0);
    D_L01_0026C6E8 = DRAW_GetCylinderVertexCount__Fi(12);
    AllocVertices(&D_L01_0026C6EC, D_L01_0026C6E8);
    DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(D_L01_0026C6EC, D_L01_0026C6E8, 12, 0.3f, 1.0f, 1);
    D_L01_003B2598 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x11, D_L01_00325444, 0, 1, 1, 1, 0, 3, 2, 0);
}
