/* Arena5SpotlightCtrl_Init__FP4Moby -- 308 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up an arena spotlight: takes the default light parameters, resolves the links
 * to its curve, enemy list and turrets, and aims it at the start of the curve.
 * Returns 0 when the curve is missing.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Curve {
    int unk_00;
    VEC3 *points;                   /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct SpotlightParams {
    float tangent;                  /* 0x00 */
    float cosine;                   /* 0x04 */
    float sine;                     /* 0x08 */
    unsigned int color;             /* 0x0C */
    int unk_10[4];                  /* 0x10 */
} SpotlightParams;

typedef struct SpotlightCtrlProps {
    CurveLink curve;                /* 0x00 */
    float speed;                    /* 0x04 */
    MobyLink enemyList;             /* 0x08 */
    MobyLink turretA;               /* 0x0C */
    MobyLink turretB;               /* 0x10 */
} SpotlightCtrlProps;

typedef struct SpotlightCtrlState {
    void *light;                    /* 0x00 */
    char pad_04[0x30];
    VEC3 aim;                       /* 0x34 */
    float unk_40;                   /* 0x40 */
    VEC3 velocity;                  /* 0x44 */
    unsigned char reverse;          /* 0x50 */
    unsigned char curveIndex;       /* 0x51 */
    char pad_52[0xE];
    SpotlightParams params;         /* 0x60 */
    float blendStep;                /* 0x80 */
    float blend;                    /* 0x84 */
    unsigned int enemyIndex;        /* 0x88 */
    int delay;                      /* 0x8C */
    int fireModeB;                  /* 0x90 */
    int projectileB;                /* 0x94 */
    int fireModeA;                  /* 0x98 */
    int projectileA;                /* 0x9C */
} SpotlightCtrlState;

typedef struct Moby {
    char pad_00[0x54];
    SpotlightCtrlProps *props;      /* 0x54 */
    SpotlightCtrlState *state;      /* 0x58 */
} Moby;

extern const SpotlightParams D_L25_003DAEC0;

extern void Spotlight_Init__Fv(void);
extern int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Arena5SpotlightCtrl_Init__FP4Moby(Moby *moby)
{
    SpotlightCtrlState *state = moby->state;
    SpotlightCtrlProps *props = moby->props;

    Spotlight_Init__Fv();
    state->params = D_L25_003DAEC0;
    state->blendStep = 6.0f * (1.0f / 50.0f);
    state->blend = 0.0f;
    state->enemyIndex = 0;
    state->delay = 0;
    state->light = 0;
    if (!MOBY_InitCurveLink__FP9CurveLink(&props->curve)) {
        return 0;
    } else {
        MOBY_InitMobyLink__FP8MobyLinkb(&props->enemyList, 0);
        MOBY_InitMobyLink__FP8MobyLinkb(&props->turretB, 0);
        MOBY_InitMobyLink__FP8MobyLinkb(&props->turretA, 0);
        Copy(&state->aim, props->curve.curve->points);
        Copy(&state->velocity, props->curve.curve->points);
        state->reverse = 1;
        state->curveIndex = 0;
        state->fireModeB = 3;
        state->fireModeA = 3;
        return 1;
    }
}
