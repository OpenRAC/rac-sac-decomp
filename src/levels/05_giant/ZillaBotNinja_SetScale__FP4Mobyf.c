/* ZillaBotNinja_SetScale__FP4Mobyf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resizes the ninja to a new scale and remembers it.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct NinjaState {
    char pad_00[0x70];
    float scale;                    /* 0x70 */
} NinjaState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    NinjaState *state;              /* 0x58 */
} Moby;

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleAxes(MATRIX4 *m, float scale)
{
    Scale(&m->right, scale);
    Scale(&m->up, scale);
    Scale(&m->forward, scale);
}

void ZillaBotNinja_SetScale__FP4Mobyf(Moby *self, float scale)
{
    NinjaState *state = self->state;

    ScaleAxes(&self->matrix, scale / state->scale);
    state->scale = scale;
}
