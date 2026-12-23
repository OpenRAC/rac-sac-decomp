/* SpikeActor_UpdateLowering__FP10SpikeActorP16SpikeActorTroupe -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a spike down by one step, easing its position between the lowered and the
 * raised one and slowing near the top. Returns 1 once the move is finished.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SpikeActor {
    char pad_00[0x24];
    VEC3 position;                  /* 0x24 */
    float speed;                    /* 0x30 */
    float progress;                 /* 0x34 */
    VEC3 lowered;                   /* 0x38 */
    VEC3 raised;                    /* 0x44 */
} SpikeActor;

struct SpikeActorTroupe;

/* Eases from a to b as t goes from 0 to 1. */
static __inline__ float SmoothStep(const float *a, const float *b, float t)
{
    float square;

    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    square = t * t;
    return (*b - *a) * (square * -2.0f * t + square * 3.0f) + *a;
}

static __inline__ void SmoothStepVector(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = SmoothStep(&a->x, &b->x, t);
    out->y = SmoothStep(&a->y, &b->y, t);
    out->z = SmoothStep(&a->z, &b->z, t);
}

int SpikeActor_UpdateLowering__FP10SpikeActorP16SpikeActorTroupe(SpikeActor *self, struct SpikeActorTroupe *troupe)
{
    float progress = self->progress;
    float speed = self->speed;

    if (progress <= 0.0f)
        return 1;
    if (progress >= 0.8f)
        speed *= 0.1f;
    self->progress = progress - speed;
    if (self->progress < 0.0f)
        self->progress = 0.0f;
    SmoothStepVector(&self->position, &self->lowered, &self->raised, self->progress);
    return 0;
}
