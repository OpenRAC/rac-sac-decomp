/* Lvl07GearEventCtrl_Init__FP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the gear event up: takes the direction of its track from the first two points
 * of the path and, when the event's door is already open, puts it in its final state.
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

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct TrackPath {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
} TrackPath;

typedef struct TrackParams {
    TrackPath *path;                /* 0x00 */
} TrackParams;

typedef struct GearEventState {
    int unk_00;                     /* 0x00 */
    VEC3 direction;                 /* 0x04 */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    int unk_18;                     /* 0x18 */
    float unk_1C;                   /* 0x1C */
} GearEventState;

typedef struct GearEventParams {
    char pad_00[0x14];
    Moby *track;                    /* 0x14 */
    char pad_18[4];
    int unk_1C;                     /* 0x1C */
} GearEventParams;

extern float sqrtf(float x);
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int id);
extern void Lvl07GearEventCtrl_ForceEnd__FP4Moby(Moby *moby);

static __inline__ void VEC_Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float VEC_LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Fails when the vector is too short to have a direction. */
static __inline__ unsigned char VEC_TryNormalize(VEC3 *v)
{
    float lengthSquared = VEC_LengthSquared(v);

    if (lengthSquared < 9.53674316e-07f)
        return 0;
    VEC_Scale(v, 1.0f / sqrtf(lengthSquared));
    return 1;
}

int Lvl07GearEventCtrl_Init__FP4Moby(Moby *self)
{
    GearEventParams *params = self->params;
    GearEventState *state = self->state;
    TrackParams *track = params->track->params;
    VEC4 *points;

    state->unk_14 = params->unk_1C;
    state->unk_1C = 0.85f;
    state->unk_18 = 0;
    state->unk_00 = 0;
    state->unk_10 = 0;
    points = track->path->points;
    VEC_Subtract(&state->direction, &points[1], &points[0]);
    if (!VEC_TryNormalize(&state->direction))
        return 0;
    if (GLOBALVARS_IsDoorOpen__FUi(self->door)) {
        Lvl07GearEventCtrl_ForceEnd__FP4Moby(self);
        self->mode = 8;
    }
    return 1;
}
