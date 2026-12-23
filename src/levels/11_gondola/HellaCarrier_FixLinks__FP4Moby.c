/* HellaCarrier_FixLinks__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the carrier's path and counts the points of it that carry a value.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    int value;                      /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    CurvePoint *points;             /* 0x04 */
    char pad_08[0xC];
    unsigned short count;           /* 0x14 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct HellaCarrierParams {
    CurveLink path;                 /* 0x00 */
} HellaCarrierParams;

typedef struct HellaCarrierState {
    char pad_00[0x4C];
    unsigned int markedPoints;      /* 0x4C */
} HellaCarrierState;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);

void HellaCarrier_FixLinks__FP4Moby(Moby *self)
{
    HellaCarrierParams *params = self->params;
    HellaCarrierState *state = self->state;
    Curve *curve;
    unsigned int i;

    MOBY_InitCurveLink__FP9CurveLink(&params->path);
    state->markedPoints = 0;
    curve = params->path.curve;
    if (curve != 0) {
        unsigned int count = curve->count;

        for (i = 0; i < count; i++) {
            if (curve->points[i].value != 0)
                state->markedPoints++;
        }
    }
}
