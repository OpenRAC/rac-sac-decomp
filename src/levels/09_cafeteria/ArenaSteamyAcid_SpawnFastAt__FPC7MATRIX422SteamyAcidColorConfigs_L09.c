/* ArenaSteamyAcid_SpawnFastAt__FPC7MATRIX422SteamyAcidColorConfigs -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a pour of steamy acid that starts without its usual delay.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SteamyAcidState {
    int pourTime;                   /* 0x00 */
    int lifeTime;                   /* 0x04 */
    int splashTime;                 /* 0x08 */
    int delay;                      /* 0x0C */
    VEC3 pos;                       /* 0x10 */
    float scroll[3];                /* 0x1C */
    int unk_28;                     /* 0x28 */
    int unk_2C;                     /* 0x2C */
    int colorConfig;                /* 0x30 */
    float unk_34;                   /* 0x34 */
    unsigned int sound;             /* 0x38 */
} SteamyAcidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x7];
    unsigned char color;            /* 0x47 */
    char pad_48[0x10];
    SteamyAcidState *state;         /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float lifeTime;                 /* 0x70 */
    char pad_74[0xC];
} Moby;

extern Moby *ArenaSteamyAcid_SpawnAt__FPC7MATRIX422SteamyAcidColorConfigs(const MATRIX4 *matrix, int colorConfig);

Moby *ArenaSteamyAcid_SpawnFastAt__FPC7MATRIX422SteamyAcidColorConfigs(const MATRIX4 *matrix, int colorConfig)
{
    Moby *moby = ArenaSteamyAcid_SpawnAt__FPC7MATRIX422SteamyAcidColorConfigs(matrix, colorConfig);

    if (moby != 0) {
        moby->state->delay = 0;
    }
    return moby;
}
