/* ExpatGuard_StayBehind__FP4MobyP5Curve -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the guard stay behind on a curve, starting from its first point.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    int unk_00;
    VEC4 *points;             /* 0x04 */
} Curve;

typedef struct {
    char pad_00[0x3C];
    Curve *curve;             /* 0x3C */
    VEC3 target;              /* 0x40 */
    unsigned char unk_4C;     /* 0x4C */
    char pad_4D[0x4B];
    int unk_98;               /* 0x98 */
} GuardState;

static __inline__ void CopyVec3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ExpatGuard_StayBehind__FP4MobyP5Curve(Moby *self, Curve *curve)
{
    GuardState *state = (GuardState *)self->state;

    self->mode = 2;
    state->unk_98 = 0;
    state->curve = curve;
    state->unk_4C = 0;
    CopyVec3(&state->target, &curve->points[0]);
}
