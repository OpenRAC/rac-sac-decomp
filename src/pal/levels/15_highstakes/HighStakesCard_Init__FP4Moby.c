/* HighStakesCard_Init__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets a new card up: no scan line yet and a random scan speed, a type without a
 * face, its projector a little in front of it, and its present orientation as the
 * resting one.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];                            /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    float m[4][4];                          /* 0x00 */
} MATRIX4;

typedef struct HighStakesCardState {
    float scan;                             /* 0x00 */
    unsigned char fanActive;                /* 0x04 */
    unsigned char linesActive;              /* 0x05 */
    char pad_06[2];
    int type;                               /* 0x08 */
    VEC3 projector;                         /* 0x0C */
    struct Moby *other;                     /* 0x18 */
    float emitCount;                        /* 0x1C */
    float scanSpeed;                        /* 0x20 */
    char pad_24[0x60];
    MATRIX3 basis;                          /* 0x84 */
    float angle;                            /* 0xA8 */
    unsigned int sound;                     /* 0xAC */
} HighStakesCardState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    HighStakesCardState *state;             /* 0x58 */
    char pad_5C[0x14];
    float progress;                         /* 0x70 */
} Moby;

extern int rand(void);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *dst, const MATRIX4 *src);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + (float)rand() * (1.0f / 2147483648.0f) * range;
}

/* out = a + b * s */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

int HighStakesCard_Init__FP4Moby(Moby *self)
{
    HighStakesCardState *state = self->state;

    state->scan = 0.0f;
    state->fanActive = 0;
    state->other = 0;
    state->emitCount = 0.0f;
    state->type = 12;
    state->scanSpeed = RandRange(0.4f * (1.2f * (1.0f / 50.0f)), 1.2f * (1.0f / 50.0f));
    state->linesActive = 0;
    state->sound = 0;
    AddScaled(&state->projector, &self->pos, &self->forward, 0.25f);
    self->progress = 0.0f;
    self->mode = 1;
    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&state->basis, (const MATRIX4 *)self);
    state->angle = 0.0f;
    return 1;
}
