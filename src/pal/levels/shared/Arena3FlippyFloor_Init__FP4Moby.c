/* Arena3FlippyFloor_Init__FP4Moby -- 468 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares a floor that flips: picks a random turn, keeps the matrix it starts from
 * and the place of the linked moby relative to it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct Moby Moby;

typedef struct FlippyFloorParams {
    Moby *rider;                    /* 0x00 */
} FlippyFloorParams;

typedef struct FlippyFloorState {
    float angle;                    /* 0x00 */
    float speed;                    /* 0x04 */
    float delay;                    /* 0x08 */
    MATRIX4 start;                  /* 0x0C */
    MATRIX43 riderLocal;            /* 0x4C */
    unsigned char flipped;          /* 0x7C */
} FlippyFloorState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    FlippyFloorParams *params;      /* 0x54 */
    FlippyFloorState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

extern int rand(void);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *m, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4T1(MATRIX43 *out, const MATRIX4 *a, const MATRIX4 *b);

#define DEGREES(x) ((x) * 3.14159265f / 180.0f)

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

/* A random speed in one of two directions. */
static __inline__ float RandomTurn(float min, float max, int directions)
{
    float range = max - min;
    float extra = rand() * (1.0f / 2147483648.0f) * range;
    float direction = rand() % directions * 2.0f + -1.0f;

    return (extra + min) * direction;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

/* Picks how fast, which way round and how soon the floor turns next. */
static __inline__ void PickFlip(FlippyFloorState *state)
{
    state->angle = 0.0f;
    state->speed = RandomTurn(DEGREES(120.0f) * (1.0f / 25.0f), DEGREES(180.0f) * (1.0f / 25.0f), 2);
    state->flipped = 0;
    state->delay = RandomRange(0.0f, 1.0f);
}

int Arena3FlippyFloor_Init__FP4Moby(Moby *self)
{
    FlippyFloorParams *params = self->params;
    FlippyFloorState *state = self->state;
    MATRIX4 inverse;

    if (params->rider == 0) {
        return 0;
    }
    params->rider->flags |= 0x400;
    PickFlip(state);
    CopyMatrix(&state->start, &self->matrix);
    self->mode = 1;
    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &self->matrix, 0);
    MatrixMul__FP8MATRIX43PC7MATRIX4T1(&state->riderLocal, &params->rider->matrix, &inverse);
    return 1;
}
