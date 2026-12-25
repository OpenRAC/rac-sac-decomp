/* Spawn__12MobyBoneGlowP4MobyPC18MobyBoneGlowConfig -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a glow on the bones of a moby: takes the duration from the configuration,
 * attaches the effect and gives it its own copy of the default particle settings.
 * The result of the attach method is not used.
 */

struct MobyBoneGlow;

/* One virtual method: the adjustment of the object, then the code. */
typedef struct MobyBoneGlowMethod {
    short delta;
    short index;
    int (*call)(void *self, void *moby);
} MobyBoneGlowMethod;

typedef struct MobyBoneGlowVTable {
    char pad_00[0x10];
    MobyBoneGlowMethod remove;              /* 0x10 */
    MobyBoneGlowMethod attach;              /* 0x18 */
    MobyBoneGlowMethod detach;              /* 0x20 */
} MobyBoneGlowVTable;

typedef struct GENPAR_MobyBoneGlowConfig {
    char pad_00[0x10];
    float unk_10;                           /* 0x10 */
    unsigned int minColor;                  /* 0x14 */
    unsigned int maxColor;                  /* 0x18 */
    char pad_1C[0x24];
} GENPAR_MobyBoneGlowConfig;

typedef struct MobyBoneGlowConfig {
    unsigned int duration;                  /* 0x00 */
    const unsigned int *minColors;          /* 0x04 */
    const unsigned int *maxColors;          /* 0x08 */
    unsigned int colorCount;                /* 0x0C */
    unsigned int colorInterval;             /* 0x10 */
    float unk_14;                           /* 0x14 */
    int unk_18;                             /* 0x18 */
    unsigned int boneCount;                 /* 0x1C, 0 for every bone */
} MobyBoneGlowConfig;

typedef struct MobyBoneGlow {
    char pad_00[0x8];
    const MobyBoneGlowVTable *vtable;       /* 0x08 */
    const MobyBoneGlowConfig *config;       /* 0x0C */
    GENPAR_MobyBoneGlowConfig particles;    /* 0x10 */
    unsigned int colorIndex;                /* 0x50 */
    unsigned int timeLeft;                  /* 0x54 */
    void *moby;                             /* 0x58 */
    struct MobyBoneGlow *next;              /* 0x5C */
} MobyBoneGlow;

extern const GENPAR_MobyBoneGlowConfig D_L03_00297300;

void Spawn__12MobyBoneGlowP4MobyPC18MobyBoneGlowConfig(MobyBoneGlow *self, void *moby, const MobyBoneGlowConfig *config)
{
    self->config = config;
    self->moby = moby;
    self->timeLeft = config->duration;
    self->vtable->attach.call((char *)self + self->vtable->attach.delta, moby);
    self->particles = D_L03_00297300;
    self->colorIndex = 0;
}
