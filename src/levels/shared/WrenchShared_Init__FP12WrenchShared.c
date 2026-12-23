/* WrenchShared_Init__FP12WrenchShared -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the wrench sounds, puts the shared throw data in its idle state and
 * sets up the three streak materials.
 */

typedef unsigned int size_t;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
};

typedef struct WrenchShared {
    char pad_00[0xA8];
    VEC3 throwOffset;               /* 0xA8 */
    VEC3 throwVelocity;             /* 0xB4 */
    int throwSound;                 /* 0xC0 */
    short unk_C4;                   /* 0xC4 */
    unsigned char unk_C6;           /* 0xC6 */
    unsigned char unk_C7;           /* 0xC7 */
    unsigned char unk_C8;           /* 0xC8 */
    unsigned char unk_C9;           /* 0xC9 */
} WrenchShared;

typedef struct StreakConfig {
    char pad_00[0x68];
    unsigned int flags;             /* 0x68 */
    int unk_6C;                     /* 0x6C */
    short unk_70;                   /* 0x70 */
    char pad_72[2];
    short texture;                  /* 0x74 */
    char pad_76[0xE];
    short texture2;                 /* 0x84 */
    char pad_86[0x1E];
    unsigned char unk_A4;           /* 0xA4 */
    unsigned char unk_A5;           /* 0xA5 */
    char pad_A6[0x52];
} StreakConfig;                     /* 0xF8 bytes */

extern struct SOUND_ASSET_HANDLE D_L03_003DC2B8[2];
extern const unsigned int D_L03_002D90F8[];
extern StreakConfig D_L03_003DF450[3];
extern int G_invalidSoundHandle;
extern VEC3 G_ZeroVector;
extern int g_ParticleTextureHandles[];

extern void *memset(void *dst, int value, size_t size);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void WrenchShared_Init__FP12WrenchShared(WrenchShared *self)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DC2B8, 0xD0B1F6A7, D_L03_002D90F8, 2);

    self->throwSound = G_invalidSoundHandle;
    CopyVec3(&self->throwOffset, &G_ZeroVector);
    CopyVec3(&self->throwVelocity, &G_ZeroVector);
    self->unk_C9 = 0;
    self->unk_C6 = 0;
    self->unk_C7 = 0;
    self->unk_C8 = 0;
    self->unk_C4 = -1;

    memset(&D_L03_003DF450[0], 0, sizeof(StreakConfig));
    D_L03_003DF450[0].flags |= 2;
    D_L03_003DF450[0].unk_6C = 1;
    D_L03_003DF450[0].unk_A5 = 0x12;
    D_L03_003DF450[0].unk_A4 = 0;
    D_L03_003DF450[0].unk_70 = 1;
    D_L03_003DF450[0].texture = g_ParticleTextureHandles[81];
    D_L03_003DF450[0].texture2 = g_ParticleTextureHandles[81];

    memset(&D_L03_003DF450[1], 0, sizeof(StreakConfig));
    D_L03_003DF450[1].flags |= 2;
    D_L03_003DF450[1].unk_6C = 1;
    D_L03_003DF450[1].unk_A5 = 0x12;
    D_L03_003DF450[1].unk_A4 = 1;
    D_L03_003DF450[1].unk_70 = 1;
    D_L03_003DF450[1].texture = g_ParticleTextureHandles[81];
    D_L03_003DF450[1].texture2 = g_ParticleTextureHandles[81];

    memset(&D_L03_003DF450[2], 0, sizeof(StreakConfig));
    D_L03_003DF450[2].flags |= 6;
    D_L03_003DF450[2].unk_6C = 1;
    D_L03_003DF450[2].unk_A5 = 0x12;
    D_L03_003DF450[2].unk_A4 = 1;
    D_L03_003DF450[2].unk_70 = 1;
    D_L03_003DF450[2].texture = g_ParticleTextureHandles[81];
    D_L03_003DF450[2].texture2 = g_ParticleTextureHandles[81];
}
