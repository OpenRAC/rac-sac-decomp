/* Lvl01Timing03_Init__FP4Moby -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the third timing section and lays its four laser beams
 * across the corridor at the points of the linked curve.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;


/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0x5C];
    unsigned char active;           /* 0x5C */
    char pad_5D[0x5F];
    unsigned char startBurstActive; /* 0xBC */
    char pad_BD[0x3];
    VEC3 start;                     /* 0xC0 */
    VEC3 end;                       /* 0xCC */
    char pad_D8[0x18];
    unsigned char endBurstActive;   /* 0xF0 */
    char pad_F1[0x23];
} SecurityLaserBeam;

typedef struct Timing03State {
    SecurityLaserBeam lasers[4];    /* 0x000 */
    float successTime;              /* 0x450 */
} Timing03State;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct Curve {
    char pad_00[0x4];
    VEC4 *points;                   /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;
} CurveLink;

typedef struct Timing03Params {
    MobyLink previousController;    /* 0x00 */
    MobyLink controller;            /* 0x04 */
    CurveLink curve;                /* 0x08 */
} Timing03Params;

typedef struct Moby {
    char pad_00[0x54];
    Timing03Params *params;         /* 0x54 */
    Timing03State *state;           /* 0x58 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);

int Lvl01Timing03_Init__FP4Moby(Moby *self)
{
    Timing03Params *params = self->params;
    Timing03State *state = self->state;
    const VEC4 *points;
    float startX;
    float endX;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->previousController, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->controller, 0);
    MOBY_InitCurveLink__FP9CurveLink(&params->curve);
    points = params->curve.curve->points;
    startX = points[0].x + 4.8f;
    endX = startX - 9.6f;
    for (i = 0; i < 4; i++) {
        VEC3 *start = &state->lasers[i].start;
        VEC3 *end = &state->lasers[i].end;

        start->x = startX;
        end->x = endX;
        if (i & 1) {
            start->y = end->y = points[i].y;
        } else {
            start->y = 2.34f;
            end->y = 3.1f;
        }
        start->z = end->z = points[i].z;
    }
    state->successTime = 0.0f;
    return 1;
}
