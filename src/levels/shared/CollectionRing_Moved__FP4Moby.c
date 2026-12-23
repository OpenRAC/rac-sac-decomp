/* CollectionRing_Moved__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Doubles the size of a ring that was moved, turns it to its current angle and,
 * once it has been placed, shifts it by its offset from the ground.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct RingState {
    float angle;                            /* 0x00 */
    char pad_04[0x30];
    VEC3 offset;                            /* 0x34 */
} RingState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    RingState *state;                       /* 0x58 */
} Moby;

extern void VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(MATRIX4 *m, float angle);

static __inline__ void Scale(VEC4 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

void CollectionRing_Moved__FP4Moby(Moby *self)
{
    RingState *state = self->state;

    Scale(&self->matrix.row[0], 2.0f);
    Scale(&self->matrix.row[1], 2.0f);
    Scale(&self->matrix.row[2], 2.0f);
    VEC_rotateMatrix4AroundYNoTranslate__FP7MATRIX4f(&self->matrix, state->angle);
    if (self->mode == 1) {
        AddTo(&self->matrix.pos, &state->offset);
    }
}
