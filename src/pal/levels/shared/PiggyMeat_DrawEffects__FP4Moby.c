/* PiggyMeat_DrawEffects__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Animates the flare of a piece of meat that lies on the ground, asks for it to be drawn
 * this frame and turns the meat slowly.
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

struct DRAW_RenderContext;

extern void FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(AttentionGetter_Flare *flare, const FLARE_ClusterConfig *config, int cards);
extern void PiggyMeat_PreRender__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *arg);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const struct DRAW_RenderContext *, void *), void *arg, unsigned int flags);
extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(void *matrix, float angle);

static __inline__ const AttentionGetter_FlareConfig *GetFlareConfig(int kind)
{
    return &g_AttentionGetter_flareConfig[kind];
}

void PiggyMeat_DrawEffects__FP4Moby(Moby *self)
{
    FLARE_Update__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(&self->state->flare, &GetFlareConfig(1)->cluster, 2);
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(PiggyMeat_PreRender__FPC18DRAW_RenderContextPv, self, 0);
    VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(self, 120.0f * 3.14159274f / 180.0f * (1.0f / 25.0f));
}
