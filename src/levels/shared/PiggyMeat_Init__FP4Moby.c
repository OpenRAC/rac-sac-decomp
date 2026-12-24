/* PiggyMeat_Init__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a piece of meat in the air and resets its flare.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

/* The glowing particle that leads the eaten meat to the player. */
typedef struct GlowLink {
    VEC3 offset;                    /* 0x00 */
    char pad_0C[0x14];
    VEC3 velocity;                  /* 0x20 */
    char pad_2C[4];
    VEC3 start;                     /* 0x30 */
} GlowLink;

typedef struct Glow {
    char pad_00[0xC];
    VEC3 pos;                       /* 0x0C */
    char pad_18[0xC];
    GlowLink link;                  /* 0x24 */
} Glow;

typedef struct AttentionGetter_Flare {
    char pad_00[0x30];
} AttentionGetter_Flare;

typedef struct PiggyMeatState {
    AttentionGetter_Flare flare;    /* 0x00 */
    int type;                       /* 0x30 */
    VEC3 velocity;                  /* 0x34 */
    float gravity;                  /* 0x40 */
    float floorHeight;              /* 0x44 */
    unsigned char landed;           /* 0x48 */
    char pad_49[3];
    Glow *glow;                     /* 0x4C */
} PiggyMeatState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PiggyMeatState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct FLARE_ClusterConfig {
    float baseSize;                 /* 0x00 */
    char pad_04[0x94];
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    unsigned int texture;           /* 0x00 */
    unsigned int material;          /* 0x04 */
    FLARE_ClusterConfig cluster;    /* 0x08 */
} AttentionGetter_FlareConfig;

extern AttentionGetter_FlareConfig g_AttentionGetter_flareConfig[];

extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(AttentionGetter_Flare *flare, const FLARE_ClusterConfig *config, int cards);

static __inline__ void ResetFlare(AttentionGetter_Flare *flare, int kind)
{
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(flare, &g_AttentionGetter_flareConfig[kind].cluster, 2);
}

int PiggyMeat_Init__FP4Moby(Moby *self)
{
    PiggyMeatState *state = self->state;

    state->landed = 0;
    ResetFlare(&state->flare, 1);
    return 1;
}
