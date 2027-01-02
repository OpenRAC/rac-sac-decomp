/* Arena4Shower_PushEnemies__FP4Moby -- 396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves every enemy caught in the shower 1.2 units towards the drain, and drops
 * those the drain has caught from the list.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct ShowerParams {
    Moby *drain;                    /* 0x00 */
} ShowerParams;

typedef struct ShowerState {
    char pad_00[0x18];
    Moby *caught[12];               /* 0x18 */
    unsigned int caughtCount;       /* 0x48 */
} ShowerState;

extern float sqrtf(float x);
extern int Arena4Drain_IsMobyCaught__FP4MobyT0(Moby *drain, Moby *moby);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    Scale(v, length / Length(v));
}

void Arena4Shower_PushEnemies__FP4Moby(Moby *self)
{
    ShowerState *state = self->state;
    ShowerParams *params = self->params;
    unsigned int i;

    for (i = 0; i < state->caughtCount; i++) {
        if (Arena4Drain_IsMobyCaught__FP4MobyT0(params->drain, state->caught[i])) {
            state->caughtCount--;
            state->caught[i] = state->caught[state->caughtCount];
        } else {
            VEC3 push;

            Subtract(&push, &state->caught[i]->pos, &params->drain->pos);
            SetLength(&push, -30.0f * (1.0f / 25.0f));
            Add(&state->caught[i]->pos, &push);
        }
    }
}
