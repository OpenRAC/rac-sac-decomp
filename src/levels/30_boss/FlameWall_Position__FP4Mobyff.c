/* FlameWall_Position__FP4Mobyff -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spreads the eight flames of the wall evenly over an arc around a centre that
 * lies one radius behind the wall.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct FlameCard {
    VEC3 pos;                               /* 0x00 */
    float size;                             /* 0x0C */
    char pad_10[0x14];
    float fullSize;                         /* 0x24 */
    char pad_28[0xC];
} FlameCard;

typedef struct FlameWallState {
    FlameCard flames[8];                    /* 0x000 */
    float numFlames;                        /* 0x1A0 */
} FlameWallState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;
    char pad_40[0x18];
    FlameWallState *state;                  /* 0x58 */
} Moby;

extern float cosf(float x);
extern float sqrtf(float x);

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = sqrtf(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

void FlameWall_Position__FP4Mobyff(Moby *self, float radius, float angle)
{
    FlameWallState *state = self->state;
    VEC3 center;
    float step = 2.0f * angle / 7.0f;
    float a = -angle;
    float s;
    float c;
    int i;

    AddScaled(&center, &self->pos, &self->forward, -radius);
    for (i = 0; i < 8; i++) {
        SinCos(a, &s, &c);
        AddScaled(&state->flames[i].pos, &center, &self->forward, c * radius);
        AddScaled(&state->flames[i].pos, &state->flames[i].pos, &self->right, s * radius);
        a += step;
    }
}
