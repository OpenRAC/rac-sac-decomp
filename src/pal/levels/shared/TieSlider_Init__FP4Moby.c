/* TieSlider_Init__FP4Moby -- 532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Clamps the parameters of a sliding tie, works out its step, duration and swing
 * rate, and places the tie at the start of its way. The position of the tie is
 * stored twice: the copy of the whole matrix at the end writes it again.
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

extern unsigned int MOBY_InitTieLink__FP7TieLink(TieSliderParams *link);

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

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

int TieSlider_Init__FP4Moby(Moby *self)
{
    TieSliderParams *params = self->params;
    TieSliderState *state = self->state;
    float speed;

    if (!MOBY_InitTieLink__FP7TieLink(params))
        return 0;
    if (params->angle < 0.0f)
        params->angle = 0.0f;
    if (params->angularSpeed < 0.0f)
        params->angularSpeed = 0.0f;
    if (params->distance < 0.0f)
        params->distance = 0.0f;
    if (params->speed < 0.0f)
        params->speed = 0.0f;

    SetVec3((VEC3 *)&params->tie->matrix.row[3], self->matrix.row[3].x, self->matrix.row[3].y, self->matrix.row[3].z);
    state->swing = 0.0f;
    state->angle = 0.0f;
    SetVec3(&state->step, 0.0f, 0.0f, 0.0f);
    speed = params->speed * (1.0f / 25.0f);
    AddScaled(&state->step, (const VEC3 *)&self->matrix.row[2], speed);
    state->timer = state->duration = params->distance / speed + 0.5f;
    if (params->angle != 0.0f && params->angularSpeed != 0.0f) {
        state->swingRate = 1.0f / 25.0f / (params->angle / params->angularSpeed);
    } else {
        state->swingRate = 0.0f;
    }
    CopyMatrix4(&params->tie->matrix, &self->matrix);
    return 1;
}
