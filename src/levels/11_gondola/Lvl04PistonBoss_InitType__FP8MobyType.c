/* Lvl04PistonBoss_InitType__FP8MobyType -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the piston boss's streak, finds the range of mobys of a related type, loads
 * its sounds, works out the growth rates of its tangle effect and builds the cylinder
 * and the materials it is drawn with.
 */

struct SOUND_ASSET_HANDLE;
struct Moby;

typedef struct Piston {
    char pad_00[0x80];
} Piston;

typedef struct MobyType {
    char pad_00[0xC];
    Piston *mobys; /* 0x0C */
    char pad_10[0x2C];
    int numMobys; /* 0x3C */
} MobyType;

typedef struct PistonPointer {
    Piston *piston; /* 0x00 */
} PistonPointer;

typedef struct DRAW_VertexUVPos {
    unsigned short u; /* 0x00 */
    unsigned short v; /* 0x02 */
    short x; /* 0x04 */
    short y; /* 0x06 */
    short z; /* 0x08 */
} DRAW_VertexUVPos;

typedef struct TangleGrowthConfig {
    int field_00; /* 0x00 */
    int shape; /* 0x04 */
    float radius; /* 0x08 */
    float height; /* 0x0C */
    float density; /* 0x10 */
    float field_14; /* 0x14 */
    float count; /* 0x18 */
    float capShare; /* 0x1C */
} TangleGrowthConfig;

extern int g_ParticleTextureHandles[];
extern int D_L11_0028532C;
extern PistonPointer D_L11_00285324;
extern PistonPointer D_L11_00285328;
extern struct SOUND_ASSET_HANDLE D_L11_003CA640;
extern const unsigned int D_L11_002C61E8[];
extern TangleGrowthConfig D_L11_00285360;
extern int D_L11_0028531C;
extern DRAW_VertexUVPos *D_L11_00285320;
extern unsigned int D_L11_003CC64C;
extern unsigned int D_L11_003CC650;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern int DRAW_GetSlicedCylinderVertexCount__Fii(int sides, int slices);
extern void DRAW_FormSlicedCylinder__FP16DRAW_VertexUVPosiii(DRAW_VertexUVPos *vertices, int count, int sides, int slices);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void InitGrowth(TangleGrowthConfig *config)
{
    float area = 0.0f;

    switch (config->shape) {
    case 0:
        area = config->radius * 12.566371f * config->radius;
        config->capShare = 1.0f;
        break;
    case 1: {
        float cap = config->radius * 3.14159274f * config->radius;

        area = cap + config->radius * 6.28318548f * config->height;
        config->capShare = cap / area;
        break;
    }
    }
    config->count = area * config->density;
    config->capShare = config->capShare * config->field_14;
}

static __inline__ void *HeapAlloc(unsigned int size)
{
    if (size != 0) {
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return 0;
}

static __inline__ void AllocVertices(DRAW_VertexUVPos **vertices, unsigned int size)
{
    *vertices = VRAM_Alloc__FUi(size);
    if (*vertices == 0) {
        *vertices = HeapAlloc(size);
    }
}

void Lvl04PistonBoss_InitType__FP8MobyType(MobyType *type)
{
    MobyType *other;

    if (D_L11_0028532C == -1) {
        D_L11_0028532C = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[289], 0, 0, 0, 1, 0, 2, 0, 0));
    }
    other = MOBY_GetType__FUi(0xC0078B95);
    D_L11_00285324.piston = other->mobys;
    D_L11_00285328.piston = other->mobys + other->numMobys;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L11_003CA640, 0x6DBE0EA3, D_L11_002C61E8, 4);
    InitGrowth(&D_L11_00285360);
    D_L11_0028531C = DRAW_GetSlicedCylinderVertexCount__Fii(12, 3);
    AllocVertices(&D_L11_00285320, D_L11_0028531C * sizeof(DRAW_VertexUVPos));
    DRAW_FormSlicedCylinder__FP16DRAW_VertexUVPosiii(D_L11_00285320, D_L11_0028531C, 12, 3);
    D_L11_003CC64C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(13, g_ParticleTextureHandles[69], 0, 0, 0, 0, 0, 3, 2, 0);
    D_L11_003CC650 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[253], 0, 1, 0, 0, 0, 3, 2, 0);
}
