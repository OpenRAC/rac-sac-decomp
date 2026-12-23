/* ArenaTyranoid_InitType__FP8MobyType -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all arena tyranoids share: the range of their mobys, the
 * glowing sphere of the super roll, particle materials and sounds.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyPointer {
    Moby *value;                    /* 0x00 */
} MobyPointer;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct DRAW_VertexUVColorPos {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    short x, y, z;                  /* 0x08 */
    short pad_0E;
} DRAW_VertexUVColorPos;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct FootstepSounds {
    char pad_00[0x240];
} FootstepSounds;

extern MobyPointer D_L03_002951C8;
extern MobyPointer D_L03_002951CC;
extern int g_aTyranoid_SuperRoll_FresnelVertCount;
extern DRAW_VertexUVColorPos *D_L03_002951D4;
extern unsigned int g_aTyranoid_SuperRoll_SphereDrawMaterial;
extern int D_L03_002951E0;
extern int D_L03_00295230;
extern FootstepSounds D_L03_003D8058[3];
extern SoundHandle D_L03_003D8718[];
extern const unsigned int D_L03_002D6110[];
extern int g_ParticleTextureHandles[];

extern int DRAW_GetSphereVertexCount__Fii(int rings, int segments);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(DRAW_VertexUVColorPos *verts, int count, int rings, int segments, float start, float end, float power);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *sounds, unsigned int bank, unsigned int name);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SoundHandle *h, unsigned int id, const unsigned int *list, int count);

static __inline__ void *AllocVerts(unsigned int size)
{
    void *mem = VRAM_Alloc__FUi(size);

    if (mem == 0 && size != 0) {
        mem = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return mem;
}

void ArenaTyranoid_InitType__FP8MobyType(MobyType *type)
{
    int count;
    DRAW_VertexUVColorPos *verts;

    D_L03_002951C8.value = type->mobys;
    D_L03_002951CC.value = type->mobys + type->numMobys;

    count = DRAW_GetSphereVertexCount__Fii(6, 15);
    verts = AllocVerts(count * sizeof(DRAW_VertexUVColorPos));
    DRAW_FormSphereFresnel__FP21DRAW_VertexUVColorPosiiifff(verts, count, 6, 15, 0.0f, 1.57079637f, 2.0f);
    D_L03_002951D4 = verts;
    g_aTyranoid_SuperRoll_FresnelVertCount = count;
    g_aTyranoid_SuperRoll_SphereDrawMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[202], 0, 0, 1, 0, 0, 3, 5, 0);
    D_L03_002951E0 = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[288], 0, 0, 1, 0, 1, 3, 5, 0));
    D_L03_00295230 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[301], 0, 0, 1, 0, 0, 1, 5, 0));
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D8058[0], 0x6DBE0EA3, 0x425942AE);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D8058[1], 0x6DBE0EA3, 0x425942AE);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D8058[2], 0x6DBE0EA3, 0xB959F1EE);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D8718, 0x76D1C202, D_L03_002D6110, 1);
}
