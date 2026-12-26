/* TieSlider_Update__FP4Mobyf -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the piece of scenery of a slider one step along its way, starts over from the place of the object
 * when the way is done, and swings it to and fro around its axis.  The retail code also adds and subtracts
 * zero while it works out the curve of the swing, and loads a turn of zero that is replaced before it is
 * used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Tie {
    MATRIX4 matrix;                 /* 0x00 */
} Tie;

typedef struct TieSliderParams {
    Tie *tie;                       /* 0x00 */
    float speed;                    /* 0x04 */
    float distance;                 /* 0x08 */
    float angle;                    /* 0x0C */
    float angularSpeed;             /* 0x10 */
    float slope;                    /* 0x14 */
} TieSliderParams;

typedef struct TieSliderState {
    float swing;                    /* 0x00 */
    float angle;                    /* 0x04 */
    VEC3 step;                      /* 0x08 */
    float duration;                 /* 0x14 */
    float timer;                    /* 0x18 */
    float swingRate;                /* 0x1C */
} TieSliderState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    TieSliderParams *params;        /* 0x54 */
    TieSliderState *state;          /* 0x58 */
} Moby;

extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *matrix, float x, float y, float z, float angle);

static __inline__ void CopyMatrix4(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->row[2].x = src->row[2].x;
    dst->row[2].y = src->row[2].y;
    dst->row[2].z = src->row[2].z;
    dst->row[2].w = src->row[2].w;
    dst->row[0].x = src->row[0].x;
    dst->row[0].y = src->row[0].y;
    dst->row[0].z = src->row[0].z;
    dst->row[0].w = src->row[0].w;
    dst->row[1].x = src->row[1].x;
    dst->row[1].y = src->row[1].y;
    dst->row[1].z = src->row[1].z;
    dst->row[1].w = src->row[1].w;
    dst->row[3].x = src->row[3].x;
    dst->row[3].y = src->row[3].y;
    dst->row[3].z = src->row[3].z;
    dst->row[3].w = src->row[3].w;
}

static __inline__ void Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void CopyXYZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* A cubic curve through four values; t runs from the second to the third. */
static __inline__ float Cubic(float t, float before, float from, float to, float after)
{
    float t2 = t * t;
    float a = after - to - before + from;
    float b = before - from - a;
    float c = to - before;

    return a * t2 * t + b * t2 + c * t + from;
}

static __inline__ float Curve(float slope, float from, float to, float t)
{
    return Cubic(t, to - slope, from, to, from + slope);
}

void TieSlider_Update__FP4Mobyf(Moby *self, float dt)
{
    TieSliderState *state = self->state;
    TieSliderParams *params = self->params;
    VEC3 pos;
    float t;
    float turn;

    state->timer -= 1.0f;
    if (state->timer != 0.0f) {
        Add((VEC3 *)&params->tie->matrix.row[3], &state->step);
    } else {
        CopyMatrix4(&params->tie->matrix, &self->matrix);
        state->timer = state->duration;
    }
    CopyXYZ(&pos, (const VEC3 *)&params->tie->matrix.row[3]);
    t = state->swing;
    turn = 0.0f;
    if (params->angularSpeed != 0.0f && params->angle != 0.0f) {
        float angle;

        if (self->mode == 1) {
            t -= state->swingRate;
            if (t <= 0.0f)
                self->mode = 2;
        } else {
            t += state->swingRate;
            if (t >= 1.0f)
                self->mode = 1;
        }
        turn = params->angle * Curve(params->slope, 0.0f, 1.0f, t) - params->angle * 0.5f;
        state->swing = t;
        angle = turn;
        turn -= state->angle;
        state->angle = angle;
        VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(&params->tie->matrix, params->tie->matrix.row[2].x,
            params->tie->matrix.row[2].y, params->tie->matrix.row[2].z, turn * 3.1415927f / 180.0f);
    }
    CopyXYZ((VEC3 *)&params->tie->matrix.row[3], &pos);
}
