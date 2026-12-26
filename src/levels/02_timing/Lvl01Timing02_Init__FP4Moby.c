/* Lvl01Timing02_Init__FP4Moby -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the second timing section, stretches its eight laser beams between the
 * points of the two linked curves and picks a random target near the end of each beam. The first
 * call also creates the shared additive material of the section. The loop resets the timers when
 * it has run out of beams. Always returns 1.
 *
 * The check for a missing curve in front of the loop is ours: nothing reads its answer and no
 * instruction is left of it. The retail code shows only that something stood there: all constants
 * and index products stay inside the loop, as they do when the compiler cannot tell yet that the
 * first test of the counter, which starts at zero, always lets it in.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0xC0];
    VEC3 start;                     /* 0xC0 */
    VEC3 end;                       /* 0xCC */
    char pad_D8[0x3C];
} SecurityLaserBeam;

/* A position on the floor. */
typedef struct FloorPoint {
    float x, z;
} FloorPoint;

typedef struct LaserFieldState {
    SecurityLaserBeam lasers[8];    /* 0x000 */
    FloorPoint targets[8];          /* 0x8A0 */
    FloorPoint origins[8];          /* 0x8E0 */
    float successTime;              /* 0x920 */
} LaserFieldState;

typedef struct CurveData {
    int count;                      /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} CurveData;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct CurveLink {
    CurveData *curve;
} CurveLink;

typedef struct LaserFieldLinks {
    MobyLink controller;            /* 0x00 */
    MobyLink buttons;               /* 0x04 */
    CurveLink startCurve;           /* 0x08 */
    CurveLink endCurve;             /* 0x0C */
} LaserFieldLinks;

typedef struct Moby {
    char pad_00[0x54];
    LaserFieldLinks *links;         /* 0x54 */
    LaserFieldState *state;         /* 0x58 */
    char pad_5C[0x14];
    float moveTime;                 /* 0x70 */
} Moby;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    unsigned long flags;            /* 0x00 */
    union {
        unsigned long bits;         /* 0x08: bit 0 = depth write, then the depth test */
        struct {
            int depth;              /* 0x08 */
            unsigned short cull;    /* 0x0C */
        } part;
    } mode;
    unsigned long alpha;            /* 0x10 */
    unsigned long pad_18;
    unsigned long test;             /* 0x20 */
} RenderState;

typedef struct PrimMaterial {
    char pad_00[0x58];
    RenderState state;              /* 0x58 */
} PrimMaterial;

typedef struct MaterialRef {
    PrimMaterial *material;
} MaterialRef;

struct AglTexture;

/* The additive material of the section, created on first use. */
extern MaterialRef D_L02_002120C0;
/* The number of the texture it is made with. */
extern unsigned int D_L02_002C1CAC;

extern int rand(void);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern struct AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int name);
extern PrimMaterial *CreateMaterial__10AglPrimMgrP10AglTexture(struct AglTexture *texture);
extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int value);

static __inline__ float Random(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return Random() * range + low;
}

static __inline__ void Copy(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->z = v->z;
}

/* Reads a point of the linked curve and puts it on the floor plane. */
static __inline__ void GetFloorPoint(VEC3 *out, const CurveLink *link, unsigned int index)
{
    out->y = 0.0f;
    CopyXZ(out, &link->curve->points[index]);
}

static __inline__ void SetFloor(FloorPoint *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static __inline__ void ToFloor(FloorPoint *out, const VEC3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ RenderState *GetRenderState(const MaterialRef *ref)
{
    return &ref->material->state;
}

static __inline__ void SetDepthTest(RenderState *state, int test)
{
    state->test = 0x11001 | (unsigned long)(test & 0xFFFF) << 17;
}

static __inline__ void DisableDepthWrite(RenderState *state)
{
    state->mode.bits &= ~1UL;
    SetDepthTest(state, state->mode.bits >> 1);
}

/* Sets the first pass blending and keeps the second pass. */
static __inline__ void SetAlpha(RenderState *state, unsigned long alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

static __inline__ void SetBlend(RenderState *state, int mode, unsigned long alpha)
{
    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, mode);
    SetAlpha(state, alpha);
}

int Lvl01Timing02_Init__FP4Moby(Moby *self)
{
    LaserFieldLinks *links = self->links;
    LaserFieldState *state = self->state;
    CurveData *startCurve;
    VEC4 *points;
    unsigned int i = 0;
    int missing;

    MOBY_InitMobyLink__FP8MobyLinkb(&links->controller, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&links->buttons, 0);
    MOBY_InitCurveLink__FP9CurveLink(&links->startCurve);
    startCurve = links->startCurve.curve;
    MOBY_InitCurveLink__FP9CurveLink(&links->endCurve);
    points = links->endCurve.curve->points;
    missing = startCurve == 0 || links->endCurve.curve == 0;
    for (;; i++) {
        SecurityLaserBeam *laser;

        if (i >= 8) {
            self->moveTime = 0.0f;
            state->successTime = 0.0f;
            break;
        }
        laser = &state->lasers[i];
        Copy(&laser->start, &startCurve->points[i]);
        GetFloorPoint(&laser->end, &links->endCurve, i);
        ToFloor(&state->origins[i], &laser->end);
        SetFloor(&state->targets[i], points[i].x + RandomRange(-0.3f, 0.3f), points[i].z + RandomRange(-2.0f, 2.0f));
    }
    if (D_L02_002120C0.material == 0) {
        D_L02_002120C0.material = CreateMaterial__10AglPrimMgrP10AglTexture(GetTextureID__14DrawObjManagerUi(D_L02_002C1CAC));
        GetRenderState(&D_L02_002120C0)->mode.part.cull = 2;
        SetBlend(GetRenderState(&D_L02_002120C0), 3, 0x48);
        DisableDepthWrite(GetRenderState(&D_L02_002120C0));
    }
    return 1;
}
