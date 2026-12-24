/* HighStakesGBClank_Init__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares Clank for the giant robot arena: health, the electric arcs with their
 * material, the firecracker effect and the two hit sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct ClankState {
    void *effects;                 /* 0x00 */
    float health;                  /* 0x04 */
    float maxHealth;               /* 0x08 */
    float shownHealth;             /* 0x0C */
    void *electric[10];            /* 0x10 */
} ClankState;

typedef struct Moby Moby;

typedef struct MobySub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);  /* 0xB0 */
} MobySub;

struct Moby {
    char pad_00[0x48];
    MobySub *sub;                  /* 0x48 */
    char pad_4C[0xC];
    ClankState *state;             /* 0x58 */
};

typedef struct Electric_Config {
    char pad_00[0x10];
    unsigned int system;           /* 0x10 */
} Electric_Config;

extern int g_ParticleTextureHandles[];
extern Electric_Config D_L15_00259820;
extern SOUND_ASSET_HANDLE D_L15_003977B0[];
extern const unsigned int D_L15_002984B0[];

extern void HighStakesClank_postAnim__FP4Moby(Moby *moby);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void *Electric_GetPooledData__Fv(void);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

static __inline__ void SetMaterial(Electric_Config *config, unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

int HighStakesGBClank_Init__FP4Moby(Moby *self)
{
    ClankState *state = self->state;
    int i;

    state->effects = 0;
    self->sub->postAnim = HighStakesClank_postAnim__FP4Moby;
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(3);
    state->health = 0.0f;
    state->maxHealth = 15.0f;
    state->shownHealth = 0.0f;
    for (i = 0; i < 10; i++) {
        state->electric[i] = Electric_GetPooledData__Fv();
    }
    SetMaterial(&D_L15_00259820,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[64], 0, 1, 1, 0, 1, 3, 6, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L15_003977B0, 0x6DBE0EA3, D_L15_002984B0, 2);
    return 1;
}
