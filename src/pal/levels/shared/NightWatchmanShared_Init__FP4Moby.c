/* NightWatchmanShared_Init__FP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the parts all night watchmen share: the arm joint, the spotlight's
 * settings and, once, the additive material the light is drawn with.
 */

struct AglTexture;
struct ANIM_Mixer;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    unsigned long long flags;               /* 0x00 */
    union {
        unsigned long long bits;            /* 0x08: bit 0 = depth write, then the depth test */
        struct {
            int depth;                      /* 0x08 */
            unsigned short cull;            /* 0x0C */
        } part;
    } mode;
    unsigned long long alpha;               /* 0x10 */
    unsigned long long pad_18;
    unsigned long long test;                /* 0x20 */
} RenderState;

typedef struct AglMaterial {
    char pad_00[0x58];
    RenderState state;                      /* 0x58 */
} AglMaterial;

typedef struct ANIM_Manipulator {
    char pad_00[0x34];
} ANIM_Manipulator;

typedef struct NightWatchmanState {
    char pad_00[0x2C];
    struct Spotlight *spotlight;            /* 0x2C */
    int unk_30;                             /* 0x30 */
    int litTime;                            /* 0x34 */
    int unk_38;                             /* 0x38 */
    unsigned int color;                     /* 0x3C */
    float unk_40;                           /* 0x40 */
    ANIM_Manipulator arm;                   /* 0x44 */
    unsigned char spotlightOn;              /* 0x78 */
} NightWatchmanState;

typedef struct Moby {
    char pad_00[0x48];
    struct ANIM_Mixer *mixer;               /* 0x48 */
    char pad_4C[0xC];
    NightWatchmanState *state;              /* 0x58 */
} Moby;

/* The material shared by all spotlights, created on first use. */
typedef struct MaterialRef {
    AglMaterial *material;
} MaterialRef;

extern MaterialRef D_L01_0026D0BC;
extern void NightWatchmanRoot_Init__FP4Moby(Moby *self);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int bone,
                                                          unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(struct ANIM_Mixer *mixer,
                                                                  ANIM_Manipulator *manipulator);
extern AglMaterial *CreateMaterial__10AglPrimMgrP10AglTexture(struct AglTexture *texture);
extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int value);

static __inline__ void SetDepthTest(RenderState *state, int test)
{
    state->test = 0x11001 | (unsigned long long)(test & 0xFFFF) << 17;
}

static __inline__ void DisableDepthWrite(RenderState *state)
{
    state->mode.bits &= ~1ULL;
    SetDepthTest(state, state->mode.bits >> 1);
}

/* Sets the first pass blending and keeps the second pass. */
static __inline__ void SetAlpha(RenderState *state, unsigned long long alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

static __inline__ void SetAdditive(RenderState *state)
{
    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, 3);
    SetAlpha(state, 0x48);
}

void NightWatchmanShared_Init__FP4Moby(Moby *self)
{
    NightWatchmanState *state;

    NightWatchmanRoot_Init__FP4Moby(self);
    state = self->state;
    state->unk_30 = 0;
    state->litTime = 0;
    state->spotlight = 0;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&state->arm, 13, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->mixer, &state->arm);
    state->spotlightOn = 0;
    state->unk_38 = 0;
    state->color = 0xCC5555FF;
    state->unk_40 = 6.0f * (1.0f / 50.0f);
    if (D_L01_0026D0BC.material == 0) {
        D_L01_0026D0BC.material = CreateMaterial__10AglPrimMgrP10AglTexture(0);
        D_L01_0026D0BC.material->state.mode.part.cull = 2;
        SetAdditive(&D_L01_0026D0BC.material->state);
        DisableDepthWrite(&D_L01_0026D0BC.material->state);
    }
}
