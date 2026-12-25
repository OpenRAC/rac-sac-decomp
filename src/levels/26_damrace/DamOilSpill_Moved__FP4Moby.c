/* DamOilSpill_Moved__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shifts the three damage spheres of an oil spill by the distance the spill has
 * moved and remembers its new position.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Sphere {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct OilSpillState {
    Sphere spheres[3];              /* 0x00 */
    struct Moby *creator;           /* 0x30 */
    VEC3 lastPos;                   /* 0x34 */
} OilSpillState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    OilSpillState *state;           /* 0x58 */
} Moby;

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void DamOilSpill_Moved__FP4Moby(Moby *self)
{
    OilSpillState *state = self->state;
    VEC3 delta;
    unsigned char i;

    Subtract(&delta, &self->pos, &state->lastPos);
    for (i = 0; i < 3; i++) {
        Add(&state->spheres[i].pos, &state->spheres[i].pos, &delta);
    }
    CopyVector(&state->lastPos, &self->pos);
}
