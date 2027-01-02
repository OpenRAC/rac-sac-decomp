/* Level08Fan_SetTranslation__FP4MobyPC4VEC2 -- 220 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Stores the direction and the length of the fan's air stream and the rate at
 * which the stream moves.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct FanParams {
    float time;                     /* 0x00 */
} FanParams;

typedef struct FanState {
    char pad_00[0x1C];
    float distance;                 /* 0x1C */
    float step;                     /* 0x20 */
    VEC2 direction;                 /* 0x24 */
} FanState;

typedef struct Moby {
    char pad_00[0x54];
    FanParams *params;              /* 0x54 */
    FanState *state;                /* 0x58 */
} Moby;

extern float sqrtf(float x);

/* Writes the unit vector of another and returns the length that one had. */
static __inline__ float Normalize(VEC2 *out, const VEC2 *in)
{
    float one = 1.0f;
    float scale = in->x * in->x + in->y * in->y;
    float length;

    if (scale < 9.53674316e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    out->x = scale * in->x;
    out->y = scale * in->y;
    return length;
}

void Level08Fan_SetTranslation__FP4MobyPC4VEC2(Moby *self, const VEC2 *translation)
{
    FanState *state = self->state;
    FanParams *params = self->params;
    float length = Normalize(&state->direction, translation);

    state->distance = length;
    state->step = length / (params->time * 25.0f);
}
