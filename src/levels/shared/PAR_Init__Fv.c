/* PAR_Init__Fv -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the page count and the size of the particle memory and, the first time,
 * creates the default particle material: additive, seen from both sides, without depth writes.
 */

typedef struct AglTexture AglTexture;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    unsigned long long flags;       /* 0x00 */
    union {
        unsigned long long bits;    /* 0x08: bit 0 = depth write, then the depth test */
        struct {
            int depth;              /* 0x08 */
            unsigned short cull;    /* 0x0C */
        } part;
    } mode;
    unsigned long long alpha;       /* 0x10 */
    unsigned long long pad_18;
    unsigned long long test;        /* 0x20 */
} RenderState;

typedef struct AglMaterial {
    char pad_00[0x58];
    RenderState state;              /* 0x58 */
} AglMaterial;

/* The pointer to the default material, a static object of its own. */
typedef struct DefaultMaterial {
    AglMaterial *material;          /* 0x00 */
} DefaultMaterial;

typedef struct PAR_Memory {
    char pad_00[0x8];
    int pageCount;                  /* 0x08 */
    char pad_0C[0x2C];
    int size;                       /* 0x38 */
} PAR_Memory;

extern PAR_Memory D_L01_003223D0;
extern DefaultMaterial D_L01_00254FEC;

extern AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);
extern AglMaterial *CreateMaterial__10AglPrimMgrP10AglTexture(AglTexture *texture);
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

void PAR_Init__Fv(void)
{
    D_L01_003223D0.pageCount = 0;
    D_L01_003223D0.size = 0;
    if (D_L01_00254FEC.material == 0) {
        D_L01_00254FEC.material = CreateMaterial__10AglPrimMgrP10AglTexture(
            GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0));
        D_L01_00254FEC.material->state.mode.part.cull = 2;
        SetAdditive(&D_L01_00254FEC.material->state);
        DisableDepthWrite(&D_L01_00254FEC.material->state);
    }
}
