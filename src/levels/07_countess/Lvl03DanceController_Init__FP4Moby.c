/* Lvl03DanceController_Init__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the state of the dance controller, resolves its links and clears
 * the values of the dance.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;
typedef struct MobyLink MobyLink;
typedef struct CurveLink CurveLink;

/* A timed blend that starts out finished. */
typedef struct DanceBlend {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
    float unk_0C;                   /* 0x0C */
} DanceBlend;

typedef struct ClankSnapper {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
} ClankSnapper;

typedef struct DanceControllerState {
    Moby *active;                   /* 0x000 */
    char pad_004[0x17C];
    DanceBlend blend;               /* 0x180 */
    ClankSnapper snapper;           /* 0x190 */
    VEC3 offset;                    /* 0x19C */
    char pad_1A8[0x18];
    unsigned char wooshState;       /* 0x1C0 */
} DanceControllerState;

typedef struct DanceControllerParams {
    Moby *first;                    /* 0x00 */
    Moby *unk_04;                   /* 0x04 */
    void *unk_08;                   /* 0x08 */
    void *unk_0C;                   /* 0x0C */
    Moby *unk_10;                   /* 0x10 */
} DanceControllerParams;

struct Moby {
    char pad_00[0x54];
    DanceControllerParams *params;  /* 0x54 */
    DanceControllerState *state;    /* 0x58 */
};

extern Moby *D_L07_0025BFC0;
extern unsigned char D_L07_00306FAC;
extern const VEC3 g_zeroVec3;
extern const char _vt$14EffectCallback[];
extern const char _vt$12ClankSnapper[];
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ DanceBlend *ConstructBlend(DanceBlend *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->unk_0C = 1.0f;
    return self;
}

static __inline__ ClankSnapper *ConstructEffectCallback(ClankSnapper *self)
{
    self->vtable = _vt$14EffectCallback;
    self->unk_00 = 0;
    return self;
}

static __inline__ ClankSnapper *ConstructSnapper(ClankSnapper *self)
{
    ConstructEffectCallback(self);
    self->vtable = _vt$12ClankSnapper;
    self->unk_04 = 0;
    return self;
}

static __inline__ DanceControllerState *ConstructState(DanceControllerState *self)
{
    if (self != 0) {
        ConstructBlend(&self->blend);
        ConstructSnapper(&self->snapper);
    }
    return self;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Lvl03DanceController_Init__FP4Moby(Moby *self)
{
    DanceControllerParams *params = self->params;
    DanceControllerState *state = ConstructState(self->state);

    D_L07_0025BFC0 = self;
    MOBY_InitMobyLink__FP8MobyLinkb((MobyLink *)&params->first, 0);
    MOBY_InitMobyLink__FP8MobyLinkb((MobyLink *)&params->unk_04, 0);
    MOBY_InitCurveLink__FP9CurveLink((CurveLink *)&params->unk_08);
    MOBY_InitCurveLink__FP9CurveLink((CurveLink *)&params->unk_0C);
    MOBY_InitMobyLink__FP8MobyLinkb((MobyLink *)&params->unk_10, 0);
    state->active = 0;
    state->wooshState = 0;
    CopyVec(&state->offset, &g_zeroVec3);
    if (!GLOBAL_GetFlagBit__FUiUc(0x19, 5)) {
        D_L07_00306FAC = 1;
    }
    return 1;
}
